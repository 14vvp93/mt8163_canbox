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

## Stock low-power audit

Hardware audit [#28](https://github.com/14vvp93/mt8163_canbox/actions/runs/51853833026) and firmware CI #190 passed. Linear Thumb disassembly of the pinned full flash produced no WFI/WFE/SEV candidates and no direct SCR literal references. The sole PWR literal reference is in bootloader code at 0x080010ae, with bits 9..10 inspected/modified; this is not evidence of application sleep. RCC/CAN references exist. Linear disassembly and literal matching do not exclude computed addresses, sleep-on-exit or missed instruction boundaries. Physical supply topology remains unknown. Do not implement speculative deep sleep or activate the existing sleep policy until stock adapter input voltage and current are measured with ACC on/off and after vehicle bus inactivity. If power is physically removed, no dedicated deep-sleep state is required; otherwise qualify idle current and wake behavior. No hardware acceptance claimed.

## IAP metadata erase evidence

Hardware audit [#29](https://github.com/14vvp93/mt8163_canbox/actions/runs/51867402340) and firmware CI #210 passed. Stock loader call at 0x08001808 enters erase helper 0x08000a0c. Instructions at 0x08000a10 clear status mask 0x7c; 0x08000a24..0x08000a36 set FLASH CTRL (0x40022010) bit 1, write address to 0x40022014, and set CTRL bit 6. The wait helper is called before and after erase. This matches the candidate driver's register sequence. The stock helper clears erase mode at 0x08000a40..46. Physical erase geometry is not established by these instructions; keep the independent geometry gate closed until verified on the bench. No hardware write or deployment performed.
