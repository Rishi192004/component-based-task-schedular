# Component-Based Task Scheduler

A high-performance, modular task scheduling library written in **C++17** for Windows. It implements a component-based design inspired by Microsoft's Component Object Model (COM), featuring interface segregation, strict encapsulation, reference-counted resource management, and polymorphic factory creation.

The project highlights **SOLID software engineering principles**, **GoF design patterns**, and utilizes raw **Win32 threading and synchronization primitives** (`CreateThread`, `CRITICAL_SECTION`, and Win32 event objects) for high-concurrency performance.

---

## Key Features

1. **COM-Style Component Design**:
   - Explicit pure virtual interfaces (`ITask`, `ISchedulingStrategy`, `ITaskScheduler`, `ISchedulerFactory`).
   - Reference-counted lifetime management implemented via an thread-safe atomic `AddRef`/`Release` system.
   - Clean interface-based pointer ownership using a custom `ComPtr<T>` smart pointer.

2. **Pluggable Scheduling Strategies (Strategy Pattern)**:
   - **FIFO**: First-In-First-Out task processing.
   - **Priority**: Task queue ordered by execution priority levels (higher numbers run first).
   - **Round-Robin**: Group/Category-based round-robin scheduling. Prevents thread starvation by rotating task execution across distinct client groups.

3. **Win32 Thread Pool Architecture**:
   - Worker threads spawned via `CreateThread` waiting on synchronization event handles.
   - Cascading thread wakeups using auto-reset events to minimize queue latency under heavy load.
   - Thread-safe queues protected by lightweight, low-contention `CRITICAL_SECTION` mutexes.

4. **Robust Testing & Benchmarking**:
   - Comprehensive unit test suite using **GoogleTest** validating scheduling logic correctness and thread safety under concurrent load.
   - Visual performance demo app showcasing scheduling strategies.

---

## Directory Structure

```
scheduler/
│
├── include/
│   ├── Scheduler/
│   │   ├── ISchedulerUnknown.h    # Core Win32 COM macros and definitions
│   │   ├── ComPtr.h               # Custom COM-style smart pointer
│   │   ├── ComBase.h              # Thread-safe atomic reference-counting base
│   │   ├── ITask.h                # Unit of work interface
│   │   ├── ISchedulingStrategy.h   # Scheduling queue interface
│   │   ├── ITaskScheduler.h       # Scheduler interface
│   │   └── ISchedulerFactory.h    # Factory interface
│   │
│   ├── strategies/
│   │   ├── FifoStrategy.h         # FIFO strategy header
│   │   ├── PriorityStrategy.h     # Priority strategy header
│   │   └── RoundRobinStrategy.h   # Round-Robin strategy header
│   │
│   └── Win32TaskScheduler.h       # Win32 Scheduler concrete header
│
├── src/
│   ├── strategies/
│   │   ├── FifoStrategy.cpp
│   │   ├── PriorityStrategy.cpp
│   │   └── RoundRobinStrategy.cpp
│   │
│   ├── SchedulerFactory.cpp       # Factory implementation
│   ├── Win32TaskScheduler.cpp     # Win32 Scheduler implementation
│   └── main.cpp                   # Visual performance demo runner
│
├── tests/
│   ├── GTestFix.h                 # Workaround for GoogleTest under Win32 MinGW
│   ├── StrategyTests.cpp          # Unit tests for scheduling strategies
│   ├── SchedulerTests.cpp         # Concurrency and scheduler unit tests
│   └── gtest_main.cpp             # GoogleTest main runner
│
├── thirdparty/
│   └── googletest/                # GoogleTest framework dependency
│
└── Makefile                       # Build system instructions
```

---

## Build and Run Instructions

### Prerequisites
- Windows environment.
- GNU C++ compiler (`g++` supporting C++17) and `mingw32-make` (or `make`) in system PATH.

### Building the Project
Run the following command in the project root:
```bash
mingw32-make
```
This generates two executables:
- `scheduler_demo.exe`: The interactive strategy and performance demo.
- `scheduler_tests.exe`: GoogleTest suite.

### Running the Demo
```bash
.\scheduler_demo.exe
```

### Running the Tests
```bash
.\scheduler_tests.exe
```

### Cleaning Build Artifacts
```bash
mingw32-make clean
```
