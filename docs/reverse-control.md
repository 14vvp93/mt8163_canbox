# Reverse output policy

The nonblocking policy in firmware/power/reverse.h defaults to 400 ms.
Accepted delay values are 0 through 2000 ms in 10 ms increments.
Invalid values leave the previous setting unchanged. Changing the delay
during a pending activation uses the original engagement timestamp.
An already active output stays active until disengagement or invalid input.
Disengagement, stale input or CAN loss must immediately clear the request.
A fresh engagement after invalidation starts a new delay.

The caller must supply qualified, fresh input and call the policy regularly.
This module returns a logical request only; it does not write GPIO.
Physical pin and polarity, runtime integration, UART configuration and
persistent flash storage remain pending. No flash writes are introduced.

## Interrupt runtime and configuration

The IRQ foreground loop updates the logical request from the fresh body domain
(0x433 B3 bit 1 candidate), clears it on CAN loss or bus-off, and clears it on
application fault. No GPIO is driven. The existing body freshness TTL applies.
CONFIG (0x30), payload [1, delay_lo, delay_hi], requires a ready UART session.
ACK (0x7e) or ERROR (0x7f) echoes sequence, payload [0x30, status], status 0 or 1.
The setting changes only when the ACK can be queued. It survives link reset
only if the link object is retained; persistence across MCU reset is not implemented.
