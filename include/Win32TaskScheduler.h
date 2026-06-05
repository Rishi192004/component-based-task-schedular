#pragma once
#include "Scheduler/ITaskScheduler.h"
#include "Scheduler/ComBase.h"
#include <vector>

namespace Scheduler {

class Win32TaskScheduler : public ComBase<ITaskScheduler> {
private:
    CRITICAL_SECTION m_lock;
    HANDLE m_hWorkAvailableEvent = nullptr;
    HANDLE m_hShutdownEvent = nullptr;
    std::vector<HANDLE> m_threads;
    ISchedulingStrategy* m_pStrategy = nullptr;
    
    volatile long m_activeThreads = 0;
    bool m_isRunning = false;

    static DWORD WINAPI WorkerThreadProc(LPVOID lpParam);
    void WorkerLoop();

public:
    Win32TaskScheduler();
    ~Win32TaskScheduler() override;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override;
    HRESULT STDMETHODCALLTYPE Start(ULONG threadCount) override;
    HRESULT STDMETHODCALLTYPE Stop() override;
    HRESULT STDMETHODCALLTYPE Submit(ITask* pTask) override;
    HRESULT STDMETHODCALLTYPE SetStrategy(ISchedulingStrategy* pStrategy) override;
    HRESULT STDMETHODCALLTYPE GetActiveThreadCount(ULONG* pCount) override;
    HRESULT STDMETHODCALLTYPE GetPendingTaskCount(ULONG* pCount) override;
};

} // namespace Scheduler
