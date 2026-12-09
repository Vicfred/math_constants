#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::gamma_quarter {
mpz_class agm(int64_t digits);
}
