# Low-level qualification batch

Candidate hardware filters use five 32-bit list banks for ten currently known telemetry IDs. Not enabled: other vehicle IDs and monitor mode must be included before deployment. Accept-all remains the bring-up default. Idle policy proposes five seconds of inactivity only with explicit ignition-off, no link and no pending work. No deep sleep or watchdog register writes. Exact SRAM size and bootloader reservations require further evidence; stock SP alone cannot establish capacity. UART critical-section integration remains outstanding.
