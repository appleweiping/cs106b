/*
 * SimpleTest.h  (console re-implementation of the CS106B testing framework)
 * -------------------------------------------------------------------------
 * CS106B assignments express their tests with a small set of macros:
 *
 *   PROVIDED_TEST("name") { ... }   // instructor-authored test case
 *   STUDENT_TEST("name")  { ... }   // student-authored test case
 *   EXPECT(cond)                    // fail unless cond is true
 *   EXPECT_EQUAL(a, b)              // fail unless a == b (values printed)
 *   EXPECT_ERROR(expr)              // fail unless expr calls error()/throws
 *   EXPECT_NO_ERROR(expr)           // fail if expr throws
 *   TIME_OPERATION(size, expr)      // report wall-clock time for expr
 *
 * The real Stanford harness is Qt-based and pops up a GUI; this is a
 * headless, console-only shim with the same macro surface and semantics so
 * the algorithmic solutions can be verified end-to-end on this machine.
 * Call runSimpleTests() from main() (see SimpleTest.cpp) to run every
 * registered test and print a summary. runSimpleTests() returns the number
 * of failing tests, which the runner uses as the process exit code.
 */
#ifndef _simpletest_h
#define _simpletest_h

#include <chrono>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "error.h"

namespace simpletest {

enum class TestType { PROVIDED, STUDENT };

/* One assertion failure inside a test. */
struct Failure {
    std::string expr;
    std::string detail;
    std::string file;
    int line;
};

/* Thrown internally to abort a test as soon as an assertion fails. */
struct TestFailedException {
    Failure failure;
};

struct TestCase {
    std::string name;
    TestType type;
    std::function<void()> body;
    std::string file;
    int line;
};

/* Singleton registry of all tests declared via the macros. */
class Registry {
public:
    static Registry& instance() {
        static Registry r;
        return r;
    }
    void add(const TestCase& tc) { _tests.push_back(tc); }
    const std::vector<TestCase>& tests() const { return _tests; }
private:
    std::vector<TestCase> _tests;
};

struct AutoRegister {
    AutoRegister(const std::string& name, TestType type,
                 std::function<void()> body, const char* file, int line) {
        Registry::instance().add(TestCase{name, type, std::move(body), file, line});
    }
};

/* Runs every registered test; returns the count of failing tests. */
int runAll(const std::string& moduleLabel = "");

/* --- assertion primitives (used by the macros below) --- */

inline void failAssertion(const std::string& expr, const std::string& detail,
                          const char* file, int line) {
    throw TestFailedException{Failure{expr, detail, file, line}};
}

template <typename T, typename U>
void expectEqual(const T& a, const U& b, const std::string& exprA,
                 const std::string& exprB, const char* file, int line) {
    if (!(a == b)) {
        std::ostringstream oss;
        oss << exprA << " (" << a << ") should equal " << exprB << " (" << b << ")";
        failAssertion(exprA + " == " + exprB, oss.str(), file, line);
    }
}

inline void expectTrue(bool cond, const std::string& expr,
                       const char* file, int line) {
    if (!cond) failAssertion(expr, expr + " was false", file, line);
}

} // namespace simpletest

/* ---- public macros ---- */

#define SIMPLETEST_CAT2(a, b) a##b
#define SIMPLETEST_CAT(a, b) SIMPLETEST_CAT2(a, b)

#define PROVIDED_TEST(name)                                                      \
    static void SIMPLETEST_CAT(_st_body_, __LINE__)();                           \
    static ::simpletest::AutoRegister SIMPLETEST_CAT(_st_reg_, __LINE__)(        \
        name, ::simpletest::TestType::PROVIDED,                                  \
        &SIMPLETEST_CAT(_st_body_, __LINE__), __FILE__, __LINE__);               \
    static void SIMPLETEST_CAT(_st_body_, __LINE__)()

#define STUDENT_TEST(name)                                                       \
    static void SIMPLETEST_CAT(_st_body_, __LINE__)();                           \
    static ::simpletest::AutoRegister SIMPLETEST_CAT(_st_reg_, __LINE__)(        \
        name, ::simpletest::TestType::STUDENT,                                   \
        &SIMPLETEST_CAT(_st_body_, __LINE__), __FILE__, __LINE__);               \
    static void SIMPLETEST_CAT(_st_body_, __LINE__)()

#define EXPECT(cond) \
    ::simpletest::expectTrue((cond), #cond, __FILE__, __LINE__)

#define EXPECT_EQUAL(a, b) \
    ::simpletest::expectEqual((a), (b), #a, #b, __FILE__, __LINE__)

/* Passes iff evaluating expr raises an ErrorException (or std::exception). */
#define EXPECT_ERROR(expr)                                                       \
    do {                                                                         \
        bool _threw = false;                                                     \
        try { (void)(expr); } catch (const ::std::exception&) { _threw = true; } \
        catch (...) { _threw = true; }                                           \
        if (!_threw)                                                             \
            ::simpletest::failAssertion(#expr, #expr " did not call error()",    \
                                        __FILE__, __LINE__);                      \
    } while (0)

/* Passes iff evaluating expr does NOT throw. */
#define EXPECT_NO_ERROR(expr)                                                    \
    do {                                                                         \
        try { (void)(expr); }                                                    \
        catch (const ::std::exception& _e) {                                     \
            ::simpletest::failAssertion(#expr,                                   \
                std::string(#expr " unexpectedly threw: ") + _e.what(),          \
                __FILE__, __LINE__);                                             \
        }                                                                        \
    } while (0)

/* Times expr, which processes a problem of the given size, and prints the
 * elapsed wall-clock time. Used by the Big-O timing assignments. */
#define TIME_OPERATION(size, expr)                                               \
    do {                                                                         \
        auto _start = ::std::chrono::high_resolution_clock::now();               \
        (expr);                                                                  \
        auto _end = ::std::chrono::high_resolution_clock::now();                 \
        double _ms = ::std::chrono::duration<double, ::std::milli>(              \
                         _end - _start).count();                                 \
        ::std::cout << "    TIME_OPERATION " << #expr << " (size " << (size)     \
                    << ") completed in " << _ms << " ms" << ::std::endl;         \
    } while (0)

#endif // _simpletest_h
