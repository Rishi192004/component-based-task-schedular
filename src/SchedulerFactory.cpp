#include "Scheduler/ISchedulerFactory.h"
#include "Scheduler/ComBase.h"
#include "strategies/FifoStrategy.h"
#include "strategies/PriorityStrategy.h"
#include "strategies/RoundRobinStrategy.h"
#include "Win32TaskScheduler.h"
#include <new>

namespace Scheduler {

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

    class SchedulerFactory : public ComBase<ISchedulerFactory> {
    public:
        HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
            if (!ppvObject) return E_POINTER;
            if (riid == IID_IUnknown || riid == IID_ISchedulerFactory) {
                *ppvObject = static_cast<ISchedulerFactory*>(this);
                AddRef();
                return S_OK;
            }
            *ppvObject = nullptr;
            return E_NOINTERFACE;
        }

        HRESULT STDMETHODCALLTYPE CreateScheduler(ITaskScheduler** ppScheduler) override {
            if (!ppScheduler) return E_POINTER;
            *ppScheduler = new (std::nothrow) Win32TaskScheduler();
            return (*ppScheduler) ? S_OK : E_OUTOFMEMORY;
        }

        HRESULT STDMETHODCALLTYPE CreateStrategy(StrategyType type, ISchedulingStrategy** ppStrategy) override {
            if (!ppStrategy) return E_POINTER;
            switch (type) {
                case STRATEGY_FIFO:
                    *ppStrategy = new (std::nothrow) FifoStrategy();
                    break;
                case STRATEGY_PRIORITY:
                    *ppStrategy = new (std::nothrow) PriorityStrategy();
                    break;
                case STRATEGY_ROUND_ROBIN:
                    *ppStrategy = new (std::nothrow) RoundRobinStrategy();
                    break;
                default:
                    return E_INVALIDARG;
            }
            return (*ppStrategy) ? S_OK : E_OUTOFMEMORY;
        }

        HRESULT STDMETHODCALLTYPE CreateRunnableTask(TaskCallback pfnCallback, void* pArg, int priority, GUID groupId, ITask** ppTask) override {
            if (!ppTask) return E_POINTER;
            *ppTask = new (std::nothrow) RunnableTask(pfnCallback, pArg, priority, groupId);
            return (*ppTask) ? S_OK : E_OUTOFMEMORY;
        }
    };

    extern "C" HRESULT STDMETHODCALLTYPE GetSchedulerFactory(ISchedulerFactory** ppFactory) {
        if (!ppFactory) return E_POINTER;
        *ppFactory = new (std::nothrow) SchedulerFactory();
        return (*ppFactory) ? S_OK : E_OUTOFMEMORY;
    }
}
