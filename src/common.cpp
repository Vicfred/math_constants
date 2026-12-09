#include "constants/common.hpp"
#include <charconv>
#include <limits>
#include <stdexcept>

using namespace std;

namespace constants {
void check_digits(int64_t digits) {
  if (digits < 0 || digits > numeric_limits<int64_t>::max() / 2 ||
      static_cast<uint64_t>(digits) > numeric_limits<unsigned long>::max() / 2) {
    throw invalid_argument("invalid number of decimal places");
  }
}

int64_t parse_digits(string_view text) {
  if (text.empty()) {
    throw invalid_argument("expected non-negative decimal places");
  }
  int64_t digits = 0;
  auto [end, error] = from_chars(text.data(), text.data() + text.size(), digits);
  if (error != errc{} || end != text.data() + text.size()) {
    throw invalid_argument("expected non-negative decimal places");
  }
  check_digits(digits);
  return digits;
}

string format_decimal(const mpz_class& result, int64_t digits) {
  check_digits(digits);
  if (result < 0) {
    throw invalid_argument("expected a non-negative scaled integer");
  }
  string text = result.get_str();
  size_t places = static_cast<size_t>(digits);
  if (text.size() <= places) {
    text.insert(0, places - text.size() + 1, '0');
  }
  if (places != 0) {
    text.insert(text.size() - places, 1, '.');
  }
  return text;
}
}
