# Full audit — engine and temperature fields

Source: mazda_full_log.csv, 7649 frames each for 201 and 420, 7652 for 433. Direct CSV inspection. Byte indexes zero-based.

201 B2:B3 big endian: RPM zero 16384; RPM 1–500 19784–21684; 501–1100 15944–17904; 1101–1600 15524–17384; 1601–2500 15304–16624. Exclude RPM sentinel 8000 from operating ranges. Offset 4000 hex is a candidate, not a calibrated torque or load formula. B6 has 33 distinct values, maximum 195; B7 constant zero. Speed word zero 7459 times and 8000 hex 190 times. RPM sentinel 187 times.

420 B0 71–92 (31–52 C with minus 40), FF 187 times. B1 zero 7646 times, FF three times. B2 modulo differences: zero 7358, one 288, two 1, 222 once. Exclude discontinuity from fuel accumulation; no volume calibration. B3/B5/B6 constant zero; B4 0/64/66; B7 0/255.

433 B2 FC/FE (1012/6640), rapid changes even subsecond, no independent cabin temperature mapping established. B5 04 before ignition and after 761.442 s, otherwise zero after 15.799 s. B6 FA initially, FE at 15.799 s, FD at 92.019 s, FC at 295.469 s. Existing ambient formula yields 2 C for FA and 3 C for FC/FD/FE, independent of B5 bit 2. This is a plausible ambient candidate but not independently compared with display. No new ILL mapping. No firmware changes.
