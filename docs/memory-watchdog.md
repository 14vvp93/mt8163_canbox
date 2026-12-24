# SRAM and watchdog evidence

Prior device-pack audit lists 128 KiB flash candidates with 16, 24 or 32 KiB SRAM. Exact part is unresolved. Stock initial SP 0x200026a8 is not a capacity register. Keep the 8 KiB link-only budget. The new pinned-image audit inventories aligned SRAM-like words and candidate watchdog peripheral/key literals separately in boot and application regions. These are hypotheses, not proof of executed accesses; absence of literals is not proof of absence. No watchdog writes or RAM probing on live hardware.
