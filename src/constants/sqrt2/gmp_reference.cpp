#include "algorithms.hpp"
#include "constants/common.hpp"

namespace constants::sqrt2 {
mpz_class gmp_reference(int64_t digits) {
  check_digits(digits);
  mpz_class radicand;
  mpz_ui_pow_ui(radicand.get_mpz_t(), 10, static_cast<unsigned long>(2 * digits));
  radicand *= 2;
  mpz_class result;
  mpz_sqrt(result.get_mpz_t(), radicand.get_mpz_t());
  return result;
}
}
