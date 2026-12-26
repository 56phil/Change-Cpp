#include "count_change.hpp"

#include <catch2/catch_test_macros.hpp>
#include <vector>

TEST_CASE("A dollar equals 292 ways", "[count_change]") {
  const std::vector<int> coins{50, 25, 10, 5, 1};
  REQUIRE(countChange(100, coins) == 292);
}

TEST_CASE("Single coin denomination", "[count_change]") {
  REQUIRE(countChange(0, {1}) == 1);
  REQUIRE(countChange(5, {1}) == 1);
  REQUIRE(countChange(3, {2}) == 0);
  REQUIRE(countChange(4, {2}) == 1);
}

TEST_CASE("Two denominations", "[count_change]") {
  // 4 = 2+2, 2+1+1, 1+1+1+1
  REQUIRE(countChange(4, {1, 2}) == 3);
}

TEST_CASE("Classic coin sets", "[count_change]") {
  // US coins for 25 cents: 13 combinations.
  REQUIRE(countChange(25, {25, 10, 5, 1}) == 13);
  // Only nickel and penny for 10 cents: 10 + 5 + 5, 5+five pennies,
  // ten pennies -> 3.
  REQUIRE(countChange(10, {5, 1}) == 3);
}

TEST_CASE("Edge cases", "[count_change]") {
  const std::vector<int> coins{50, 25, 10, 5, 1};
  REQUIRE(countChange(0, coins) == 1);
  REQUIRE(countChange(-5, coins) == 0);
  REQUIRE(countChange(1, {5, 10}) == 0);
  REQUIRE(countChange(7, std::vector<int>{}) == 0);
}
