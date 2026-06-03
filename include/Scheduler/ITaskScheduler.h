#pragma once
#include <windows.h>
#include <unknwn.h>
#include "ITask.h"
#include "ISchedulingStrategy.h"

namespace Scheduler {

// {7F26E6F8-3A18-4F8A-A045-8C7CDCD72535}
static const IID IID_ITaskScheduler = 
{ 0x7f26e6f8, 0x3a18, 0x4f8a, { 0xa0, 0x45, 0x8c, 0x7c, 0xdc, 0xd7, 0x25, 0x35 } };

interface ITaskScheduler : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Start(ULONG threadCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE Stop() = 0;
    virtual HRESULT STDMETHODCALLTYPE Submit(ITask* pTask) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetStrategy(ISchedulingStrategy* pStrategy) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetActiveThreadCount(ULONG* pCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPendingTaskCount(ULONG* pCount) = 0;
};

} // namespace Scheduler
