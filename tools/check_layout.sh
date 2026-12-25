#!/bin/sh
# Exercise the same geometry helpers the watch uses, without installing the SDK.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d "${TMPDIR:-/tmp}/pebble-layout.XXXXXXXX")
trap 'rm -f "$work/check" && rmdir "$work"' EXIT
for shape in PBL_RECT PBL_ROUND; do
  "${CC:-cc}" -std=c11 -Wall -Wextra -Werror "-D$shape" check_layout.c -lm -o "$work/check"
  "$work/check"
done
