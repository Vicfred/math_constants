#include "verify.hpp"
#include <limits>
#include <stdexcept>

namespace constants::sqrt2 {
bool verify(const mpz_class& result, int64_t digits) {
  if (digits < 0 || digits > std::numeric_limits<int64_t>::max() / 2 ||
      static_cast<uint64_t>(digits) > std::numeric_limits<unsigned long>::max() / 2) {
    throw std::invalid_argument("invalid number of decimal places");
  }
  if (result < 0) {
    return false;
  }
  mpz_class radicand;
  mpz_ui_pow_ui(radicand.get_mpz_t(), 10, static_cast<unsigned long>(2 * digits));
  radicand *= 2;
  mpz_class square = result * result;
  return square <= radicand && radicand < square + 2 * result + 1;
}
}
