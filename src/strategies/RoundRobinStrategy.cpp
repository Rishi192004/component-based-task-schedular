#include "strategies/RoundRobinStrategy.h"

namespace Scheduler {

RoundRobinStrategy::~RoundRobinStrategy() {
    Clear();
}

HRESULT STDMETHODCALLTYPE RoundRobinStrategy::QueryInterface(REFIID riid, void** ppvObject) {
    if (!ppvObject) return E_POINTER;
    if (riid == IID_IUnknown || riid == IID_ISchedulingStrategy) {
        *ppvObject = static_cast<ISchedulingStrategy*>(this);
        AddRef();
        return S_OK;
    }
    *ppvObject = nullptr;
    return E_NOINTERFACE;
}

HRESULT STDMETHODCALLTYPE RoundRobinStrategy::Enqueue(ITask* pTask) {
    if (!pTask) return E_INVALIDARG;
    
    GUID groupId;
    HRESULT hr = pTask->GetGroupId(&groupId);
    if (FAILED(hr)) return hr;

    pTask->AddRef();
    
    auto& q = m_groupQueues[groupId];
    if (q.empty()) {
        m_activeGroups.push_back(groupId);
    }
    q.push(pTask);
    m_totalCount++;

    return S_OK;
}

HRESULT STDMETHODCALLTYPE RoundRobinStrategy::Dequeue(ITask** ppTask) {
    if (!ppTask) return E_POINTER;
    if (m_activeGroups.empty()) {
        *ppTask = nullptr;
        return S_FALSE;
    }

    if (m_currentGroupIndex >= m_activeGroups.size()) {
        m_currentGroupIndex = 0;
    }

    GUID currentGroup = m_activeGroups[m_currentGroupIndex];
    auto it = m_groupQueues.find(currentGroup);
    
    if (it == m_groupQueues.end() || it->second.empty()) {
        return E_UNEXPECTED;
    }

    *ppTask = it->second.front();
    it->second.pop();
    m_totalCount--;

    if (it->second.empty()) {
        m_groupQueues.erase(it);
        m_activeGroups.erase(m_activeGroups.begin() + m_currentGroupIndex);
        if (m_activeGroups.empty()) {
            m_currentGroupIndex = 0;
        } else {
            m_currentGroupIndex %= m_activeGroups.size();
        }
    } else {
        if (!m_activeGroups.empty()) {
            m_currentGroupIndex = (m_currentGroupIndex + 1) % m_activeGroups.size();
        }
    }

    return S_OK;
}

HRESULT STDMETHODCALLTYPE RoundRobinStrategy::GetCount(ULONG* pCount) {
    if (!pCount) return E_POINTER;
    *pCount = m_totalCount;
    return S_OK;
}

HRESULT STDMETHODCALLTYPE RoundRobinStrategy::Clear() {
    for (auto& pair : m_groupQueues) {
        auto& q = pair.second;
        while (!q.empty()) {
            q.front()->Release();
            q.pop();
        }
    }
    m_groupQueues.clear();
    m_activeGroups.clear();
    m_currentGroupIndex = 0;
    m_totalCount = 0;
    return S_OK;
}

} // namespace Scheduler
