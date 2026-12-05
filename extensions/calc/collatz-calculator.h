
#ifndef COLLATZ_CALCULATOR__H
#define COLLATZ_CALCULATOR__H

#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>

#include "wide-integer.h"

#include "global-types.h"

class Collatz_Calculator
{
 using u16 = ::math::wide_integer::uintwide_t<128U, std::uint32_t>;

public:

 enum class Behavior {
  Default_231 = 0,
  Converges = 1,
  Cycles = 2,
  Likely_Diverges = 3,
  Indeterminate = 4, // Hit step limit or integer overflow before resolving
 };

 struct Analysis_Result {
  Behavior behavior;
  n8 steps;
  std::optional<u16> cycle_entry; // First repeated value if c cycle is found
 };

private:

 u16 d_;
 u16 c_;
 u16 s_;

 // Safe single-step transition returning std::nullopt on overflow or invalid divisor
 [[nodiscard]] std::optional<u16> step(u16 n) const {
  if (d_ <= 1) return std::nullopt;

  if (n % d_ == 0) {
   return n / d_;
  }

  // Check overflow for c_ * n + s_
  constexpr u16 max_val = std::numeric_limits<u16>::max();
  if (c_ > 0 && n > (max_val - s_) / c_) {
   return std::nullopt;
  }
  return c_ * n + s_;
 }

public:

 Collatz_Calculator(u16 d, u16 c, u16 s)
  : d_(d), c_(c), s_(s) {}

 // Heuristic asymptotic drift: mu = (1/d)^(1/d) * c^((d-1)/d)
 [[nodiscard]] double expected_growth_factor() const {
  double dc = static_cast<double>(c_);
  double dd = static_cast<double>(d_);
  return std::pow(1.0 / dd, 1.0 / dd) * std::pow(dc, (dd - 1.0) / dd);
 }

 [[nodiscard]] Analysis_Result analyze(u16 n0, n8 max_steps = 1'000'000) const;


};


#endif // COLLATZ_CALCULATOR__H

