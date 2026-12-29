#!/bin/sh
# Pass the Pebble SDK basalt/include directory as the first argument.
set -eu
cd "$(dirname "$0")"
headers=${1:?Pass the SDK basalt/include directory}
work=$(mktemp -d "${TMPDIR:-/tmp}/breakout.XXXXXXXX")
trap 'rm -f "$work/check" "$work/time.h" "$work/message_keys.auto.h" "$work/src/resource_ids.auto.h"; rmdir "$work/src" "$work"' EXIT
mkdir "$work/src"
touch "$work/message_keys.auto.h" "$work/src/resource_ids.auto.h"
# The SDK declares its own struct tm. Only the host time_t is needed.
echo '#include <sys/types.h>' > "$work/time.h"
case $(uname -s) in
  Darwin) strip=-Wl,-dead_strip ;;
  *) strip=-Wl,--gc-sections ;;
esac
for game in breakout pong; do
  "${CC:-cc}" -std=c11 -O2 -ffunction-sections -DPBL_PLATFORM_BASALT -DPBL_COLOR -DPBL_RECT \
    -I"$work" -isystem "$headers" "$strip" "check_$game.c" -o "$work/check"
  "$work/check"
done

# Invaders shares the paddle games' court transform. Check the actual
# drawing calls on both shapes, using the SDK installed alongside basalt.
for shape in BASALT:RECT CHALK:ROUND; do
  include="$headers"
  if [ "$shape" = CHALK:ROUND ]; then include="$headers/../../chalk/include"; fi
  "${CC:-cc}" -std=c11 -O2 -ffunction-sections "-DPBL_PLATFORM_${shape%:*}" -DPBL_COLOR "-DPBL_${shape#*:}" \
    -I"$work" -isystem "$include" "$strip" check_invaders_layout.c -o "$work/check"
  "$work/check"
done
