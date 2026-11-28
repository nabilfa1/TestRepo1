// A tiny self-contained test runner, so the project builds with no downloads.
#include <cmath>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include "converter.h"

namespace {

int failures = 0;

void expect_near(double actual, double expected, const std::string& what, double tolerance = 1e-9) {
    if (std::fabs(actual - expected) > tolerance) {
        std::cerr << "FAIL: " << what << ": expected " << expected << ", got " << actual << '\n';
        ++failures;
    }
}

void expect_throws(const std::function<void()>& fn, const std::string& what) {
    try {
        fn();
    } catch (const units::ConversionError&) {
        return;
    }
    std::cerr << "FAIL: " << what << ": expected a ConversionError\n";
    ++failures;
}

void test_length() {
    expect_near(units::convert(1, "km", "m"), 1000, "1 km in m");
    expect_near(units::convert(12, "in", "ft"), 1, "12 in in ft");
    expect_near(units::convert(1, "mi", "km"), 1.609344, "1 mi in km");
    expect_near(units::convert(250, "cm", "m"), 2.5, "250 cm in m");
}

void test_mass() {
    expect_near(units::convert(1, "kg", "g"), 1000, "1 kg in g");
    expect_near(units::convert(16, "oz", "lb"), 1, "16 oz in lb");
    expect_near(units::convert(1, "lb", "kg"), 0.45359237, "1 lb in kg");
}

void test_temperature() {
    expect_near(units::convert(0, "C", "F"), 32, "0 C in F");
    expect_near(units::convert(100, "C", "F"), 212, "100 C in F");
    expect_near(units::convert(-40, "F", "C"), -40, "-40 F in C");
    expect_near(units::convert(0, "K", "C"), -273.15, "0 K in C");
    expect_near(units::convert(98.6, "F", "C"), 37, "98.6 F in C", 1e-9);
}

void test_round_trip() {
    expect_near(units::convert(units::convert(42, "ft", "mm"), "mm", "ft"), 42, "ft -> mm -> ft");
    expect_near(units::convert(units::convert(21.5, "C", "K"), "K", "C"), 21.5, "C -> K -> C");
}

void test_same_unit() { expect_near(units::convert(7.25, "m", "m"), 7.25, "m to m is unchanged"); }

void test_errors() {
    expect_throws([] { units::convert(1, "kg", "m"); }, "mass to length");
    expect_throws([] { units::convert(1, "parsec", "m"); }, "unknown source unit");
    expect_throws([] { units::convert(1, "m", "furlong"); }, "unknown target unit");
    expect_throws([] { units::convert(-1, "K", "C"); }, "below absolute zero");
}

void test_categories() {
    if (units::category_of("lb") != units::Category::Mass) {
        std::cerr << "FAIL: lb should be a mass unit\n";
        ++failures;
    }
    if (units::units_in(units::Category::Temperature).size() != 3) {
        std::cerr << "FAIL: expected 3 temperature units\n";
        ++failures;
    }
}

}  // namespace

int main() {
    const std::vector<std::pair<std::string, std::function<void()>>> tests = {
        {"length", test_length},         {"mass", test_mass},
        {"temperature", test_temperature}, {"round_trip", test_round_trip},
        {"same_unit", test_same_unit},   {"errors", test_errors},
        {"categories", test_categories},
    };
    for (const auto& [name, test] : tests) {
        int before = failures;
        test();
        std::cout << (failures == before ? "PASS " : "FAIL ") << name << '\n';
    }
    std::cout << (failures == 0 ? "All tests passed\n" : std::to_string(failures) + " check(s) failed\n");
    return failures == 0 ? 0 : 1;
}
