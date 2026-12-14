#!/usr/bin/env bash
set -eu

if [[ $# -lt 3 ]]; then
  echo "Usage: $0 HAL_DIR DEVICE_DIR CORE_INCLUDE [ocref|irq|deadtime|spi|pll ...]" >&2
  exit 2
fi
tests=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
flags=(-std=c11 "${OPT:--O0}" "-D${DEVICE:-STM32H745xx}" "-DCORE_${CORE:-CM7}"
       -I"$tmp" -I"$1/Inc" -I"$1/Src" -I"$2/Include" -I"$3"
       -Wno-pointer-to-int-cast -Wno-int-to-pointer-cast -Wno-overflow
       -ffunction-sections -fdata-sections -Wl,--gc-sections)
echo '#include "stm32h7xx_hal_conf_template.h"' > "$tmp/stm32h7xx_hal_conf.h"
shift 3
if [[ $# -eq 0 ]]; then
  set -- ocref irq deadtime spi pll
fi
for name in "$@"; do
  case "$name" in
    ocref|irq|deadtime|spi|pll) ;;
    *) echo "Unknown test: $name" >&2; exit 2 ;;
  esac
  "${CC:-gcc}" "${flags[@]}" "$tests/$name.c" -o "$tmp/check"
  "$tmp/check"
  echo "PASS $name"
done
