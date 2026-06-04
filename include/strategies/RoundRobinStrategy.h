#pragma once
#include "Scheduler/ISchedulingStrategy.h"
#include "Scheduler/ComBase.h"
#include <map>
#include <queue>
#include <vector>

namespace Scheduler {

class RoundRobinStrategy : public ComBase<ISchedulingStrategy> {
private:
    struct GuidComparator {
        bool operator()(const GUID& lhs, const GUID& rhs) const {
            return memcmp(&lhs, &rhs, sizeof(GUID)) < 0;
        }
    };

    std::map<GUID, std::queue<ITask*>, GuidComparator> m_groupQueues;
    std::vector<GUID> m_activeGroups;
    size_t m_currentGroupIndex = 0;
    ULONG m_totalCount = 0;

public:
    RoundRobinStrategy() = default;
    ~RoundRobinStrategy() override;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override;
    HRESULT STDMETHODCALLTYPE Enqueue(ITask* pTask) override;
    HRESULT STDMETHODCALLTYPE Dequeue(ITask** ppTask) override;
    HRESULT STDMETHODCALLTYPE GetCount(ULONG* pCount) override;
    HRESULT STDMETHODCALLTYPE Clear() override;
};

} // namespace Scheduler
