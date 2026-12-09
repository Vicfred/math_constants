# Mathematical constants

A C++23 learning project: implement multiple algorithms for each mathematical
constant, working towards one million decimal places. Only the GMP reference
for square root of 2 is implemented, as a baseline for testing and benchmarking.
All 43 learning algorithms are intentionally left as empty exercises.

## Build (Gentoo)

Install the dependencies:

```sh
emerge --ask dev-libs/gmp dev-build/cmake sys-process/time
```

GMP is currently the only arithmetic dependency. Add MPFR and FLINT when
needed, rather than designing a generic arithmetic wrapper up front.

The project uses two CMake presets, defined in `CMakePresets.json` (CMake
3.21 or newer). Each preset overrides the inherited `CXXFLAGS` and generates
its own `compile_commands.json`.

### Debug

Use the debug build for development, testing and investigating errors.
AddressSanitizer and UndefinedBehaviorSanitizer are enabled.

```sh
cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
```

The executable is `build/debug/constants`.

### Release

Use the optimised release build for high-precision computations and
benchmarking. Sanitiser instrumentation is disabled.

```sh
cmake --preset release
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
```

The executable is `build/release/constants`.

Both builds coexist without affecting the global Gentoo compiler flags.

## CLI

```sh
./build/release/constants --list
./build/release/constants --list sqrt2
./build/release/constants sqrt2 gmp_reference 30
./build/release/constants sqrt2 gmp_reference 1000000 results/sqrt2.txt
./build/debug/constants sqrt2 bisection 100
./build/release/constants pi chudnovsky 1000000 results/pi.txt
```

The GMP reference commands work immediately. Commands for other methods
deliberately fail until you implement them. Diagnostics go to stderr, digits
to stdout or the requested file.

## Benchmarking

Always use the release build when measuring performance. The benchmark script
accepts the executable path through the `CONSTANTS_BINARY` environment variable.

```sh
CONSTANTS_BINARY=./build/release/constants ./scripts/benchmark.sh sqrt2 gmp_reference
CONSTANTS_BINARY=./build/release/constants ./scripts/benchmark.sh sqrt2 bisection 10 100 1000
```

Run these commands from the repository root. The default precision progression
is 100, 1,000, 10,000, 100,000 and 1,000,000 decimal places.

The benchmark reports computation, verification, decimal conversion, output,
elapsed time and peak RSS. The last two come from GNU time.

## Common contract

Each algorithm accepts the number D of decimal places and returns an `mpz_class`
representing the truncated, scaled value floor(C * 10^D), for a positive
constant C. Intermediate representations are entirely up to the implementation.
The formatter also supports values below one, e.g. 69 at two places is 0.69.

Verification is separate from computation. The existing exact sqrt2 verifier
is retained; all other constants have no verifier yet. A result with no
verifier is explicitly labelled unverified. A failed verifier prevents output.
A matching prefix or extra working digits alone do not constitute certification.

## Roadmap

1. [Square root of 2](src/constants/sqrt2/README.md)
2. [Golden ratio](src/constants/golden_ratio/README.md)
3. [Cube root of 2](src/constants/cbrt2/README.md)
4. [Euler’s number](src/constants/e/README.md)
5. [Natural logarithm of 2](src/constants/ln2/README.md)
6. [Natural logarithm of 10](src/constants/ln10/README.md)
7. [Pi](src/constants/pi/README.md)
8. [Apéry’s constant](src/constants/zeta3/README.md)
9. [Catalan’s constant](src/constants/catalan/README.md)
10. [Lemniscate constant](src/constants/lemniscate/README.md)
11. [Reciprocal Fibonacci constant](src/constants/reciprocal_fibonacci/README.md)
12. [Zeta of 5](src/constants/zeta5/README.md)
13. [Gamma of 1/4](src/constants/gamma_quarter/README.md)
14. [Euler–Mascheroni constant](src/constants/euler_gamma/README.md)
15. [Gamma of 1/3](src/constants/gamma_third/README.md)
16. [Glaisher–Kinkelin constant](src/constants/glaisher/README.md)
17. [Khinchin’s constant](src/constants/khinchin/README.md)

## Adding a constant or method

1. Create a directory under `src/constants/` and an `algorithms.hpp` declaration.
2. Add one `.cpp` per algorithm and list it in `CMakeLists.txt`.
3. Register its name and function in `src/registry.cpp` (use `nullptr` for an
   unavailable verifier).
4. Add your mathematical notes, tests and an independent verifier when ready.

The per-constant README files are mathematical notebooks, intentionally blank
apart from method names and prompts. The tests cover the shared infrastructure
and the GMP reference for square root of 2. Add numerical correctness tests
as you implement algorithms.

## Learning workflow

Understand the definition, devise a plan, implement it yourself, establish
correctness, and benchmark it. Try the elementary algorithm before optimising.
Start at modest precision; some methods will not scale to one million places.

## GMP reference benchmark

Hardware:
- AMD Ryzen 9 7950X
- 128 GiB RAM
- Gentoo Linux
- C++23, Release build

Date: 2026-12-08

All results passed exact integer verification.
Timings are in seconds.

| Decimal places | Computation | Verification | Conversion | Total | Peak RSS |
|---:|---:|---:|---:|---:|---:|
| 1000000 | 0.025302 | 0.0126117 | 0.0467047 | 0.08 | 7956 KiB |
| 10000000 | 0.356524 | 0.171397 | 0.72112 | 1.25 | 44748 KiB |
| 100000000 | 4.50034 | 2.22692 | 11.8277 | 18.56 | 379528 KiB |
| 1000000000 | 61.3765 | 29.9547 | 183.651 | 275.06 | 3498624 KiB |

### Reproduce

```sh
./scripts/benchmark.sh sqrt2 gmp_reference \
  1000000 \
  10000000 \
  100000000 \
  1000000000
```

### Observations

- One million decimal places computed in 25 ms.
- One billion decimal places computed in 61 seconds.
- Decimal conversion dominates the total execution time.
- Verification is substantially cheaper than computation.
- Peak memory consumption remains modest even at one
  billion decimal places.
