#include "strategies/PriorityStrategy.h"

namespace Scheduler {

PriorityStrategy::~PriorityStrategy() {
    Clear();
}

HRESULT STDMETHODCALLTYPE PriorityStrategy::QueryInterface(REFIID riid, void** ppvObject) {
    if (!ppvObject) return E_POINTER;
    if (riid == IID_IUnknown || riid == IID_ISchedulingStrategy) {
        *ppvObject = static_cast<ISchedulingStrategy*>(this);
        AddRef();
        return S_OK;
    }
    *ppvObject = nullptr;
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE PriorityStrategy::Enqueue(ITask* pTask) {
    if (!pTask) return E_INVALIDARG;
    pTask->AddRef();
    m_queue.push(pTask);
    return S_OK;
}

HRESULT STDMETHODCALLTYPE PriorityStrategy::Dequeue(ITask** ppTask) {
    if (!ppTask) return E_POINTER;
    if (m_queue.empty()) {
        *ppTask = nullptr;
        return S_FALSE;
    }
    *ppTask = m_queue.top();
    m_queue.pop();
    return S_OK;
}

HRESULT STDMETHODCALLTYPE PriorityStrategy::GetCount(ULONG* pCount) {
    if (!pCount) return E_POINTER;
    *pCount = static_cast<ULONG>(m_queue.size());
    return S_OK;
}

HRESULT STDMETHODCALLTYPE PriorityStrategy::Clear() {
    while (!m_queue.empty()) {
        m_queue.top()->Release();
        m_queue.pop();
    }
    return S_OK;
}

} // namespace Scheduler
