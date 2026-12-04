
#include "collatz-calculator.h"


// Brent's cycle-detection algorithm for c specific starting integer n0

Collatz_Calculator::Analysis_Result Collatz_Calculator::analyze(u16 n0, n8 max_steps) const
{
 if (n0 == 1) {
  return {Behavior::Converges, 0, 1};
 }

 u16 tortoise = n0;
 auto hare_opt = step(n0);
 if (!hare_opt) {
  return {Behavior::Likely_Diverges, 0, std::nullopt};
 }
 u16 hare = *hare_opt;

 n8 power = 1;
 n8 lam = 1;
 n8 total_steps = 1;

 while (tortoise != hare) {
  if (total_steps >= max_steps) {
   Behavior fallback = (expected_growth_factor() > 1.0)
     ? Behavior::Likely_Diverges
     : Behavior::Indeterminate;
   return {fallback, total_steps, std::nullopt};
  }

  if (power == lam) {
   tortoise = hare;
   power *= 2;
   lam = 0;
  }

  hare_opt = step(hare);
  if (!hare_opt) {
   // Overflowed u16 (~1.7e38)
   return {Behavior::Likely_Diverges, total_steps, std::nullopt};
  }

  hare = *hare_opt;
  ++lam;
  ++total_steps;
 }

 // Find the exact first repeating element (mu)
 tortoise = n0;
 hare = n0;
 for (n8 i = 0; i < lam; ++i) {
  hare = *step(hare);
 }

 n8 steps_to_cycle = 0;
 while (tortoise != hare) {
  tortoise = *step(tortoise);
  hare = *step(hare);
  ++steps_to_cycle;
 }

 if (tortoise == 1) {
  return {Behavior::Converges, steps_to_cycle, 1};
 }
 return {Behavior::Cycles, steps_to_cycle, tortoise};
}
