#include "strategies/FifoStrategy.h"

namespace Scheduler {

FifoStrategy::~FifoStrategy() {
    Clear();
}

HRESULT STDMETHODCALLTYPE FifoStrategy::QueryInterface(REFIID riid, void** ppvObject) {
    if (!ppvObject) return E_POINTER;
    if (riid == IID_IUnknown || riid == IID_ISchedulingStrategy) {
        *ppvObject = static_cast<ISchedulingStrategy*>(this);
        AddRef();
        return S_OK;
    }
    *ppvObject = nullptr;
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE FifoStrategy::Enqueue(ITask* pTask) {
    if (!pTask) return E_INVALIDARG;
    pTask->AddRef();
    m_queue.push(pTask);
    return S_OK;
}

HRESULT STDMETHODCALLTYPE FifoStrategy::Dequeue(ITask** ppTask) {
    if (!ppTask) return E_POINTER;
    if (m_queue.empty()) {
        *ppTask = nullptr;
        return S_FALSE;
    }
    *ppTask = m_queue.front();
    m_queue.pop();
    return S_OK;
}

HRESULT STDMETHODCALLTYPE FifoStrategy::GetCount(ULONG* pCount) {
    if (!pCount) return E_POINTER;
    *pCount = static_cast<ULONG>(m_queue.size());
    return S_OK;
}

HRESULT STDMETHODCALLTYPE FifoStrategy::Clear() {
    while (!m_queue.empty()) {
        m_queue.front()->Release();
        m_queue.pop();
    }
    return S_OK;
}

} // namespace Scheduler
