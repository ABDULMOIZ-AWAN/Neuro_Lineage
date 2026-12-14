CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude
LIB_SRC = src/linked_list.cpp src/hash_table.cpp src/ranking.cpp src/loader.cpp src/loader_csv.cpp
TESTS = test_smoke test_list test_hash test_ranking test_loader test_edge_cases test_console_ui
