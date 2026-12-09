#pragma once

#include <cstdint>
#include <span>
#include <string_view>
#include <gmpxx.h>

namespace constants {
using algorithm = mpz_class (*)(int64_t);
using verifier = bool (*)(const mpz_class&, int64_t);

struct method {
  std::string_view constant;
  std::string_view name;
  algorithm compute;
  verifier verify;
};

std::span<const method> methods();
}
