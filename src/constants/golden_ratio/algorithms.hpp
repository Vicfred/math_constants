#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::golden_ratio {
mpz_class algebraic_formula(int64_t digits);
mpz_class fibonacci_ratios(int64_t digits);
mpz_class continued_fraction(int64_t digits);
}
