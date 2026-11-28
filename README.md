# TestRepo1: unitconv

A small command-line unit converter written in C++17, with a CMake build and unit tests.

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Usage

```sh
./build/unitconv 10 km mi      # 10 km = 6.21371 mi
./build/unitconv 100 C F       # 100 C = 212 F
./build/unitconv --list        # show every supported unit
```

Supported units:

| Category    | Units                          |
|-------------|--------------------------------|
| Length      | mm, cm, m, km, in, ft, yd, mi  |
| Mass        | g, kg, oz, lb                  |
| Temperature | C, F, K                        |

Converting between categories (say kg to m), unknown units, and temperatures below absolute zero are reported as errors.

## Layout

- `src/converter.h`, `src/converter.cpp`: the conversion library
- `src/main.cpp`: the `unitconv` command-line program
- `tests/converter_tests.cpp`: unit tests (no external test framework needed), plus two CLI checks in `CMakeLists.txt`
