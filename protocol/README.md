# UART protocol draft

Full duplex 8N1; start at 19200 baud, qualify faster rates separately. COBS framing with zero delimiter; decoded header: version, type, sequence, payload length (one byte each), payload, CRC16 (little endian). Proposed CRC-16/CCITT-FALSE (poly 0x1021, init 0xffff, no reflection, xorout 0). CRC covers header and payload. Reject malformed lengths, unsupported versions and CRC failures. HELLO negotiates capabilities; heartbeat and fresh snapshots recover state after reconnect. Commands are typed, bounded and acknowledged; no raw CAN TX. Detailed payload schemas pending. Proposed IDs: HELLO 01, HEARTBEAT 02, VEHICLE 10, BODY 11, CLIMATE 12, TRIP 13, KEY 14, LCD 20, TRIP_COMMAND 21, CLOCK 22, CONFIG 30, CAN_MONITOR 40, DIAGNOSTICS 41, UPDATE 50, ACK 7E, ERROR 7F (hex).

## Raw sample packet 0x15
Payload: CAN ID u16 LE, valid u8 (0/1), DLC u8, sample tick u32 LE, DLC data bytes. Invalid samples have DLC zero. This is a distinct raw sample message, not decoded vehicle state. At most one offer per 20 ms, refresh after 500 ms, expire at 2000 ms. Round robin, retry on backpressure without consuming sequence. Resync marks all ten slots dirty. Timing defaults are provisional. Actual UART transport and session negotiation remain pending.

## Initial link session
Host HELLO 0x01 empty payload; device HELLO response echoes sequence and carries one byte protocol version. Host HEARTBEAT 0x02 empty payload refreshes session; timeout 3000 ms. No command execution yet. HELLO acknowledgement triggers sample resync. Queue capacity 512 bytes; full 255-byte payload supported, enqueue rejected atomically if insufficient free space. Polling transport is for bring-up only; single execution context. Pending bytes may drain after timeout.

## Experimental fuel counter 0x16
13 bytes: continuity flag u8 (baseline present, not proof of calibrated fuel), cumulative raw steps u32 LE, discontinuity count u32 LE, last sample tick u32 LE. All counters volatile since boot, modulo 2^32. Snapshot every 500 ms while linked, immediate eligibility after HELLO; sequence advances only on enqueue success. Host must rebaseline on reconnect, reset or gap change; no rate across discontinuity. Calibration belongs to Android (experimental 0.222 ml/step). No physical output or CAN TX.
