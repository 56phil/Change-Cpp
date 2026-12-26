#ifndef CHANGE_CPP_COUNT_CHANGE_HPP
#define CHANGE_CPP_COUNT_CHANGE_HPP

#include <vector>

// Counts the distinct ways to make `amount` from unlimited `coins`.
// Returns 0 for a negative amount or a non-positive total target.
long long countChange(int amount, const std::vector<int>& coins);

#endif // CHANGE_CPP_COUNT_CHANGE_HPP
