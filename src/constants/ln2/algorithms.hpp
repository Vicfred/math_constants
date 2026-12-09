#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::ln2 {
mpz_class alternating_series(int64_t digits);
mpz_class atanh_series(int64_t digits);
mpz_class binary_splitting(int64_t digits);
}
