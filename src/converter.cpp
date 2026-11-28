#include "converter.h"

#include <map>

namespace units {
namespace {

struct UnitInfo {
    Category category;
    // For length and mass: how many base units (metres or kilograms) one of this unit is.
    // Temperature is not a simple scale, so it is handled separately.
    double to_base;
};

const std::map<std::string, UnitInfo>& unit_table() {
    static const std::map<std::string, UnitInfo> table = {
        // Length, base unit: metre
        {"mm", {Category::Length, 0.001}},
        {"cm", {Category::Length, 0.01}},
        {"m", {Category::Length, 1.0}},
        {"km", {Category::Length, 1000.0}},
        {"in", {Category::Length, 0.0254}},
        {"ft", {Category::Length, 0.3048}},
        {"yd", {Category::Length, 0.9144}},
        {"mi", {Category::Length, 1609.344}},
        // Mass, base unit: kilogram
        {"g", {Category::Mass, 0.001}},
        {"kg", {Category::Mass, 1.0}},
        {"oz", {Category::Mass, 0.028349523125}},
        {"lb", {Category::Mass, 0.45359237}},
        // Temperature
        {"C", {Category::Temperature, 0.0}},
        {"F", {Category::Temperature, 0.0}},
        {"K", {Category::Temperature, 0.0}},
    };
    return table;
}

const UnitInfo& lookup(const std::string& unit) {
    auto it = unit_table().find(unit);
    if (it == unit_table().end()) {
        throw ConversionError("unknown unit: " + unit);
    }
    return it->second;
}

double to_kelvin(double value, const std::string& unit) {
    if (unit == "C") return value + 273.15;
    if (unit == "F") return (value - 32.0) * 5.0 / 9.0 + 273.15;
    return value;  // already K
}

double from_kelvin(double kelvin, const std::string& unit) {
    if (unit == "C") return kelvin - 273.15;
    if (unit == "F") return (kelvin - 273.15) * 9.0 / 5.0 + 32.0;
    return kelvin;
}

}  // namespace

std::string to_string(Category category) {
    switch (category) {
        case Category::Length: return "length";
        case Category::Mass: return "mass";
        case Category::Temperature: return "temperature";
    }
    return "unknown";
}

Category category_of(const std::string& unit) { return lookup(unit).category; }

double convert(double value, const std::string& from, const std::string& to) {
    const UnitInfo& src = lookup(from);
    const UnitInfo& dst = lookup(to);
    if (src.category != dst.category) {
        throw ConversionError("cannot convert " + to_string(src.category) + " (" + from + ") to " +
                              to_string(dst.category) + " (" + to + ")");
    }
    if (src.category == Category::Temperature) {
        double kelvin = to_kelvin(value, from);
        if (kelvin < 0.0) {
            throw ConversionError("temperature is below absolute zero");
        }
        return from_kelvin(kelvin, to);
    }
    return value * src.to_base / dst.to_base;
}

std::vector<std::string> units_in(Category category) {
    std::vector<std::string> result;
    for (const auto& [name, info] : unit_table()) {
        if (info.category == category) result.push_back(name);
    }
    return result;
}

}  // namespace units
