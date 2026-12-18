CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined -Iinclude
CONSOLE_SRC = src/main.cpp src/console.cpp src/console_ui.cpp src/title_search.cpp
LIB_SRC = src/linked_list.cpp src/hash_table.cpp src/int_queue.cpp src/graph.cpp \
          src/ranking.cpp src/loader.cpp src/loader_csv.cpp
TESTS = test_smoke test_list test_hash test_graph test_ranking test_loader \
        test_edge_cases test_integration test_console_ui
# \b stops std::set matching std::setw / std::setprecision.
BANNED = std::(vector|list|forward_list|deque|stack|queue|priority_queue|map|multimap|unordered_map|unordered_multimap|set|multiset|unordered_set|unordered_multiset|array)\b|<(vector|list|forward_list|deque|stack|queue|priority_queue|map|multimap|unordered_map|unordered_multimap|set|multiset|unordered_set|unordered_multiset|array)>

all: neurolineage

neurolineage: $(CONSOLE_SRC) $(LIB_SRC) $(wildcard include/*.h) src/loader_csv.h
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude -o $@ $(CONSOLE_SRC) $(LIB_SRC)

test_console_ui: tests/test_console_ui.cpp src/console_ui.cpp src/title_search.cpp
	$(CXX) $(CXXFLAGS) -o $@ $^

# Each test has its own main(), so it is built from its own file plus the library sources.
test_%: tests/test_%.cpp $(LIB_SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Independent scenarios are labelled separately from course-file tests.
named-cases:
	python3 -B tools/verify.py --suite cases --sanitize

tests: named-cases $(TESTS)
	@for t in $(TESTS); do echo "== $$t =="; ./$$t || exit 1; done

# Optimised build for the ONE timing experiment only (no sanitizer).
timing: timing/timing.cpp src/linked_list.cpp src/hash_table.cpp
	$(CXX) -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude -o timing_bin $^

# Project check: run tests, scan src and include for container spellings, and count TODO files.
# A green result with TODO files remaining is NOT progress: the count is printed.
check: tests
	@if grep -rnE "$(BANNED)" src include; then echo "FAIL: banned container found"; exit 1; else echo "OK: no banned containers in src/ and include/"; fi
	@n=$$(grep -rl "TODO" src tests timing | wc -l); echo "NOTE: $$n file(s) still contain TODO (make final fails until this is 0)"

# Clean sanitizer test rebuild for checkpoint evidence.
fresh: clean
	$(MAKE) check

# Pending final clean-build check: clean test rebuild and a TODO scan in src, include, tests and timing.
final: fresh
	@if grep -rn "TODO" src include tests timing; then echo "FAIL: TODO markers remain"; exit 1; else echo "OK: no TODO markers"; fi

clean:
	rm -f neurolineage timing_bin $(TESTS)

.PHONY: all named-cases tests timing check fresh final clean
