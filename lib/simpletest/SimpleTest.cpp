/*
 * SimpleTest.cpp  (console re-implementation of the CS106B testing framework)
 * ---------------------------------------------------------------------------
 * Implements runAll(): iterates every registered test, executes its body,
 * catches assertion failures and stray exceptions, and prints a per-test
 * PASS/FAIL line plus a summary. Returns the number of failing tests.
 */
#include "SimpleTest.h"

#include <iostream>
#include <string>

namespace simpletest {

int runAll(const std::string& moduleLabel) {
    const auto& tests = Registry::instance().tests();

    if (!moduleLabel.empty()) {
        std::cout << "========================================================\n";
        std::cout << " SimpleTest: " << moduleLabel << "\n";
        std::cout << "========================================================\n";
    }

    int passed = 0;
    int failed = 0;

    for (const auto& tc : tests) {
        const char* tag = (tc.type == TestType::PROVIDED) ? "[PROVIDED]" : "[STUDENT] ";
        std::cout << tag << " " << tc.name << " ... ";
        std::cout.flush();

        try {
            tc.body();
            std::cout << "PASS\n";
            passed++;
        } catch (const TestFailedException& ex) {
            std::cout << "FAIL\n";
            std::cout << "      at " << ex.failure.file << ":" << ex.failure.line << "\n";
            std::cout << "      " << ex.failure.detail << "\n";
            failed++;
        } catch (const ErrorException& ex) {
            std::cout << "FAIL (uncaught error: " << ex.getMessage() << ")\n";
            failed++;
        } catch (const std::exception& ex) {
            std::cout << "FAIL (uncaught exception: " << ex.what() << ")\n";
            failed++;
        } catch (...) {
            std::cout << "FAIL (uncaught non-standard exception)\n";
            failed++;
        }
    }

    std::cout << "--------------------------------------------------------\n";
    std::cout << "Summary: " << passed << " passed, " << failed << " failed, "
              << (passed + failed) << " total.\n";
    if (failed == 0) {
        std::cout << "ALL TESTS PASSED.\n";
    }
    std::cout << "========================================================\n";
    return failed;
}

} // namespace simpletest
