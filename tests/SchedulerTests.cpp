#include "gtest/gtest.h"
#include "Scheduler/ISchedulerFactory.h"
#include "Scheduler/ComPtr.h"
#include <windows.h>
#include <atomic>

using namespace Scheduler;

class SchedulerTest : public ::testing::Test {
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

struct TestContext {
    std::atomic<int> counter{0};
};

static HRESULT STDMETHODCALLTYPE AtomicIncrementCallback(void* pArg) {
    TestContext* pCtx = static_cast<TestContext*>(pArg);
    if (pCtx) {
        pCtx->counter++;
    }
    Sleep(5);
    return S_OK;
}

TEST_F(SchedulerTest, ConcurrentExecutionTest) {
    ComPtr<ITaskScheduler> pScheduler;
    HRESULT hr = m_pFactory->CreateScheduler(pScheduler.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);

    ComPtr<ISchedulingStrategy> pStrategy;
    hr = m_pFactory->CreateStrategy(STRATEGY_FIFO, pStrategy.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);

    hr = pScheduler->SetStrategy(pStrategy.Get());
    ASSERT_EQ(hr, S_OK);

    hr = pScheduler->Start(4);
    ASSERT_EQ(hr, S_OK);

    TestContext ctx;
    const int taskCount = 50;
    GUID g = {};

    std::vector<ComPtr<ITask>> tasks;
    tasks.reserve(taskCount);

    for (int i = 0; i < taskCount; ++i) {
        ComPtr<ITask> pTask;
        hr = m_pFactory->CreateRunnableTask(AtomicIncrementCallback, &ctx, 1, g, pTask.ReleaseAndGetAddressOf());
        ASSERT_EQ(hr, S_OK);
        tasks.push_back(pTask);
    }

    for (auto& task : tasks) {
        pScheduler->Submit(task.Get());
    }

    int retries = 0;
    while (ctx.counter < taskCount && retries < 100) {
        Sleep(20);
        retries++;
    }

    EXPECT_EQ(ctx.counter, taskCount);

    hr = pScheduler->Stop();
    EXPECT_EQ(hr, S_OK);
}

TEST_F(SchedulerTest, RoundRobinStarvationPrevention) {
    ComPtr<ITaskScheduler> pScheduler;
    HRESULT hr = m_pFactory->CreateScheduler(pScheduler.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);

    ComPtr<ISchedulingStrategy> pStrategy;
    hr = m_pFactory->CreateStrategy(STRATEGY_ROUND_ROBIN, pStrategy.ReleaseAndGetAddressOf());
    ASSERT_EQ(hr, S_OK);

    hr = pScheduler->SetStrategy(pStrategy.Get());
    ASSERT_EQ(hr, S_OK);

    GUID groupA = { 0xaaaa, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 1 } };
    GUID groupB = { 0xbbbb, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 2 } };

    int valA1 = 0, valA2 = 0, valA3 = 0, valB1 = 0;
    ComPtr<ITask> pTaskA1, pTaskA2, pTaskA3, pTaskB1;

    m_pFactory->CreateRunnableTask(DummyCallback, &valA1, 1, groupA, pTaskA1.ReleaseAndGetAddressOf());
    m_pFactory->CreateRunnableTask(DummyCallback, &valA2, 1, groupA, pTaskA2.ReleaseAndGetAddressOf());
    m_pFactory->CreateRunnableTask(DummyCallback, &valA3, 1, groupA, pTaskA3.ReleaseAndGetAddressOf());
    m_pFactory->CreateRunnableTask(DummyCallback, &valB1, 1, groupB, pTaskB1.ReleaseAndGetAddressOf());

    pStrategy->Enqueue(pTaskA1.Get());
    pStrategy->Enqueue(pTaskA2.Get());
    pStrategy->Enqueue(pTaskA3.Get());
    pStrategy->Enqueue(pTaskB1.Get());

    ITask* pD1 = nullptr;
    pStrategy->Dequeue(&pD1);
    ASSERT_NE(pD1, nullptr);
    GUID gId;
    pD1->GetGroupId(&gId);
    EXPECT_EQ(gId, groupA);
    pD1->Release();

    ITask* pD2 = nullptr;
    pStrategy->Dequeue(&pD2);
    ASSERT_NE(pD2, nullptr);
    pD2->GetGroupId(&gId);
    EXPECT_EQ(gId, groupB);
    pD2->Release();

    ITask* pD3 = nullptr;
    pStrategy->Dequeue(&pD3);
    ASSERT_NE(pD3, nullptr);
    pD3->GetGroupId(&gId);
    EXPECT_EQ(gId, groupA);
    pD3->Release();
}
