# Stock GPIO evidence

Source: pinned full flash SHA256 e04e37d908134553b905fc105344be117a23f454343e9d4c8a9415711b9bd9c0.
Audit: https://github.com/14vvp93/mt8163_canbox/actions/runs/51816110688

| Address | Observed operation |
|---|---|
| 080064A6 | STR r1,[r0,#0x28], clear |
| 080064AA | STR r1,[r0,#0x18], set |
| 0800306C / 08003088 / 080030A0 | PB0 / PB13 / PC13 output initialization |
| 080030EE | PB12 clear |
| 08004FC0–08004FD4 | input byte 3 bit 1 copied to SRAM 200000EB bit 2 |
| 08005424 / 08005430 | PC13 set/clear from input byte 0 bit 2 |
| 08007744–08007768 | PB0 follows SRAM 200000EB bit 2 after 40 counter increments; clear immediately |
| 0800785A / 08007864 / 08007870 | PB0 clear / PC13 clear / PB13 set |
| 080038A8–0800391C | PB15 data, PA8 clock, PB14 strobe |
| 08006850–08006A32 | PA2/4/6 control, PA5/7 alternate function |

PB0 is a strong reverse candidate, not a verified connector assignment.
PC13 also gets set after the software serial transfer at 08003A46.
No independent ILL or ACC physical mapping established. Literal-reference
audit is not exhaustive for computed addresses or indirect accesses.
Do not enable physical outputs based on this evidence alone.
