# Clock qualification and watchdog policy

Read-only comparison with observed stock RCC configuration; this is not an HSE/PLL startup sequence or frequency measurement. Watchdog policy permits feeding only after all four foreground health checkpoints have progressed, with a provisional 50–250 ms software window and latched failure. CAN/UART checkpoints mean service execution, not traffic presence. Initialize last from the current tick. No hardware watchdog writes or runtime integration yet. Hardware timeout and reset behavior require qualification.

Volume keys: firmware reports press/release and periodic authoritative held state; Android owns repeat timing (initial 350 ms, then 100 ms, provisional). Cancel repeats on stale held state, session loss or release. No key decoding implemented here.
