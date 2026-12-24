# UART session reset integration

Foreground marks a reset pending on UART RX loss or heartbeat expiry. Pending reset suppresses telemetry and TX staging. Board step clears queued TX and inserts a delimiter with interrupts masked, then kicks TXE. Already in-flight bytes cannot be recalled. Concurrent RX loss during a foreground parse and TX ISR activity before reset remain qualification concerns; no command execution or hardware IRQ activation is enabled. New HELLO while already connected is not yet a full session replacement.
