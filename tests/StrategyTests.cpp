#include "gtest/gtest.h"
#include "Scheduler/ISchedulerFactory.h"
#include "Scheduler/ComPtr.h"
#include <windows.h>

using namespace Scheduler;

class StrategyTest : public ::testing::Test {
protected:
    ComPtr<ISchedulerFactory> m_pFactory;

    void SetUp() override {
        ISchedulerFactory* pRawFactory = nullptr;
        HRESULT hr = GetSchedulerFactory(&pRawFactory);
        ASSERT_EQ(hr, S_OK);
        m_pFactory.Attach(pRawFactory);
    }
};

static HRESULT STDMETHODCALLTYPE DummyCallback(void* pArg) {
    int* pVal = static_cast<int*>(pArg);
    if (pVal) {
        (*pVal)++;
    }
    return S_OK;
}

TEST_F(StrategyTest, FifoStrategyCorrectness) {
    ComPtr<ISchedulingStrategy> pStrategy;
    HRESULT hr = m_pFactory->CreateStrategy(STRATEGY_FIFO, pStrategy.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);

    int val1 = 10, val2 = 20;
    ComPtr<ITask> pTask1;
    ComPtr<ITask> pTask2;
    
    GUID g = {};
    hr = m_pFactory->CreateRunnableTask(DummyCallback, &val1, 1, g, pTask1.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);
    hr = m_pFactory->CreateRunnableTask(DummyCallback, &val2, 2, g, pTask2.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);

    pStrategy->Enqueue(pTask1.Get());
    pStrategy->Enqueue(pTask2.Get());

    ULONG count = 0;
    pStrategy->GetCount(&count);
    EXPECT_EQ(count, 2);

    ITask* pDequeued1 = nullptr;
    pStrategy->Dequeue(&pDequeued1);
    ASSERT_NE(pDequeued1, nullptr);
    pDequeued1->Execute();
    EXPECT_EQ(val1, 11);
    pDequeued1->Release();

    ITask* pDequeued2 = nullptr;
    pStrategy->Dequeue(&pDequeued2);
    ASSERT_NE(pDequeued2, nullptr);
    pDequeued2->Execute();
    EXPECT_EQ(val2, 21);
    pDequeued2->Release();

    pStrategy->GetCount(&count);
    EXPECT_EQ(count, 0);
}

TEST_F(StrategyTest, PriorityStrategyCorrectness) {
    ComPtr<ISchedulingStrategy> pStrategy;
    HRESULT hr = m_pFactory->CreateStrategy(STRATEGY_PRIORITY, pStrategy.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);

    int val1 = 10, val2 = 20, val3 = 30;
    ComPtr<ITask> pTaskLow;
    ComPtr<ITask> pTaskHigh;
    ComPtr<ITask> pTaskMed;
    
    GUID g = {};
    hr = m_pFactory->CreateRunnableTask(DummyCallback, &val1, 10, g, pTaskLow.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);
    hr = m_pFactory->CreateRunnableTask(DummyCallback, &val2, 100, g, pTaskHigh.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);
    hr = m_pFactory->CreateRunnableTask(DummyCallback, &val3, 50, g, pTaskMed.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);

    pStrategy->Enqueue(pTaskLow.Get());
    pStrategy->Enqueue(pTaskHigh.Get());
    pStrategy->Enqueue(pTaskMed.Get());

    ITask* pDequeued = nullptr;
    
    pStrategy->Dequeue(&pDequeued);
    ASSERT_NE(pDequeued, nullptr);
    int p = 0;
    pDequeued->GetPriority(&p);
    EXPECT_EQ(p, 100);
    pDequeued->Release();

    pStrategy->Dequeue(&pDequeued);
    ASSERT_NE(pDequeued, nullptr);
    pDequeued->GetPriority(&p);
    EXPECT_EQ(p, 50);
    pDequeued->Release();

    pStrategy->Dequeue(&pDequeued);
    ASSERT_NE(pDequeued, nullptr);
    pDequeued->GetPriority(&p);
    EXPECT_EQ(p, 10);
    pDequeued->Release();
}
