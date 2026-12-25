# Stock startup register evidence

Hardware audit run 51798623770: success. Full image disassembly confirms ADC CFG2 helpers at 0x08006b38 (mask 0x3f000), 0x08006b4c (mask 0xf), 0x08006b60 (mask 0x1f0). Caller arguments still needed.

Normal clock path 0x08006dee..0x08006dfe clears FLASH base register bits 0..1 then sets bit 0: latency field = 1. Verify SDK semantics before activation.

WWDG startup 0x0800372e..0x08003754 calls prescaler helper with 0x180, window helper with 126, enable helper with 126, then clears status. Helpers at 0x080075d4, 0x080075e8, 0x0800759c and 0x08007578 respectively confirm writes. At APB1 18 MHz, conventional WWDG divider 4096*8 gives 1.8204 ms per count and nominal reset after 63 decrements (114.688 ms). Exact device timing and refresh scheduling require qualification. Existing generic 250 ms health timeout is not a valid WWDG refresh deadline.

No hardware activation. Direct call-site extraction added to establish ADC arguments and refresh path.
