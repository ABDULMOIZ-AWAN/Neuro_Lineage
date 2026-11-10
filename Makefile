CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude
TESTS = test_smoke

test_smoke: tests/test_smoke.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^
