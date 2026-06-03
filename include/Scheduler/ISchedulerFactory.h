#pragma once
#include <windows.h>
#include <unknwn.h>
#include "ITaskScheduler.h"
#include "ISchedulingStrategy.h"
#include "ITask.h"

namespace Scheduler {

// {D89FA690-3F76-4C5C-8D4C-E8E27F09D5EF}
static const IID IID_ISchedulerFactory = 
{ 0xd89fa690, 0x3f76, 0x4c5c, { 0x8d, 0x4c, 0xe8, 0xe2, 0x7f, 0x9, 0xd5, 0xef } };

enum StrategyType {
    STRATEGY_FIFO = 0,
    STRATEGY_PRIORITY = 1,
    STRATEGY_ROUND_ROBIN = 2
};

typedef HRESULT (STDMETHODCALLTYPE *TaskCallback)(void* pArg);

interface ISchedulerFactory : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateScheduler(ITaskScheduler** ppScheduler) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateStrategy(StrategyType type, ISchedulingStrategy** ppStrategy) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateRunnableTask(TaskCallback pfnCallback, void* pArg, int priority, GUID groupId, ITask** ppTask) = 0;
};

extern "C" HRESULT STDMETHODCALLTYPE GetSchedulerFactory(ISchedulerFactory** ppFactory);

} // namespace Scheduler
