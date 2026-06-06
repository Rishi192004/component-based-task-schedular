CXX = g++
CXXFLAGS = -std=gnu++17 -Wall -Wextra -Iinclude -Ithirdparty/googletest/googletest/include

# Folders
SRC_DIR = src
STRATEGIES_DIR = src/strategies
INCLUDE_DIR = include
TESTS_DIR = tests

# Objects
LIB_OBJS = $(SRC_DIR)/SchedulerFactory.o \
           $(STRATEGIES_DIR)/FifoStrategy.o \
           $(STRATEGIES_DIR)/PriorityStrategy.o \
           $(STRATEGIES_DIR)/RoundRobinStrategy.o \
           $(SRC_DIR)/Win32TaskScheduler.o

DEMO_OBJS = $(SRC_DIR)/main.o

TEST_OBJS = $(TESTS_DIR)/StrategyTests.o \
            $(TESTS_DIR)/SchedulerTests.o \
            $(TESTS_DIR)/gtest_main.o

# GoogleTest config
GTEST_DIR = thirdparty/googletest/googletest
GTEST_INC = -I$(GTEST_DIR)/include -I$(GTEST_DIR)
GTEST_OBJ = gtest-all.o
TEST_FLAGS = -DGTEST_IS_THREADSAFE=0 -DGTEST_HAS_NOTIFICATION_=1 -include tests/GTestFix.h

# Targets
all: scheduler_demo.exe scheduler_tests.exe

scheduler_demo.exe: $(LIB_OBJS) $(DEMO_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ -luuid

scheduler_tests.exe: $(LIB_OBJS) $(TEST_OBJS) $(GTEST_OBJ)
	$(CXX) $(CXXFLAGS) $(TEST_FLAGS) -o $@ $^ -luuid

# Rule for building gtest-all.o
$(GTEST_OBJ): $(GTEST_DIR)/src/gtest-all.cc
	$(CXX) $(CXXFLAGS) $(GTEST_INC) $(TEST_FLAGS) -c $< -o $@

# Pattern rules for test folder
tests/%.o: tests/%.cpp
	$(CXX) $(CXXFLAGS) $(TEST_FLAGS) -c $< -o $@

# Pattern rules for src folder
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /Q /F src\\*.o src\\strategies\\*.o tests\\*.o *.exe *.o 2>NUL
