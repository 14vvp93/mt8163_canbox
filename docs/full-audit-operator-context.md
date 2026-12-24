# Full vehicle audit — operator context

Source: mazda_full_log.csv, operator's sequential stationary audit without manual event markers. Sequence approximately 95% followed; repeated/intermediate actions possible. Treat temporal correlations as candidates until checked against raw capture.

## Operator clarifications
- No separate front defroster function; windshield airflow remains in scope.
- Automatic lighting with ignition: parking lamps and dipped beam on. Selecting parking-only turns dipped beam off; selecting headlamps restores it. Parking lamps remain on throughout these ignition-on tests. Dipped beam during high beam not established.
- Therefore search dipped-beam transitions ON/OFF/ON; do not infer ILL from ignition or lack of variation.
- Central locking tested with ignition off, from inside.
- Wiper selector passes intermediate positions; climate automatic modes may change multiple signals; doors may reopen.

## Prior reported findings requiring raw-data recheck
- 295 B0 mask 80 pulse and 433 B1 mask 80 sustained state: rear defrost candidates.
- 433 B7 mask 80: wiper activity candidate, not speed.
- 460 B1 masks 20/40: belt candidates, active-low fastening.
- 265 B0 masks 20/40: turn lamp phase candidates.
- 2A0 fan, BCD setpoint and airflow: compare against existing decoder.
- 420 B1/B2 distance/fuel counters: calibration unresolved.

No raw capture attached to this repository by this commit. No new numerical results asserted. No firmware or CAN TX changes. Keep operator observations separate from measured transitions and independently verified mappings.

## Interior courtesy lighting
Operator confirms cabin lamp selector was in automatic door mode during door tests. Opening a door turns on cabin lighting; closing it starts delayed extinction. Search for common transitions across door events and delayed falling edges after all doors close. Check 433, 501, 511 and other observed IDs; distinguish multiplexed messages, network wake/sleep and exterior ILL. No interior lamp CAN mapping established by this observation.
