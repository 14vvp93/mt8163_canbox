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
