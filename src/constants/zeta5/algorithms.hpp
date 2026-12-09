#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::zeta5 {
mpz_class direct_series(int64_t digits);
mpz_class hypergeometric_series(int64_t digits);
}
