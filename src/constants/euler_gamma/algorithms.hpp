#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::euler_gamma {
mpz_class harmonic_limit(int64_t digits);
mpz_class euler_maclaurin(int64_t digits);
mpz_class brent_mcmillan(int64_t digits);
}
