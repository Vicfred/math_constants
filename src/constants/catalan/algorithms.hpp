#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::catalan {
mpz_class alternating_series(int64_t digits);
mpz_class hypergeometric_series(int64_t digits);
}
