#include "constants/common.hpp"
#include "constants/registry.hpp"
#include "constants/sqrt2/verify.hpp"
#include "constants/sqrt2/algorithms.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>

using namespace std;

void require(bool condition, string_view message) {
  if (!condition) {
    throw runtime_error(string(message));
  }
}

int main() {
  try {
    require(constants::parse_digits("0") == 0, "zero precision");
    require(constants::parse_digits("1000000") == 1000000, "million precision");
    for (string_view input : {"", "-1", "1.5", "10x", "9223372036854775807"}) {
      bool rejected = false;
      try {
        constants::parse_digits(input);
      } catch (const invalid_argument&) {
        rejected = true;
      }
      require(rejected, "invalid digits accepted");
    }
    require(constants::format_decimal(1, 0) == "1", "zero-place formatting");
    require(constants::format_decimal(141, 2) == "1.41", "decimal formatting");
    require(constants::format_decimal(69, 2) == "0.69", "fractional formatting");
    require(constants::format_decimal(1, 3) == "0.001", "leading zeros");
    require(constants::format_decimal(0, 3) == "0.000", "zero formatting");
    require(constants::sqrt2::verify(141, 2), "correct result rejected");
    require(!constants::sqrt2::verify(140, 2), "lower neighbour accepted");
    require(!constants::sqrt2::verify(142, 2), "upper neighbour accepted");
    require(!constants::sqrt2::verify(-141, 2), "negative accepted");
    for (int64_t digits : {0, 1, 2, 10, 100, 1000}) {
      mpz_class reference = constants::sqrt2::gmp_reference(digits);
      require(constants::sqrt2::verify(reference, digits), "incorrect GMP reference");
    }
    require(constants::sqrt2::gmp_reference(0) == 1, "zero-place reference");
    require(constants::sqrt2::gmp_reference(5) == 141421, "five-place reference");
    set<pair<string_view, string_view>> keys;
    for (const auto& entry : constants::methods()) {
      require(entry.compute != nullptr, "missing algorithm function");
      require(keys.emplace(entry.constant, entry.name).second, "duplicate method");
    }
    cout << "Infrastructure tests passed" << endl;
  } catch (const exception& error) {
    cerr << error.what() << endl;
    return 1;
  }
}
