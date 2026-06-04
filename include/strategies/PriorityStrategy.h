#pragma once
#include "Scheduler/ISchedulingStrategy.h"
#include "Scheduler/ComBase.h"
#include <queue>
#include <vector>

namespace Scheduler {

class PriorityStrategy : public ComBase<ISchedulingStrategy> {
private:
    struct TaskComparator {
        bool operator()(ITask* lhs, ITask* rhs) const {
            int lhsPriority = 0;
            int rhsPriority = 0;
            lhs->GetPriority(&lhsPriority);
            rhs->GetPriority(&rhsPriority);
            return lhsPriority < rhsPriority;
        }
    };

    std::priority_queue<ITask*, std::vector<ITask*>, TaskComparator> m_queue;

public:
    PriorityStrategy() = default;
    ~PriorityStrategy() override;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override;
    HRESULT STDMETHODCALLTYPE Enqueue(ITask* pTask) override;
    HRESULT STDMETHODCALLTYPE Dequeue(ITask** ppTask) override;
    HRESULT STDMETHODCALLTYPE GetCount(ULONG* pCount) override;
    HRESULT STDMETHODCALLTYPE Clear() override;
};

} // namespace Scheduler
