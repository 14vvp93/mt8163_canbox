# Fuel accounting

Candidate source: standard data frame 0x420 DLC8 byte 2. Prior captures show modulo-256 counter continuity, not calibrated fuel volume. CANbox tracks unsigned cumulative steps, observation timestamp and discontinuities. First sample establishes baseline; gaps, implausible jumps and known RX loss break continuity. Maximum gap and increment require capture qualification; zero limits disable accumulation. Multiple wraps or resets that resemble small increments cannot be detected from this byte alone. No runtime integration or physical units yet.

Android will compute L/h = delta_steps * liters_per_step * 3600 / elapsed_seconds; L/100km = liters * 100 / distance_km for nonzero distance. Idle fuel, trip totals and engine hours belong in Android. Never bridge boot/session resets or discontinuities as measured fuel. Calibrate against independent fuel-rate or volume reference; do not assume the counter is fuel until verified.
