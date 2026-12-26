#include "count_change.hpp"

#include <cstddef>

long long countChange(int amount, const std::vector<int>& coins) {
  if (amount < 0) {
    return 0;
  }

  std::vector<long long> ways(static_cast<std::size_t>(amount) + 1, 0);
  ways[0] = 1;

  for (const int coin : coins) {
    if (coin <= 0) {
      continue;
    }
    for (int total = coin; total <= amount; ++total) {
      ways[static_cast<std::size_t>(total)] +=
          ways[static_cast<std::size_t>(total - coin)];
    }
  }

  return ways[static_cast<std::size_t>(amount)];
}
