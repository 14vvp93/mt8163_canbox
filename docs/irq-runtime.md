# IRQ runtime candidate

Alternative foreground path consumes ISR rings and stages UART TX for a TXE handler. Loss invalidates CAN cache or UART session and discards queued RX. Existing polling path remains separate. No hardware IRQ activation: TXE enable/disable handshake, ISR timestamps, concurrent loss race qualification, hardware overrun ownership, and stale TX session flushing remain pending. Do not use for physical deployment. ARM object size reports static runtime storage; stack and total RAM not yet measured.
