# Capture timestamps and critical sections

CAN queue entries carry the tick supplied by the ISR caller. Foreground decoding uses capture time, not drain time. The caller must supply a monotonic millisecond tick. PRIMASK save/restore primitives preserve nesting and are compile-checked on Cortex-M4. TX kick is demonstrated under exclusion; full session reset integration and concurrent loss handling remain pending. No hardware activation. CAN ring adds 128 bytes to static storage.
