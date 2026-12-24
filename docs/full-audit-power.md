# Full audit — power and multiplexed messages

Source: original mazda_full_log.csv, parsed frame records, host UTC relative to first frame. Phase boundaries from 285: 15.705 and 761.382 seconds. Initial and final phases show ACC, not verified key-off.

| ID | Payload | Initial ACC | IGN | Final ACC |
|---|---|---:|---:|---:|
|501|010100|26|1201|13|
|501|111200|26|1|11|
|501|113200|8|0|1|
|501|110200|0|1205|24|
|501|0C0200|0|1201|2|
|501|0C1200|0|0|10|
|511|110100|26|1201|13|
|511|011200|25|0|35|
|511|013200|17|0|0|
|511|110200|1|41|1|
|511|010200|0|1302|1|

501 113200 occurs repeatedly before IGN, so final occurrence alone does not establish lock status. 501/511 alternate payload families at roughly 0.6 s cycles; do not decode individual bit transitions as persistent states. 4F0 changes from zeros to 0D2412FFFF70 at 15.787 and returns to zeros at 761.435. 433 B5 changes 04 to 00 at 15.799 and returns after IGN. 023 first appears at 15.751, payload 40 throughout (3737 frames, 7 after IGN boundary). No verified key-off or network sleep in 285. Door intervals show 433 B0 transitions and independent rapid B2 FC/FE variation; no distinct courtesy lamp status established. No firmware changes.
