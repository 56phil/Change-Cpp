cmake_minimum_required(VERSION 3.20)
project(change_cpp VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(CHANGE_CPP_WERROR "Treat compiler warnings as errors" OFF)
option(CHANGE_CPP_SANITIZE "Build with AddressSanitizer and UBSan" OFF)

function(enable_project_warnings target)
  if(CMAKE_CXX_COMPILER_ID MATCHES "AppleClang|Clang|GNU")
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic
      -Wshadow)
    if(CHANGE_CPP_WERROR)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()

if(CHANGE_CPP_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

# --- Targets ----------------------------------------------------------------

add_library(change_cpp_core STATIC src/count_change.cpp)
target_include_directories(change_cpp_core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/src)
enable_project_warnings(change_cpp_core)

add_executable(change-cpp src/main.cpp)
target_link_libraries(change-cpp PRIVATE change_cpp_core)
enable_project_warnings(change-cpp)

include(GNUInstallDirs)
install(TARGETS change-cpp RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# --- Tests ------------------------------------------------------------------

include(CTest)
if(BUILD_TESTING)
  find_package(Catch2 3 QUIET)
  if(NOT Catch2_FOUND)
    include(FetchContent)
    FetchContent_Declare(Catch2
      GIT_REPOSITORY https://github.com/catchorg/Catch2.git
      GIT_TAG v3.8.1)
    FetchContent_MakeAvailable(Catch2)
  endif()

  add_executable(change_cpp_tests tests/test_count_change.cpp)
  target_link_libraries(change_cpp_tests PRIVATE
    change_cpp_core Catch2::Catch2WithMain)
  enable_project_warnings(change_cpp_tests)

  include(Catch)
  catch_discover_tests(change_cpp_tests)

  add_test(NAME cli_help COMMAND change-cpp --help)
  set_tests_properties(cli_help PROPERTIES
    PASS_REGULAR_EXPRESSION "Usage: .*--help")

  add_test(NAME cli_unknown_argument COMMAND change-cpp --no-such-flag)
  set_tests_properties(cli_unknown_argument PROPERTIES WILL_FAIL TRUE)

  add_test(NAME cli_default_output COMMAND change-cpp)
  set_tests_properties(cli_default_output PROPERTIES
    PASS_REGULAR_EXPRESSION "There are 292 ways to make change for a buck")
endif()

# --- Tooling ----------------------------------------------------------------

set(FORMAT_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/count_change.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/src/count_change.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_count_change.cpp)

find_program(CLANG_FORMAT_EXE NAMES clang-format
  HINTS /opt/homebrew/opt/llvm/bin)
if(CLANG_FORMAT_EXE)
  add_custom_target(format
    COMMAND ${CLANG_FORMAT_EXE} -i ${FORMAT_SOURCES}
    COMMENT "Formatting C++ sources")
  add_custom_target(format-check
    COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${FORMAT_SOURCES}
    COMMENT "Checking C++ formatting")
endif()

find_program(CLANG_TIDY_EXE NAMES clang-tidy
  HINTS /opt/homebrew/opt/llvm/bin)
if(CLANG_TIDY_EXE)
  add_custom_target(tidy
    COMMAND ${CLANG_TIDY_EXE} -p ${CMAKE_BINARY_DIR} --quiet
      ${CMAKE_CURRENT_SOURCE_DIR}/src/count_change.cpp
      ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Running clang-tidy"
    USES_TERMINAL)
endif()
