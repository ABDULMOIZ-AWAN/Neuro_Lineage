// Component owner: Owais bin Fahim (independent verification).
#pragma once
// Independent verification harness.
#include "check.h"
#include <algorithm>
#include <exception>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace cases {
inline int passed = 0, failed = 0;

template<class T> std::string display(const T& value) {
    std::ostringstream out;
    out << std::boolalpha << value;
    return out.str();
}
template<class T> std::string display(const std::vector<T>& values) {
    std::ostringstream out;
    out << '[';
    for (const auto& value : values) out << ' ' << display(value);
    return out.str() + " ]";
}

template<class A, class B>
void equal(const char* label, const A& actual, const B& expected) {
    const bool matches = actual == expected;
    CHECK(matches);
    if (!matches) throw std::runtime_error(std::string(label) + " expected " + display(expected)
                                            + ", observed " + display(actual));
}
template<class F> void run(const char* name, F test) {
    std::cout << "CASE " << name << std::endl;
    const int before = check_detail::passed;
    try {
        test();
        if (check_detail::passed == before) throw std::runtime_error("expected assertions, observed zero");
        ++passed;
        std::cout << "PASS CASE " << name << '\n';
    } catch (const std::exception& e) {
        ++failed;
        std::cout << "FAIL CASE " << name << " | " << e.what() << '\n';
    }
}
inline int finish() {
    const int checks = checkSummary();
    std::cout << "Cases " << passed << " passed, " << failed << " failed | Assertions "
              << check_detail::passed << " passed, " << check_detail::failed << " failed\n";
    if (passed + failed != 6)
        std::cout << "Expected 6 named cases, observed " << passed + failed << '\n';
    return checks || failed || passed != 6;
}
inline void contains(const std::string& text, const std::string& fragment) {
    if (text.find(fragment) == std::string::npos) {
        CHECK(false);
        throw std::runtime_error("expected fragment [" + fragment + "], observed [" + text + "]");
    }
    CHECK(true);
}
}
#define EXPECT(actual, ...) cases::equal(#actual, (actual), (__VA_ARGS__))
