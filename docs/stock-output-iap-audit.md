# Stock output and IAP audit

Evidence: Ghidra output audit run 51828329149 and firmware CI 51828329006, both successful, commit 9fb6dd58668ac70e62d2c1d1f622abd21a987064. Static analysis is not electrical qualification.

## Output paths

- CAN 0x285 handler 0x08004ca0 sets/clears RAM 0x200000ed bit 7 according to B0 high nibble >= 4. No resolved GPIO consumer of that bit was found. ACC connector direction, polarity and electrical path remain unknown.
- CAN 0x2a0 handler 0x08004ccc writes climate structure 0x200003fc..ff. 0x08003b0c consumes fan and indicator fields for display rendering.
- 0x08003770 compares four bytes at 0x200003fc and 0x20000400, copies the current word at 0x080045a0, maps bits from 0x200003fd into 0x200003c7 at 0x080045c0/0x080045d8. Source bits 0,2,6,5 map to destination bits 7,4,3,6; source bit 7 selects destination bit 2 versus bit 5.
- 0x200003c7 starts at zero; 0x08003a28 reads it at 0x08003a3a and sends it through the one-time software serial path, then drives PC13 high. This does not establish a direct ACC path.
- PB0 follows reverse candidate status EB bit 2 with nominal 400–410 ms activation delay and immediate deactivation. PC13 also follows CAN 0x79d B0 bit 2 outside service mode. PB12 startup low, PB13 startup/reset high. Physical connector mapping and polarity remain unqualified.
- ADC channels 4 and 10 are processed by the key handler. No evidence establishes either as ACC input.
- The address resolver is intraprocedural, resolves flash literals and selected constant expressions, and does not prove absence of indirect accesses or external hardware logic. GPIO helper arguments require caller context.

Stop repeated static ACC searches unless new evidence appears. Qualify connector paths by unpowered continuity and high-impedance voltage measurement on stock hardware before enabling any physical outputs.

## Bootloader and flash

- 0x0800171c rejects lengths not divisible by four, programs each little-endian word through 0x08000a9c and verifies readback through 0x08000f94. No independent address bound is visible in this routine.
- 0x08001ba8 state 5 invokes erase helper 0x08000a0c while cursor < 0x0801f800 and increments cursor by 0x400. This is the bootloader cursor stride, not proof of physical erase geometry.
- Application storage routines previously showed 0x800 page stride and last 4 KiB storage usage. The difference in erase stride needs qualification.
- 0x08001e78 state 10/event 10 programs zero at 0x0801f800 before jumping to 0x08002800. Last flash page must remain reserved for bootloader metadata.
- IAP data handler checks cumulative size after programming; do not treat this as a pre-write bound.
- Do not enable persistent settings writes or release an IAP image until erase geometry, protected range and update behavior are verified. Existing linker probe is not a deployable image.
