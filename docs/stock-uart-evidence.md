# Stock UART and software serial evidence

Audit run: https://github.com/14vvp93/mt8163_canbox/actions/runs/51817486787

Application 08003852 compares two bytes at 200003EA and 200003EC, then calls 0800357C with type 29h and length two on change. The producer is unresolved.

Bootloader 08000490 uses 200003EC for checksum and 200003ED for receive count. These are separate SRAM lifetimes, not application payload producers.

Application 08003A28 checks a byte flag at base+1, sets it to one and sends base+19 through 080038A8 if the flag was not one. It then sets PC13. The serial transfer uses PB15 data, PA8 clock and PB14 strobe. Peripheral identity and physical output mapping remain unqualified.
