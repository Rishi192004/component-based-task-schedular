#pragma once
#include "Scheduler/ISchedulingStrategy.h"
#include "Scheduler/ComBase.h"
#include <queue>

namespace Scheduler {

class FifoStrategy : public ComBase<ISchedulingStrategy> {
private:
    std::queue<ITask*> m_queue;

public:
    FifoStrategy() = default;
    ~FifoStrategy() override;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override;
    HRESULT STDMETHODCALLTYPE Enqueue(ITask* pTask) override;
    HRESULT STDMETHODCALLTYPE Dequeue(ITask** ppTask) override;
    HRESULT STDMETHODCALLTYPE GetCount(ULONG* pCount) override;
    HRESULT STDMETHODCALLTYPE Clear() override;
};

} // namespace Scheduler
