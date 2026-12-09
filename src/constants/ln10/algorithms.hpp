#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::ln10 {
mpz_class atanh_series(int64_t digits);
mpz_class machin_like(int64_t digits);
}
