CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wconversion
CPPFLAGS ?= -Iinclude

TARGET := build/storm-sched
SOURCES := src/main.cpp src/scheduling.cpp

.PHONY: all test clean
all: $(TARGET)

$(TARGET): $(SOURCES) include/sched/scheduling.hpp
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SOURCES) -o $@

test: $(TARGET)
	python3 tests/test_algorithms.py $(TARGET)

clean:
	rm -rf build
