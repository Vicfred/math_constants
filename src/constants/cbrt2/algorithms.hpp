#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::cbrt2 {
mpz_class bisection(int64_t digits);
mpz_class newton(int64_t digits);
mpz_class integer_newton(int64_t digits);
}
