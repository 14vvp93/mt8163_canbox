# UART protocol draft

Full duplex 8N1; start at 19200 baud, qualify faster rates separately. COBS framing with zero delimiter; decoded header: version, type, sequence, payload length (one byte each), payload, CRC16 (little endian). Proposed CRC-16/CCITT-FALSE (poly 0x1021, init 0xffff, no reflection, xorout 0). CRC covers header and payload. Reject malformed lengths, unsupported versions and CRC failures. HELLO negotiates capabilities; heartbeat and fresh snapshots recover state after reconnect. Commands are typed, bounded and acknowledged; no raw CAN TX. Detailed payload schemas pending. Proposed IDs: HELLO 01, HEARTBEAT 02, VEHICLE 10, BODY 11, CLIMATE 12, TRIP 13, KEY 14, LCD 20, TRIP_COMMAND 21, CLOCK 22, CONFIG 30, CAN_MONITOR 40, DIAGNOSTICS 41, UPDATE 50, ACK 7E, ERROR 7F (hex).

## Raw sample packet 0x15
Payload: CAN ID u16 LE, valid u8 (0/1), DLC u8, sample tick u32 LE, DLC data bytes. Invalid samples have DLC zero. This is a distinct raw sample message, not decoded vehicle state. At most one offer per 50 ms, refresh after 500 ms, expire at 2000 ms. Round robin; rejected offers rotate the cursor, retain dirty state and do not consume sequence. Resync marks all ten slots dirty. Timing defaults are provisional. IRQ-driven UART transport is integrated in the non-deployable ARM link probe; physical qualification remains pending.

## Initial link session
Host HELLO 0x01 empty payload; device HELLO response echoes sequence and carries one byte protocol version. Host HEARTBEAT 0x02 empty payload refreshes session; timeout 3000 ms. CONFIG 0x30 accepts a three-byte payload: selector 1 and reverse delay u16 LE. The delay must be within the firmware limits and aligned to the configured step. ACK 0x7E or ERROR 0x7F echoes the sequence with payload [0x30, status] (0 success, 1 invalid). Configuration is volatile; no physical output is enabled. HELLO acknowledgement triggers telemetry resync. Queue capacity 512 bytes; full 255-byte payload supported, enqueue rejected atomically if insufficient free space. Polling transport is for bring-up only; single execution context. In the IRQ runtime, heartbeat expiry or RX loss triggers atomic software RX/TX queue reset and insertion of a zero delimiter. Bytes already in flight cannot be recalled. The host should send a delimiter before retrying HELLO.

## Experimental fuel counter 0x16
13 bytes: continuity flag u8 (baseline present, not proof of calibrated fuel), cumulative raw steps u32 LE, discontinuity count u32 LE, last sample tick u32 LE. All counters volatile since boot, modulo 2^32. Snapshot every 500 ms while linked, immediate eligibility after HELLO; sequence advances only on enqueue success. Host must rebaseline on reconnect, reset or gap change; no rate across discontinuity. Calibration belongs to Android (experimental 0.222 ml/step). No physical output or CAN TX.

## Domain snapshots
All multi-byte fields LE. Invalid fields zero; candidate semantics remain experimental. 17 (6 bytes): validity bits RPM/speed/pedal, RPM u16, speed centi u16, pedal raw u8. 11 (6): validity bits body/belts, door mask, raw 433 B3, ambient i16, raw belt bits. 12 (6): validity bits frame/setpoint/airflow, raw flags, fan, half-degree candidate, airflow code, ambient-selected flag. 13 (9): validity bits instant/average/range/frame, instant u16, average u16, range u16, average speed raw, units raw. Shared round robin sequence, at most one domain offer per 50 ms, refresh 500 ms, resync on HELLO. 14 is the steering key packet described below. No physical outputs. Bandwidth not yet measured; raw samples remain enabled during development.

## Steering keys 0x14
4 bytes: held key, released key, pressed key, flags (bit0 input initialized, bit1 event continuity lost). Key codes 0 none, 1 volume up, 2 volume down, 3 next, 4 previous, 5 mode, 6 mute. Release precedes press. Immediate change offer, snapshot every 100 ms, sequence increments only on success. If pending events collide or session resets, discard edges and mark loss; host cancels repeats and waits for a fresh press. Held snapshot is authoritative for cancellation, not a synthetic press. ADC service is integrated in the ARM link probe but hardware activation is not qualified. Host timeout and gesture routing remain pending.

### Firmware identity (03)

Empty GET_VERSION request, accepted before or after HELLO without changing session state. Response type 03 echoes sequence; 13 bytes: firmware major/minor/patch u8, protocol version u8, firmware kind u8 (1 = custom), eight ASCII model bytes RZ-MZD05. Invalid length ignored. VERSION and fw_version.h must agree in CI. This is running application identity, not stock IAP loader identity or cryptographic attestation.

### Clock synchronization (22)

Active session required. Payload: hour u8 (0–23), minute u8 (0–59), local 24-hour time. In 0.0.1 the command returns ERROR [0x22,2] (unsupported) for valid requests or ERROR [0x22,1] for invalid requests, echoing sequence. No CAN transmission or clock change. Future support requires verified CAN clock-setting semantics.
