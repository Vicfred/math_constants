#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::reciprocal_fibonacci {
mpz_class direct_series(int64_t digits);
mpz_class accelerated_series(int64_t digits);
}
