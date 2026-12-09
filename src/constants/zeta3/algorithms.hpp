#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::zeta3 {
mpz_class direct_series(int64_t digits);
mpz_class apery_series(int64_t digits);
}
