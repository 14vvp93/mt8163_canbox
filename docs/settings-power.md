# Settings and power state

Settings record v1: CB magic, version 1, reserved zero, reverse delay LE16,
CRC16 CCITT-FALSE LE16 over the first six bytes. Invalid records leave the
existing configuration unchanged. This is serialization only, not a flash
writer. Flash allocation, erase geometry, atomic recovery and wear handling
must be qualified before enabling persistence.

Power observation distinguishes OFF, ACC, IGN and UNKNOWN. Missing or stale
CAN data is UNKNOWN, never evidence of OFF. No GPIO or sleep mode is changed.
