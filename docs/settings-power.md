# Settings and power state

Settings record v1: CB magic, version 1, reserved zero, reverse delay LE16,
CRC16 CCITT-FALSE LE16 over the first six bytes. Invalid records leave the
existing configuration unchanged. This is serialization only, not a flash
writer. Flash allocation, erase geometry, atomic recovery and wear handling
must be qualified before enabling persistence.

Power observation distinguishes OFF, ACC, IGN and UNKNOWN. Missing or stale
CAN data is UNKNOWN, never evidence of OFF. No GPIO or sleep mode is changed.

## Stock flash evidence

Ghidra output audit run 51824165962: literal 08005f30 = 0801f000.
Function 08005f34 erases in 0x800-byte increments, and 08005fe6 programs
32-bit words. Function 08005f6c scans 64 records at 64-byte spacing from
0801ffc0 down to 0801f000. Literals 08003714 and 080064f0 also reference
0801f800; their semantics and bootloader update behavior remain unresolved.
Candidate storage region [0801f000,08020000), two 2 KiB pages. Do not enable
writes until IAP and stock data preservation are qualified. ADC channel 10
(PB1) is reported by diagnostic UART 0x9a in 080066d0; this does not prove ACC.
