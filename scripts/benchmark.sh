#!/usr/bin/env bash
set -euo pipefail
if (( $# < 2 )); then
  echo "Usage: $0 CONSTANT METHOD [DIGITS ...]" >&2
  exit 1
fi
constant=$1
method=$2
shift 2
if (( $# == 0 )); then
  set -- 100 1000 10000 100000 1000000
fi
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
binary=${CONSTANTS_BINARY:-$root/build/release/constants}
for digits in "$@"; do
  printf '\n=== %s/%s: %s decimal places ===\n' "$constant" "$method" "$digits" >&2
  /usr/bin/time -f 'Elapsed: %e s\nPeak RSS: %M KiB' "$binary" "$constant" "$method" "$digits" /dev/null
done
