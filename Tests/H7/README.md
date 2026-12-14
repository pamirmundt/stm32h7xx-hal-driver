# STM32H7 host regression checks

Run a single check against the corresponding fix branch. The first two paths
point to the HAL and CMSIS device checkouts. The last path contains the
CMSIS-Core headers bundled with STM32CubeH7.

```bash
bash Tests/H7/check.sh ../stm32h7xx-hal-driver ../cmsis-device-h7 ../STM32CubeH7/Drivers/CMSIS/Include pll
```

| Check | Branch | Repository |
| --- | --- | --- |
| ocref | fix-tim-ocref-clear-instances | cmsis-device-h7 |
| irq | fix-tim1-update-handler-alias | cmsis-device-h7 |
| deadtime | fix-ll-tim-deadtime-overflow | stm32h7xx-hal-driver |
| spi | fix-spi-modf-flag-macro | stm32h7xx-hal-driver |
| pll | fix-rcc-pll-fractional-readback | stm32h7xx-hal-driver |

Omit the check name to run all five against checkouts containing all fixes.
This branch contains only the tests. Each check should fail against the
corresponding unpatched source.

Tested with Bash and GCC on Linux. Defaults are `DEVICE=STM32H745xx`,
`CORE=CM7`, and `OPT=-O0`. Set these variables to select another configuration.
The runner suppresses host pointer-width and conversion warnings in the
embedded headers. It uses local register objects and requires no board.
