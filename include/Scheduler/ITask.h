#pragma once
#include <windows.h>
#include <unknwn.h>
#include "ISchedulerUnknown.h"

namespace Scheduler {

// {F6704CE2-1402-4A73-A33A-1B840D36D538}
static const IID IID_ITask = 
{ 0xf6704ce2, 0x1402, 0x4a73, { 0xa3, 0x3a, 0x1b, 0x84, 0xd, 0x36, 0xd5, 0x38 } };

interface ITask : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Execute() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPriority(int* pPriority) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetGroupId(GUID* pGroupId) = 0;
};

} // namespace Scheduler
