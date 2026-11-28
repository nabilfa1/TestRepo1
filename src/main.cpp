#include <cstdlib>
#include <iostream>
#include <string>

#include "converter.h"

namespace {

void print_usage(const char* program) {
    std::cerr << "Usage: " << program << " <value> <from-unit> <to-unit>\n"
              << "       " << program << " --list\n"
              << "Example: " << program << " 10 km mi\n";
}

void print_units() {
    for (auto category : {units::Category::Length, units::Category::Mass, units::Category::Temperature}) {
        std::cout << units::to_string(category) << ":";
        for (const auto& unit : units::units_in(category)) std::cout << ' ' << unit;
        std::cout << '\n';
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string(argv[1]) == "--list") {
        print_units();
        return EXIT_SUCCESS;
    }
    if (argc != 4) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    double value = 0.0;
    try {
        std::size_t parsed = 0;
        value = std::stod(argv[1], &parsed);
        if (parsed != std::string(argv[1]).size()) throw std::invalid_argument("trailing characters");
    } catch (const std::exception&) {
        std::cerr << "Error: '" << argv[1] << "' is not a number\n";
        return EXIT_FAILURE;
    }

    try {
        double result = units::convert(value, argv[2], argv[3]);
        std::cout << value << ' ' << argv[2] << " = " << result << ' ' << argv[3] << '\n';
    } catch (const units::ConversionError& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
