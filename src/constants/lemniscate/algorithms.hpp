#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::lemniscate {
mpz_class agm(int64_t digits);
}
