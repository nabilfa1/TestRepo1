cmake_minimum_required(VERSION 3.14)
project(UnitConverter VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# The conversion logic lives in a small library so the CLI and the tests share it.
add_library(converter src/converter.cpp)
target_include_directories(converter PUBLIC src)
target_compile_options(converter PRIVATE -Wall -Wextra -Wpedantic)

add_executable(unitconv src/main.cpp)
target_link_libraries(unitconv PRIVATE converter)
target_compile_options(unitconv PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
add_executable(converter_tests tests/converter_tests.cpp)
target_link_libraries(converter_tests PRIVATE converter)
add_test(NAME converter_tests COMMAND converter_tests)

# End-to-end checks of the command-line program itself.
add_test(NAME cli_km_to_mi COMMAND unitconv 10 km mi)
set_tests_properties(cli_km_to_mi PROPERTIES PASS_REGULAR_EXPRESSION "10 km = 6\\.21371 mi")
add_test(NAME cli_rejects_mixed_units COMMAND unitconv 1 kg m)
set_tests_properties(cli_rejects_mixed_units PROPERTIES WILL_FAIL TRUE)
