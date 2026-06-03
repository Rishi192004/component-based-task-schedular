#include "Scheduler/ISchedulerFactory.h"
#include "Scheduler/ComBase.h"
#include <new>

namespace Scheduler {
    class FifoStrategy;
    class PriorityStrategy;
    class RoundRobinStrategy;
    class Win32TaskScheduler;

    class RunnableTask : public ComBase<ITask> {
    private:
        TaskCallback m_pfnCallback;
        void* m_pArg;
        int m_priority;
        GUID m_groupId;

    public:
        RunnableTask(TaskCallback pfnCallback, void* pArg, int priority, GUID groupId)
            : m_pfnCallback(pfnCallback), m_pArg(pArg), m_priority(priority), m_groupId(groupId) {}

        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
            if (!ppvObject) return E_POINTER;
            if (riid == IID_IUnknown || riid == IID_ITask) {
                *ppvObject = static_cast<ITask*>(this);
                AddRef();
                return S_OK;
            }
            *ppvObject = nullptr;
            return E_NOINTERFACE;
        }

        HRESULT STDMETHODCALLTYPE Execute() override {
            if (!m_pfnCallback) return E_FAIL;
            return m_pfnCallback(m_pArg);
        }

        HRESULT STDMETHODCALLTYPE GetPriority(int* pPriority) override {
            if (!pPriority) return E_POINTER;
            *pPriority = m_priority;
            return S_OK;
        }

        HRESULT STDMETHODCALLTYPE GetGroupId(GUID* pGroupId) override {
            if (!pGroupId) return E_POINTER;
            *pGroupId = m_groupId;
            return S_OK;
        }
    };
}
