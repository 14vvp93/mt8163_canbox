# Memory qualification boundary

The selected development target is N32G432CB; see hardware.md. MCU selection is not an open research task.

Run 51611319403 passed. The apparent SRAM word at flash offset 0x493c overlaps decoded instructions and is not evidence of SRAM capacity. Keep the 8 KiB link-only budget until usable SRAM and bootloader reservations are qualified. This is a conservative build budget, not a claim of total physical SRAM. Do not repeat broad literal scans or reopen MCU selection without new contradictory evidence. Watchdog initialization and new firmware hardware behavior still require qualification.
