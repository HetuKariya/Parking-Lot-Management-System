#pragma once
// Tiny header-only test harness. Keeps the project buildable with zero
// external dependencies (no network fetch of GoogleTest needed).
// Swap this for GoogleTest/Catch2 in a real CI pipeline if you want
// richer matchers -- the test bodies below would barely change.
#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <cmath>

struct TestCase
{
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCase> &registry()
{
    static std::vector<TestCase> tests;
    return tests;
}

struct TestRegistrar
{
    TestRegistrar(const std::string &name, std::function<void()> fn)
    {
        registry().push_back({name, std::move(fn)});
    }
};

#define TEST(name)                                      \
    void name();                                        \
    static TestRegistrar registrar_##name(#name, name); \
    void name()

class AssertionFailure : public std::runtime_error
{
public:
    explicit AssertionFailure(const std::string &msg) : std::runtime_error(msg) {}
};

#define ASSERT_TRUE(cond) \
    if (!(cond))          \
        throw AssertionFailure(std::string("ASSERT_TRUE failed: ") + #cond + " at " + __FILE__ + ":" + std::to_string(__LINE__));

#define ASSERT_EQ(a, b) \
    if (!((a) == (b)))  \
        throw AssertionFailure(std::string("ASSERT_EQ failed: ") + #a + " != " + #b + " at " + __FILE__ + ":" + std::to_string(__LINE__));

#define ASSERT_NEAR(a, b, eps)        \
    if (std::fabs((a) - (b)) > (eps)) \
        throw AssertionFailure(std::string("ASSERT_NEAR failed: ") + #a + " vs " + #b + " at " + __FILE__ + ":" + std::to_string(__LINE__));

#define ASSERT_THROWS(expr, exType)                                                                                                                \
    {                                                                                                                                              \
        bool threw = false;                                                                                                                        \
        try                                                                                                                                        \
        {                                                                                                                                          \
            expr;                                                                                                                                  \
        }                                                                                                                                          \
        catch (const exType &)                                                                                                                     \
        {                                                                                                                                          \
            threw = true;                                                                                                                          \
        }                                                                                                                                          \
        if (!threw)                                                                                                                                \
            throw AssertionFailure(std::string("ASSERT_THROWS failed: expected ") + #exType + " at " + __FILE__ + ":" + std::to_string(__LINE__)); \
    }

inline int runAllTests()
{
    int failed = 0;
    for (auto &t : registry())
    {
        try
        {
            t.fn();
            std::cout << "[PASS] " << t.name << "\n";
        }
        catch (const std::exception &e)
        {
            std::cout << "[FAIL] " << t.name << " -> " << e.what() << "\n";
            ++failed;
        }
    }
    std::cout << "\n"
              << (registry().size() - failed) << "/" << registry().size() << " tests passed.\n";
    return failed == 0 ? 0 : 1;
}
