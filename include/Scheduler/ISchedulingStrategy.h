#pragma once
#include <windows.h>
#include <unknwn.h>
#include "ITask.h"

namespace Scheduler {

// {B7C8E28B-5A3E-4DCE-BD83-8B39126A4DFF}
static const IID IID_ISchedulingStrategy = 
{ 0xb7c8e28b, 0x5a3e, 0x4dce, { 0xbd, 0x83, 0x8b, 0x39, 0x12, 0x6a, 0x4d, 0xff } };

interface ISchedulingStrategy : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Enqueue(ITask* pTask) = 0;
    virtual HRESULT STDMETHODCALLTYPE Dequeue(ITask** ppTask) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCount(ULONG* pCount) = 0;
    virtual HRESULT STDMETHODCALLTYPE Clear() = 0;
};

} // namespace Scheduler
