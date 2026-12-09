#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::e {
mpz_class factorial_series(int64_t digits);
mpz_class binary_splitting(int64_t digits);
}
