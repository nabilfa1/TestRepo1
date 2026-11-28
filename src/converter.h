#pragma once

#include <stdexcept>
#include <string>
#include <vector>

namespace units {

// The kind of quantity a unit measures. Only units of the same kind can be converted.
enum class Category { Length, Mass, Temperature };

std::string to_string(Category category);

// Thrown when a unit is unknown or two units cannot be converted into each other.
class ConversionError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Converts `value` from the unit named `from` to the unit named `to`, e.g. convert(1, "km", "m") == 1000.
double convert(double value, const std::string& from, const std::string& to);

// Returns the category of a unit, or throws ConversionError if the unit is unknown.
Category category_of(const std::string& unit);

// Lists every supported unit symbol in a category.
std::vector<std::string> units_in(Category category);

}  // namespace units
