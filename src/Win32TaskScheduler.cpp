#include "Win32TaskScheduler.h"
#include <iostream>

namespace Scheduler {

Win32TaskScheduler::Win32TaskScheduler() {
    InitializeCriticalSection(&m_lock);
    m_hWorkAvailableEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    m_hShutdownEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
}

Win32TaskScheduler::~Win32TaskScheduler() {
    Stop();
    if (m_pStrategy) {
        m_pStrategy->Release();
    }
    CloseHandle(m_hWorkAvailableEvent);
    CloseHandle(m_hShutdownEvent);
    DeleteCriticalSection(&m_lock);
}

HRESULT STDMETHODCALLTYPE Win32TaskScheduler::QueryInterface(REFIID riid, void** ppvObject) {
    if (!ppvObject) return E_POINTER;
    if (riid == IID_IUnknown || riid == IID_ITaskScheduler) {
        *ppvObject = static_cast<ITaskScheduler*>(this);
        AddRef();
        return S_OK;
    }
    *ppvObject = nullptr;
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE Win32TaskScheduler::Start(ULONG threadCount) {
    EnterCriticalSection(&m_lock);
    if (m_isRunning) {
        LeaveCriticalSection(&m_lock);
        return E_FAIL;
    }
    if (!m_pStrategy) {
        LeaveCriticalSection(&m_lock);
        return E_UNEXPECTED;
    }

    m_isRunning = true;
    ResetEvent(m_hShutdownEvent);
    ResetEvent(m_hWorkAvailableEvent);

    m_threads.reserve(threadCount);
    for (ULONG i = 0; i < threadCount; ++i) {
        HANDLE hThread = CreateThread(nullptr, 0, WorkerThreadProc, this, 0, nullptr);
        if (hThread) {
            m_threads.push_back(hThread);
        }
    }

    ULONG count = 0;
    m_pStrategy->GetCount(&count);
    if (count > 0) {
        SetEvent(m_hWorkAvailableEvent);
    }

    LeaveCriticalSection(&m_lock);
    return S_OK;
}

HRESULT STDMETHODCALLTYPE Win32TaskScheduler::Stop() {
    EnterCriticalSection(&m_lock);
    if (!m_isRunning) {
        LeaveCriticalSection(&m_lock);
        return S_FALSE;
    }
    m_isRunning = false;
    SetEvent(m_hShutdownEvent);
    LeaveCriticalSection(&m_lock);

    if (!m_threads.empty()) {
        WaitForMultipleObjects(static_cast<DWORD>(m_threads.size()), m_threads.data(), TRUE, INFINITE);
        for (HANDLE hThread : m_threads) {
            CloseHandle(hThread);
        }
        m_threads.clear();
    }

    EnterCriticalSection(&m_lock);
    if (m_pStrategy) {
        m_pStrategy->Clear();
    }
    LeaveCriticalSection(&m_lock);

    return S_OK;
}

HRESULT STDMETHODCALLTYPE Win32TaskScheduler::Submit(ITask* pTask) {
    if (!pTask) return E_INVALIDARG;

    EnterCriticalSection(&m_lock);
    if (!m_pStrategy) {
        LeaveCriticalSection(&m_lock);
        return E_UNEXPECTED;
    }

    HRESULT hr = m_pStrategy->Enqueue(pTask);
    if (SUCCEEDED(hr) && m_isRunning) {
        SetEvent(m_hWorkAvailableEvent);
    }
    LeaveCriticalSection(&m_lock);

    return hr;
}

HRESULT STDMETHODCALLTYPE Win32TaskScheduler::SetStrategy(ISchedulingStrategy* pStrategy) {
    if (!pStrategy) return E_INVALIDARG;

    EnterCriticalSection(&m_lock);
    if (m_isRunning) {
        LeaveCriticalSection(&m_lock);
        return E_FAIL;
    }

    if (m_pStrategy) {
        m_pStrategy->Release();
    }
    m_pStrategy = pStrategy;
    m_pStrategy->AddRef();
    LeaveCriticalSection(&m_lock);

    return S_OK;
}

HRESULT STDMETHODCALLTYPE Win32TaskScheduler::GetActiveThreadCount(ULONG* pCount) {
    if (!pCount) return E_POINTER;
    *pCount = static_cast<ULONG>(InterlockedExchangeAdd(&m_activeThreads, 0));
    return S_OK;
}

HRESULT STDMETHODCALLTYPE Win32TaskScheduler::GetPendingTaskCount(ULONG* pCount) {
    if (!pCount) return E_POINTER;
    
    EnterCriticalSection(&m_lock);
    HRESULT hr = E_FAIL;
    if (m_pStrategy) {
        hr = m_pStrategy->GetCount(pCount);
    }
    LeaveCriticalSection(&m_lock);

    return hr;
}

DWORD WINAPI Win32TaskScheduler::WorkerThreadProc(LPVOID lpParam) {
    Win32TaskScheduler* pScheduler = static_cast<Win32TaskScheduler*>(lpParam);
    pScheduler->WorkerLoop();
    return 0;
}

void Win32TaskScheduler::WorkerLoop() {
    HANDLE handles[2] = { m_hShutdownEvent, m_hWorkAvailableEvent };

    while (true) {
        ITask* pTask = nullptr;

        EnterCriticalSection(&m_lock);
        if (m_pStrategy) {
            m_pStrategy->Dequeue(&pTask);
        }
        LeaveCriticalSection(&m_lock);

        if (pTask) {
            // Optimization: Cascading SetEvent to wake up multiple worker threads
            ULONG count = 0;
            EnterCriticalSection(&m_lock);
            if (m_pStrategy) {
                m_pStrategy->GetCount(&count);
            }
            LeaveCriticalSection(&m_lock);

            if (count > 0) {
                SetEvent(m_hWorkAvailableEvent);
            }

            InterlockedIncrement(&m_activeThreads);
            pTask->Execute();
            pTask->Release();
            InterlockedDecrement(&m_activeThreads);
            continue;
        }

        DWORD waitResult = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
        if (waitResult == WAIT_OBJECT_0) {
            break;
        }
    }
}

} // namespace Scheduler
