#pragma once

#include <iostream>
#include <string>
#include <sstream>

// Simple test framework (minimal dependencies)
namespace {

int test_count = 0;
int test_passed = 0;
int test_failed = 0;

void ASSERT_TRUE(bool condition, const std::string& message) {
    test_count++;
    if (condition) {
        test_passed++;
        std::cout << "✓ " << message << std::endl;
    } else {
        test_failed++;
        std::cout << "✗ FAILED: " << message << std::endl;
    }
}

void ASSERT_FALSE(bool condition, const std::string& message) {
    ASSERT_TRUE(!condition, message);
}

template<typename T>
void ASSERT_EQ(const T& a, const T& b, const std::string& message) {
    ASSERT_TRUE(a == b, message);
}

void ASSERT_THROWS(std::function<void()> fn, const std::string& message) {
    test_count++;
    try {
        fn();
        test_failed++;
        std::cout << "✗ FAILED: " << message << " (no exception thrown)" << std::endl;
    } catch (...) {
        test_passed++;
        std::cout << "✓ " << message << std::endl;
    }
}

void print_results() {
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "Test Results: " << test_passed << "/" << test_count << " passed";
    if (test_failed > 0) {
        std::cout << ", " << test_failed << " failed";
    }
    std::cout << std::endl;
    std::cout << std::string(50, '=') << std::endl;
}

} // namespace
