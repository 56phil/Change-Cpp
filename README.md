# Change C++

Brute-force count of the ways to make change for a dollar using
half-dollars (50c), quarters (25c), dimes (10c), nickels (5c) and
pennies (1c). The program prints the total number of combinations.

## Requirements

- CMake 3.23 or newer
- A C++17 compiler (AppleClang, Clang or GCC)
- Ninja (used by the presets)
- Optional tooling: `clang-format`, `clang-tidy`
- Catch2 v3 is used for tests; if it is not installed, CMake fetches
  v3.8.1 automatically.

## Build and run

```sh
cmake --preset debug
cmake --build --preset debug
./build/debug/change-cpp
```

Expected output:

```
There are 292 ways to make change for a buck.
```

Use `--help` to print usage. Presets `debug`, `release`, `asan`
(AddressSanitizer + UBSan) and `ci` (release with `-Werror`) are
provided.

## Tests

```sh
ctest --preset debug
```

Tests use Catch2 and cover the dollar count plus additional coin sets,
edge cases and CLI smoke checks.

## Tooling

```sh
cmake --build --preset debug --target format        # apply clang-format
cmake --build --preset debug --target format-check  # verify formatting
cmake --build --preset debug --target tidy          # run clang-tidy
```

## Continuous integration

`.github/workflows/ci.yml` runs on `ubuntu-latest` for pushes and pull
requests: it configures the `ci` preset, builds, runs `ctest`, checks
formatting and runs clang-tidy.

## Project layout

```
CMakeLists.txt          build definition
CMakePresets.json       configure/build/test presets
src/count_change.hpp    countChange() declaration
src/count_change.cpp    countChange() implementation
src/main.cpp            command-line entry point
tests/                  Catch2 tests
```
