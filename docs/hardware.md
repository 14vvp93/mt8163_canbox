# Hardware baseline

The project development target is N32G432CB (ARM Cortex-M4), as used by the previous vehicle-tested minimal firmware. This is the selected compatibility baseline, not a new claim of physical die identification.

| Parameter | Baseline |
|---|---|
| MCU target | N32G432CB |
| Flash backup size | 128 KiB |
| Application base | 0x08002800 |
| CPUID observed | 0x410FC241 |
| SYSCLK | 36 MHz |
| CAN bitrate | 125 kbit/s |

Prior working firmware: https://github.com/14vvp93/mt8163_canbus/blob/main/firmware/minimal_trip/README.md
Recovery backup: https://github.com/14vvp93/public_worker/blob/main/canbox/full-flash-128k.bin

Do not reopen MCU selection without new contradictory evidence. Use the selected target's peripheral definitions and prior working implementation as references. Remaining qualification concerns the new firmware: actual usable SRAM and bootloader reservations, flash/update boundaries, peripheral initialization, output pin assignment and polarity, power/sleep behavior and recovery. No flashable release until these safety gates pass.
