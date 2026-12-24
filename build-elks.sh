#!/bin/sh
# Build the alternate wide-backed interpreter as an ordinary ELKS program.
set -eu
if [ "$#" -lt 2 ] || [ "$#" -gt 3 ]; then
    echo "usage: $0 ELKS_BUILD_ROOT NANOX_BUILD [OUTPUT]" >&2
    exit 2
fi
elks=$(cd "$1" && pwd)
nx=$(cd "$2" && pwd)
out=${3:-w32elks}
cc=${IA16_CC:-ia16-elf-gcc}
test -d "$elks/cross/ia16-elf/lib"
test -f "$nx/libnano-X-medium.a"
test -f "$nx/src/include/nano-X.h"
"$cc" -B"$elks/cross/ia16-elf/lib/" \
    -mcmodel=medium -mregparmcall -melks-libc -march=i8086 -mtune=i8086 \
    -Wall -Wextra -Werror -Os -DW32_ELKS_WIDE -DW32_NANOX -DELKS=1 \
    -Wl,--gc-sections \
    -DMWCONFIG_FILE='"mwconfig.elks"' \
    -I"$elks/include" -I"$elks/libc/include" -I"$elks/elks/include" -I"$nx/src/include" \
    -o "$out" w32.c message-nx.c window-nx.c file-io.c file-check.c icon-io.c text-api.c font-io.c resource-loader.c native-dialog.c wide-edit.c find-io.c owned-state.c tab-draw.c filepick-io.c shell-about-io.c mono-bitmap.c gdi-map.c legacy-format.c bell-io.c drop-io.c drop-query.c icon-paint.c print-io.c ps-page.c tab-layout.c ps-tabs.c "$nx/libnano-X-medium.a"
