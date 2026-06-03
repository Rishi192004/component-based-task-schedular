#pragma once
#include <windows.h>
#include <unknwn.h>

namespace Scheduler {

template <typename... Interfaces>
class ComBase : public Interfaces... {
protected:
    volatile long m_refCount;

public:
    ComBase() : m_refCount(1) {}
    virtual ~ComBase() = default;

    ULONG STDMETHODCALLTYPE AddRef() override {
        return InterlockedIncrement(&m_refCount);
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG count = InterlockedDecrement(&m_refCount);
        if (count == 0) {
            delete this;
        }
        return count;
    }
};

} // namespace Scheduler
