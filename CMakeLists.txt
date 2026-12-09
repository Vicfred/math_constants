cmake_minimum_required(VERSION 3.20)
project(mathematical_constants LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_path(GMP_INCLUDE_DIR NAMES gmpxx.h REQUIRED)
find_library(GMP_LIBRARY NAMES gmp REQUIRED)
find_library(GMPXX_LIBRARY NAMES gmpxx REQUIRED)

add_library(constants_core
  src/common.cpp
  src/registry.cpp
  src/constants/sqrt2/verify.cpp
  src/constants/sqrt2/gmp_reference.cpp
  src/constants/sqrt2/bisection.cpp
  src/constants/sqrt2/newton.cpp
  src/constants/sqrt2/digit_by_digit.cpp
  src/constants/sqrt2/integer_newton.cpp
  src/constants/sqrt2/precision_doubling.cpp
  src/constants/golden_ratio/algebraic_formula.cpp
  src/constants/golden_ratio/fibonacci_ratios.cpp
  src/constants/golden_ratio/continued_fraction.cpp
  src/constants/cbrt2/bisection.cpp
  src/constants/cbrt2/newton.cpp
  src/constants/cbrt2/integer_newton.cpp
  src/constants/e/factorial_series.cpp
  src/constants/e/binary_splitting.cpp
  src/constants/ln2/alternating_series.cpp
  src/constants/ln2/atanh_series.cpp
  src/constants/ln2/binary_splitting.cpp
  src/constants/ln10/atanh_series.cpp
  src/constants/ln10/machin_like.cpp
  src/constants/pi/archimedes.cpp
  src/constants/pi/viete.cpp
  src/constants/pi/wallis.cpp
  src/constants/pi/leibniz.cpp
  src/constants/pi/machin.cpp
  src/constants/pi/ramanujan.cpp
  src/constants/pi/gauss_legendre.cpp
  src/constants/pi/chudnovsky.cpp
  src/constants/zeta3/direct_series.cpp
  src/constants/zeta3/apery_series.cpp
  src/constants/catalan/alternating_series.cpp
  src/constants/catalan/hypergeometric_series.cpp
  src/constants/lemniscate/agm.cpp
  src/constants/reciprocal_fibonacci/direct_series.cpp
  src/constants/reciprocal_fibonacci/accelerated_series.cpp
  src/constants/zeta5/direct_series.cpp
  src/constants/zeta5/hypergeometric_series.cpp
  src/constants/gamma_quarter/agm.cpp
  src/constants/euler_gamma/harmonic_limit.cpp
  src/constants/euler_gamma/euler_maclaurin.cpp
  src/constants/euler_gamma/brent_mcmillan.cpp
  src/constants/gamma_third/hypergeometric_series.cpp
  src/constants/glaisher/zeta_derivative.cpp
  src/constants/khinchin/infinite_product.cpp
  src/constants/khinchin/zeta_expansion.cpp
)
target_include_directories(constants_core PUBLIC include ${GMP_INCLUDE_DIR})
target_link_libraries(constants_core PUBLIC ${GMPXX_LIBRARY} ${GMP_LIBRARY})
target_compile_options(constants_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(constants src/main.cpp)
target_link_libraries(constants PRIVATE constants_core)
target_compile_options(constants PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
  add_executable(constants_tests tests/test_common.cpp)
  target_include_directories(constants_tests PRIVATE src)
  target_link_libraries(constants_tests PRIVATE constants_core)
  target_compile_options(constants_tests PRIVATE -Wall -Wextra -Wpedantic)
  add_test(NAME infrastructure COMMAND constants_tests)
  add_test(NAME sqrt2_reference COMMAND constants sqrt2 gmp_reference 30)
  set_tests_properties(sqrt2_reference PROPERTIES
    PASS_REGULAR_EXPRESSION "1[.]414213562373095048801688724209")
  add_test(NAME cli_list COMMAND constants --list pi)
  set_tests_properties(cli_list PROPERTIES PASS_REGULAR_EXPRESSION "pi.*chudnovsky")
  add_test(NAME cli_invalid_digits COMMAND constants sqrt2 bisection -1)
  set_tests_properties(cli_invalid_digits PROPERTIES WILL_FAIL TRUE)
  add_test(NAME cli_unknown_method COMMAND constants pi missing 10)
  set_tests_properties(cli_unknown_method PROPERTIES WILL_FAIL TRUE)
endif()
