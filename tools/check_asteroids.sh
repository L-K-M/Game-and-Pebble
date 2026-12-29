#!/bin/sh
# Pass the Pebble SDK basalt/include directory as the first argument.
set -eu
cd "$(dirname "$0")"
headers=${1:?Pass the SDK basalt/include directory}
work=$(mktemp -d "${TMPDIR:-/tmp}/asteroids.XXXXXXXX")
trap 'rm -f "$work/check" "$work/time.h" "$work/message_keys.auto.h" "$work/src/resource_ids.auto.h"; rmdir "$work/src" "$work"' EXIT
mkdir "$work/src"
touch "$work/message_keys.auto.h" "$work/src/resource_ids.auto.h"
# The SDK declares its own struct tm. Only the host time_t is needed.
echo '#include <sys/types.h>' > "$work/time.h"
case $(uname -s) in
  Darwin) strip=-Wl,-dead_strip ;;
  *) strip=-Wl,--gc-sections ;;
esac
result=0
for platform in basalt chalk; do
  case "$platform" in
    basalt) set -- -DPBL_PLATFORM_BASALT -DPBL_RECT ;;
    chalk)  set -- -DPBL_PLATFORM_CHALK -DPBL_ROUND ;;
  esac
  "${CC:-cc}" -std=c11 -O2 -ffunction-sections -DPBL_COLOR "$@" \
    -I"$work" -isystem "$headers/../../$platform/include" "$strip" check_asteroids.c -lm -o "$work/check"
  "$work/check" || result=1
done
exit "$result"
