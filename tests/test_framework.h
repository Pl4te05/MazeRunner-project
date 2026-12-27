#ifndef TEST_FRAMEWORK_H_
#define TEST_FRAMEWORK_H_

#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace mrtest {

struct TestCase {
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int& failedChecks() {
    static int count = 0;
    return count;
}

// Constructing one of these (via the TEST macro) registers a test.
struct Registrar {
    Registrar(const std::string& name, std::function<void()> body) {
        registry().push_back({name, std::move(body)});
    }
};

inline int runAll() {
    int failedTests = 0;
    for (const TestCase& test : registry()) {
        const int before = failedChecks();
        try {
            test.body();
        } catch (const std::exception& e) {
            ++failedChecks();
            std::cout << "    Unexpected exception: " << e.what() << "\n";
        } catch (...) {
            ++failedChecks();
            std::cout << "    Unexpected non-standard exception\n";
        }
        const bool passed = failedChecks() == before;
        std::cout << (passed ? "[PASS] " : "[FAIL] ") << test.name << "\n";
        if (!passed) {
            ++failedTests;
        }
    }
    const int total = static_cast<int>(registry().size());
    std::cout << "\n" << (total - failedTests) << " of " << total
              << " tests passed\n";
    return failedTests == 0 ? 0 : 1;
}

}  // namespace mrtest

#define TEST(name)                                          \
    static void name();                                     \
    static mrtest::Registrar registrar_##name(#name, name); \
    static void name()

// Note: don't put brace-initialisers with commas inside CHECK; use pos(r, c).
#define CHECK(condition)                                                  \
    do {                                                                  \
        if (!(condition)) {                                               \
            ++mrtest::failedChecks();                                     \
            std::cout << "    CHECK failed: " #condition " ("             \
                      << __FILE__ << ":" << __LINE__ << ")\n";            \
        }                                                                 \
    } while (0)

#endif /* TEST_FRAMEWORK_H_ */
