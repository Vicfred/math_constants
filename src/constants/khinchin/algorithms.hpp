#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::khinchin {
mpz_class infinite_product(int64_t digits);
mpz_class zeta_expansion(int64_t digits);
}
