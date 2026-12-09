#include "constants/registry.hpp"
#include "constants/sqrt2/algorithms.hpp"
#include "constants/golden_ratio/algorithms.hpp"
#include "constants/cbrt2/algorithms.hpp"
#include "constants/e/algorithms.hpp"
#include "constants/ln2/algorithms.hpp"
#include "constants/ln10/algorithms.hpp"
#include "constants/pi/algorithms.hpp"
#include "constants/zeta3/algorithms.hpp"
#include "constants/catalan/algorithms.hpp"
#include "constants/lemniscate/algorithms.hpp"
#include "constants/reciprocal_fibonacci/algorithms.hpp"
#include "constants/zeta5/algorithms.hpp"
#include "constants/gamma_quarter/algorithms.hpp"
#include "constants/euler_gamma/algorithms.hpp"
#include "constants/gamma_third/algorithms.hpp"
#include "constants/glaisher/algorithms.hpp"
#include "constants/khinchin/algorithms.hpp"
#include "constants/sqrt2/verify.hpp"

namespace constants {
std::span<const method> methods() {
  static const method entries[] = {
    {"sqrt2", "gmp_reference", sqrt2::gmp_reference, sqrt2::verify},
    {"sqrt2", "bisection", sqrt2::bisection, sqrt2::verify},
    {"sqrt2", "newton", sqrt2::newton, sqrt2::verify},
    {"sqrt2", "digit_by_digit", sqrt2::digit_by_digit, sqrt2::verify},
    {"sqrt2", "integer_newton", sqrt2::integer_newton, sqrt2::verify},
    {"sqrt2", "precision_doubling", sqrt2::precision_doubling, sqrt2::verify},
    {"golden_ratio", "algebraic_formula", golden_ratio::algebraic_formula, nullptr},
    {"golden_ratio", "fibonacci_ratios", golden_ratio::fibonacci_ratios, nullptr},
    {"golden_ratio", "continued_fraction", golden_ratio::continued_fraction, nullptr},
    {"cbrt2", "bisection", cbrt2::bisection, nullptr},
    {"cbrt2", "newton", cbrt2::newton, nullptr},
    {"cbrt2", "integer_newton", cbrt2::integer_newton, nullptr},
    {"e", "factorial_series", e::factorial_series, nullptr},
    {"e", "binary_splitting", e::binary_splitting, nullptr},
    {"ln2", "alternating_series", ln2::alternating_series, nullptr},
    {"ln2", "atanh_series", ln2::atanh_series, nullptr},
    {"ln2", "binary_splitting", ln2::binary_splitting, nullptr},
    {"ln10", "atanh_series", ln10::atanh_series, nullptr},
    {"ln10", "machin_like", ln10::machin_like, nullptr},
    {"pi", "archimedes", pi::archimedes, nullptr},
    {"pi", "viete", pi::viete, nullptr},
    {"pi", "wallis", pi::wallis, nullptr},
    {"pi", "leibniz", pi::leibniz, nullptr},
    {"pi", "machin", pi::machin, nullptr},
    {"pi", "ramanujan", pi::ramanujan, nullptr},
    {"pi", "gauss_legendre", pi::gauss_legendre, nullptr},
    {"pi", "chudnovsky", pi::chudnovsky, nullptr},
    {"zeta3", "direct_series", zeta3::direct_series, nullptr},
    {"zeta3", "apery_series", zeta3::apery_series, nullptr},
    {"catalan", "alternating_series", catalan::alternating_series, nullptr},
    {"catalan", "hypergeometric_series", catalan::hypergeometric_series, nullptr},
    {"lemniscate", "agm", lemniscate::agm, nullptr},
    {"reciprocal_fibonacci", "direct_series", reciprocal_fibonacci::direct_series, nullptr},
    {"reciprocal_fibonacci", "accelerated_series", reciprocal_fibonacci::accelerated_series, nullptr},
    {"zeta5", "direct_series", zeta5::direct_series, nullptr},
    {"zeta5", "hypergeometric_series", zeta5::hypergeometric_series, nullptr},
    {"gamma_quarter", "agm", gamma_quarter::agm, nullptr},
    {"euler_gamma", "harmonic_limit", euler_gamma::harmonic_limit, nullptr},
    {"euler_gamma", "euler_maclaurin", euler_gamma::euler_maclaurin, nullptr},
    {"euler_gamma", "brent_mcmillan", euler_gamma::brent_mcmillan, nullptr},
    {"gamma_third", "hypergeometric_series", gamma_third::hypergeometric_series, nullptr},
    {"glaisher", "zeta_derivative", glaisher::zeta_derivative, nullptr},
    {"khinchin", "infinite_product", khinchin::infinite_product, nullptr},
    {"khinchin", "zeta_expansion", khinchin::zeta_expansion, nullptr},
  };
  return entries;
}
}
