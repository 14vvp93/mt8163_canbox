# Memory qualification boundary

Run 51611319403 passed. The apparent SRAM word at flash offset 0x493c overlaps decoded instructions (ldr and movs); it is not evidence of SRAM capacity. The linear disassembly reference scan is not sufficient to identify the part or watchdog. Keep the 8 KiB link-only budget until independent device identification or qualified bench evidence. Do not repeat broad literal scans. Continue portable application development while hardware qualification remains open.
