#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <gmpxx.h>

namespace constants {
void check_digits(int64_t digits);
int64_t parse_digits(std::string_view text);
std::string format_decimal(const mpz_class& result, int64_t digits);
}
