#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::sqrt2 {
bool verify(const mpz_class& result, int64_t digits);
}
