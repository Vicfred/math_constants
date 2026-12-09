#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::glaisher {
mpz_class zeta_derivative(int64_t digits);
}
