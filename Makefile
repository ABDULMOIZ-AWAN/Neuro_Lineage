CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude
LIB_SRC = src/linked_list.cpp src/loader.cpp src/loader_csv.cpp
TESTS = test_smoke test_list test_loader

neurolineage: src/main.cpp $(LIB_SRC)
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude -o $@ $^
