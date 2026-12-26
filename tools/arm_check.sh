#!/usr/bin/env bash
set -euo pipefail
arm-none-eabi-gcc -std=c11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -Wall -Wextra -Werror -Os -Ifirmware/board -Ifirmware/drivers -c firmware/board/compile_probe.c -o /tmp/board.o
arm-none-eabi-gcc -std=c11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -Wall -Wextra -Werror -Os -Iprotocol -c protocol/codec.c -o /tmp/codec.o
arm-none-eabi-gcc -std=c11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -Wall -Wextra -Werror -Os -Ifirmware/drivers -Ifirmware/core -c firmware/board/irq_probe.c -o /tmp/irq.o
arm-none-eabi-gcc -std=c11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -Wall -Wextra -Werror -Os -Iprotocol -Ifirmware/drivers -Ifirmware/core -Ifirmware/vehicle -Ifirmware/safety -c firmware/board/irq_runtime_probe.c -o /tmp/irq_runtime.o
arm-none-eabi-size /tmp/irq_runtime.o
arm-none-eabi-gcc -std=c11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -Wall -Wextra -Werror -Os -Iprotocol -Ifirmware/board -Ifirmware/drivers -Ifirmware/core -Ifirmware/vehicle -Ifirmware/display -Ifirmware/safety -c firmware/board/app_runtime_probe.c -o /tmp/app_runtime.o
arm-none-eabi-size /tmp/app_runtime.o
python3 tools/check_memory.py /tmp/app_runtime.o
arm-none-eabi-gcc -std=c11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -Wall -Wextra -Werror -Os -Iprotocol -Ifirmware/drivers -Ifirmware/core -Ifirmware/vehicle -Ifirmware/safety -c firmware/board/irq_control_probe.c -o /tmp/irq_control.o
arm-none-eabi-gcc -std=gnu11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -fno-builtin -Wall -Wextra -Werror -Os -nostdlib -Wl,--build-id=none -T firmware/board/probe.ld firmware/board/startup.c firmware/board/startup_probe.c -o /tmp/startup.elf
arm-none-eabi-size /tmp/startup.elf
python3 tools/check_memory.py /tmp/startup.elf
find /tmp -maxdepth 1 -name '*.su' -print -exec cat {} +
arm-none-eabi-objdump -h /tmp/startup.elf

arm-none-eabi-gcc -std=gnu11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -Wall -Wextra -Werror -Os -ffunction-sections -fdata-sections -Iprotocol -Ifirmware/board -Ifirmware/drivers -Ifirmware/core -Ifirmware/vehicle -Ifirmware/display -Ifirmware/safety -nostartfiles -Wl,--gc-sections,--build-id=none -T firmware/board/probe.ld firmware/board/startup.c firmware/board/app_link_probe.c protocol/codec.c -o /tmp/app-link-probe.elf
python3 tools/check_memory.py /tmp/app-link-probe.elf
arm-none-eabi-objdump -h /tmp/app-link-probe.elf

# Compile the complete enabled configuration without publishing a flashable image.
arm-none-eabi-gcc -DCB_BOARD_QUALIFIED=1 -DCB_IAP_QUALIFIED=1 -DCB_IAP_GEOMETRY_QUALIFIED=1 -DCB_CAN_TX_QUALIFIED=1 -DCB_REVERSE_QUALIFIED=1 -std=gnu11 -mcpu=cortex-m4 -mthumb -ffreestanding -fstack-usage -Wall -Wextra -Werror -Os -ffunction-sections -fdata-sections -Iprotocol -Ifirmware/board -Ifirmware/drivers -Ifirmware/core -Ifirmware/vehicle -Ifirmware/display -Ifirmware/safety -nostartfiles -Wl,--gc-sections,--build-id=none -T firmware/board/probe.ld firmware/board/startup.c firmware/board/app_link_probe.c protocol/codec.c -o /tmp/full-config-check.elf
python3 tools/check_memory.py /tmp/full-config-check.elf
arm-none-eabi-size /tmp/full-config-check.elf
rm /tmp/full-config-check.elf
