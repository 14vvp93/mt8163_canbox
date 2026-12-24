# Passive CAN controller candidate

Bounded initialization handshake, silent mode readback, bank 0 accept-all mask into FIFO0, interrupts disabled. Poll service has a caller-supplied frame budget, counts FIFO overrun and invalid DLC, latches bus-off and inhibits TX. No automatic recovery or TX implementation. Filter and status register semantics require bench qualification with transceiver isolated; no hardware deployment. Polling selected initially to avoid unverified interrupt mapping.
