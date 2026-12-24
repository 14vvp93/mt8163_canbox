# Full audit — verified transitions

Source: mazda_full_log.csv, host UTC relative to first frame. No event labels. Physical names inferred from operator sequence. Raw capture inspected directly.

| ID | Byte | Mask | Rising/falling seconds | Interpretation |
|---|---|---|---|---|
|433|0|80|19.43/27.03|front left|
|433|0|40|34.14/37.96|front right|
|433|0|20|43.62/46.69|rear left|
|433|0|10|51.52/54.21|rear right|
|433|0|08|57.32/61.32|hatch|
|433|3|01|202.05/206.74|parking brake candidate|
|433|3|02|211.92/214.82|reverse candidate|
|433|3|40|119.35/121.22;123.36/125.29|high beam|
|295|0|80|318.65/319.00;323.20/323.55|rear defrost request candidate|
|433|1|80|318.84/323.32|rear defrost status candidate|
|460|1|20|fall 218.85, rise 221.63|driver belt active low|
|460|1|40|fall 224.84, rise 229.05|passenger belt active low|

295 B0.5 and 433 B3.3 each have 12 transitions, paired within approximately 0.13 s. A/C correlation, not proof of compressor engagement. 2A0 B0.2 clears at 755.45 whereas both other signals clear around 738.5.

Airflow code ((B2 & 5)<<4)|((B3>>4)&8): observed 10 at 330.587, 18 at 338.302, 08 at 343.477, 48 at 357.533, 40 at 361.739; physical labels inferred only. At 325.449 AMB selected, cleared 328.678. B3.2 pulses accompany setting changes.

501 B1.5 rises 768.932 (113200) and falls 774.974 (010100), also flashes before ignition on. Candidate lock-related or network state; do not decode as lock status. 501 and 511 multiplex several payloads, avoid treating all byte transitions as one signal. No distinct ILL transition established. 433 B6 changes FE to FD at 92.019; ambient candidate, not lighting evidence.

No firmware changes. No physical front defrost switch in target. 
