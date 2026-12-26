#include "count_change.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

void printUsage(const char* program) {
  std::cout << "Usage: " << program << " [--help]\n\n"
            << "Counts the ways to make change for a dollar using\n"
            << "half-dollars, quarters, dimes, nickels and pennies.\n";
}

} // namespace

int main(int argc, char* argv[]) {
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--help" || arg == "-h") {
      printUsage(argv[0]);
      return EXIT_SUCCESS;
    }
    std::cerr << "error: unknown argument '" << arg << "'\n";
    printUsage(argv[0]);
    return EXIT_FAILURE;
  }

  const std::vector<int> coins{50, 25, 10, 5, 1};
  const long long ways = countChange(100, coins);
  std::cout << "There are " << ways << " ways to make change for a buck.\n";
  return EXIT_SUCCESS;
}
