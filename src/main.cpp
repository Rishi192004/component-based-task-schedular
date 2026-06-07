#include <windows.h>
#include <iostream>
#include <iomanip>
#include "Scheduler/ISchedulerFactory.h"
#include "Scheduler/ComPtr.h"

using namespace Scheduler;

void SetColor(WORD color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void ResetColor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}

struct TaskArg {
    int id;
    int durationMs;
    GUID group;
    ULONGLONG startTime;
};

static HRESULT STDMETHODCALLTYPE DemoTaskCallback(void* pArg) {
    TaskArg* arg = static_cast<TaskArg*>(pArg);
    ULONGLONG now = GetTickCount();
    ULONGLONG startDiff = now - arg->startTime;

    SetColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    std::cout << "[WORKER] Starting Task " << std::setw(2) << arg->id 
              << " (Group: " << std::hex << arg->group.Data1 << std::dec
              << ") | Delay since submission: " << startDiff << " ms" << std::endl;
    ResetColor();

    Sleep(arg->durationMs);

    SetColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    std::cout << "[WORKER] Finished Task " << std::setw(2) << arg->id << std::endl;
    ResetColor();

    delete arg;
    return S_OK;
}

void RunFifoDemo(ISchedulerFactory* pFactory) {
    SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    std::cout << "\n=============================================" << std::endl;
    std::cout << "         DEMO 1: FIFO SCHEDULING             " << std::endl;
    std::cout << "=============================================" << std::endl;
    ResetColor();

    ComPtr<ITaskScheduler> pScheduler;
    pFactory->CreateScheduler(pScheduler.ReleaseAndGetAddressOf());

    ComPtr<ISchedulingStrategy> pStrategy;
    pFactory->CreateStrategy(STRATEGY_FIFO, pStrategy.ReleaseAndGetAddressOf());
    pScheduler->SetStrategy(pStrategy.Get());

    pScheduler->Start(2);

    GUID g = {};
    ULONGLONG submissionTime = GetTickCount();
    
    std::cout << "[MAIN] Submitting 5 FIFO tasks..." << std::endl;
    for (int i = 1; i <= 5; ++i) {
        TaskArg* arg = new TaskArg{ i, 100, g, submissionTime };
        ComPtr<ITask> pTask;
        pFactory->CreateRunnableTask(DemoTaskCallback, arg, 0, g, pTask.ReleaseAndGetAddressOf());
        pScheduler->Submit(pTask.Get());
    }

    Sleep(600);
    pScheduler->Stop();
    std::cout << "[MAIN] FIFO Demo Completed." << std::endl;
}

void RunPriorityDemo(ISchedulerFactory* pFactory) {
    SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    std::cout << "\n=============================================" << std::endl;
    std::cout << "       DEMO 2: PRIORITY SCHEDULING           " << std::endl;
    std::cout << "=============================================" << std::endl;
    ResetColor();

    ComPtr<ITaskScheduler> pScheduler;
    pFactory->CreateScheduler(pScheduler.ReleaseAndGetAddressOf());

    ComPtr<ISchedulingStrategy> pStrategy;
    pFactory->CreateStrategy(STRATEGY_PRIORITY, pStrategy.ReleaseAndGetAddressOf());
    pScheduler->SetStrategy(pStrategy.Get());

    std::cout << "[MAIN] Submitting 5 tasks with varying priorities while scheduler is paused..." << std::endl;
    GUID g = {};
    ULONGLONG submissionTime = GetTickCount();

    int taskPriorities[5] = { 10, 50, 100, 20, 80 };
    for (int i = 1; i <= 5; ++i) {
        int pri = taskPriorities[i - 1];
        TaskArg* arg = new TaskArg{ i, 100, g, submissionTime };
        ComPtr<ITask> pTask;
        pFactory->CreateRunnableTask(DemoTaskCallback, arg, pri, g, pTask.ReleaseAndGetAddressOf());
        pScheduler->Submit(pTask.Get());
        std::cout << "  - Submitted Task " << i << " with Priority " << pri << std::endl;
    }

    std::cout << "[MAIN] Starting scheduler with 1 worker thread (forcing sequential priority execution)..." << std::endl;
    pScheduler->Start(1);

    Sleep(700);
    pScheduler->Stop();
    std::cout << "[MAIN] Priority Demo Completed." << std::endl;
}

void RunRoundRobinDemo(ISchedulerFactory* pFactory) {
    SetColor(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    std::cout << "\n=============================================" << std::endl;
    std::cout << "      DEMO 3: ROUND-ROBIN SCHEDULING         " << std::endl;
    std::cout << "=============================================" << std::endl;
    ResetColor();

    ComPtr<ITaskScheduler> pScheduler;
    pFactory->CreateScheduler(pScheduler.ReleaseAndGetAddressOf());

    ComPtr<ISchedulingStrategy> pStrategy;
    pFactory->CreateStrategy(STRATEGY_ROUND_ROBIN, pStrategy.ReleaseAndGetAddressOf());
    pScheduler->SetStrategy(pStrategy.Get());

    GUID groupA = { 0xaaaa, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 1 } };
    GUID groupB = { 0xbbbb, 0, 0, { 0, 0, 0, 0, 0, 0, 0, 2 } };

    std::cout << "[MAIN] Submitting tasks for Group A and Group B while scheduler is paused..." << std::endl;
    ULONGLONG submissionTime = GetTickCount();

    for (int i = 1; i <= 4; ++i) {
        TaskArg* arg = new TaskArg{ i, 50, groupA, submissionTime };
        ComPtr<ITask> pTask;
        pFactory->CreateRunnableTask(DemoTaskCallback, arg, 0, groupA, pTask.ReleaseAndGetAddressOf());
        pScheduler->Submit(pTask.Get());
        std::cout << "  - Submitted Task " << i << " (Group A)" << std::endl;
    }
    for (int i = 5; i <= 6; ++i) {
        TaskArg* arg = new TaskArg{ i, 50, groupB, submissionTime };
        ComPtr<ITask> pTask;
        pFactory->CreateRunnableTask(DemoTaskCallback, arg, 0, groupB, pTask.ReleaseAndGetAddressOf());
        pScheduler->Submit(pTask.Get());
        std::cout << "  - Submitted Task " << i << " (Group B)" << std::endl;
    }

    std::cout << "[MAIN] Starting scheduler with 1 worker thread..." << std::endl;
    pScheduler->Start(1);

    Sleep(500);
    pScheduler->Stop();
    std::cout << "[MAIN] Round-Robin Demo Completed." << std::endl;
}

int main() {
    SetColor(FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    std::cout << "=======================================================" << std::endl;
    std::cout << "   COMPONENT-BASED TASK SCHEDULER PERFORMANCE DEMO     " << std::endl;
    std::cout << "=======================================================" << std::endl;
    ResetColor();

    ComPtr<ISchedulerFactory> pFactory;
    ISchedulerFactory* pRawFactory = nullptr;
    HRESULT hr = GetSchedulerFactory(&pRawFactory);
    if (FAILED(hr)) {
        std::cerr << "Failed to initialize Scheduler Factory!" << std::endl;
        return 1;
    }
    pFactory.Attach(pRawFactory);

    RunFifoDemo(pFactory.Get());
    RunPriorityDemo(pFactory.Get());
    RunRoundRobinDemo(pFactory.Get());

    SetColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    std::cout << "\n[SUCCESS] All demos completed successfully!" << std::endl;
    ResetColor();
    return 0;
}
