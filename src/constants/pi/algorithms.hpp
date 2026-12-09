#pragma once

#include <cstdint>
#include <gmpxx.h>

namespace constants::pi {
mpz_class archimedes(int64_t digits);
mpz_class viete(int64_t digits);
mpz_class wallis(int64_t digits);
mpz_class leibniz(int64_t digits);
mpz_class machin(int64_t digits);
mpz_class ramanujan(int64_t digits);
mpz_class gauss_legendre(int64_t digits);
mpz_class chudnovsky(int64_t digits);
}
