# Runtime integration

Single foreground execution context, bounded CAN (8 frames) and UART (32 bytes each direction) work per step. Exact DLC cache gates decoding. Periodic expiry and session-gated raw telemetry. TX queue enlarged to 512 bytes to accommodate full protocol frames. No CAN transmission, no hardware startup or IRQ integration. Budgets are provisional, not measured real-time guarantees. Runtime must be zero-initialized before use.
