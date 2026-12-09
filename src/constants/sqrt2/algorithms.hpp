#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::sqrt2 {
mpz_class gmp_reference(int64_t digits);
mpz_class bisection(int64_t digits);
mpz_class newton(int64_t digits);
mpz_class digit_by_digit(int64_t digits);
mpz_class integer_newton(int64_t digits);
mpz_class precision_doubling(int64_t digits);
}
