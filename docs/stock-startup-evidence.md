# Stock startup register evidence

Hardware audit run 51798623770: success. Full image disassembly confirms ADC CFG2 helpers at 0x08006b38 (mask 0x3f000), 0x08006b4c (mask 0xf), 0x08006b60 (mask 0x1f0). Caller arguments still needed.

Normal clock path 0x08006dee..0x08006dfe clears FLASH base register bits 0..1 then sets bit 0: latency field = 1. Verify SDK semantics before activation.

WWDG startup 0x0800372e..0x08003754 calls prescaler helper with 0x180, window helper with 126, enable helper with 126, then clears status. Helpers at 0x080075d4, 0x080075e8, 0x0800759c and 0x08007578 respectively confirm writes. At APB1 18 MHz, conventional WWDG divider 4096*8 gives 1.8204 ms per count and nominal reset after 63 decrements (114.688 ms). Exact device timing and refresh scheduling require qualification. Existing generic 250 ms health timeout is not a valid WWDG refresh deadline.

No hardware activation. Direct call-site extraction added to establish ADC arguments and refresh path.

Audit run 51798908884 confirms startup at 0x08002c52..0x08002c6a: enable ADC AHB gate 0x1000, call 0x08002a68 with (0,7), then 0x08006b38 with (0x20000,0x7000). The zero branch disables ADC PLL clock (clears CFG2 mask 0x1f0), selects HCLK divider code 7, clears ADC CTRL3 bit 4. Combined CFG2 masked value 0x27007 (mask 0x3f1ff). Replace provisional 0x37122. Physical frequency interpretation remains subject to SDK verification. Stock refresh sites 0x08005faa and 0x080076b6 check counter <127 then reload 126; latter follows with delay argument 10. Our implementation must also enforce lower safe counter bound and health checks.

Clock startup now sets and verifies FLASH ACR latency field 1 after switching to HSI and before enabling PLL. Already-running stock clock is accepted only if latency reads 1; no live latency change on that path. Mock tests cover rejected write and preservation of unrelated bits. Hardware activation remains gated.

WWDG driver added, not activated by runtime. APB1 gate bit 11, config 0x1fe (divider 8, window 126), reload 126. Early warning interrupt disabled by design; runtime must supply health and single-owner refresh. Conservative feed window 65..125, excluding boundary values; actual timing and inherited watchdog handling require bench qualification. No reset of running watchdog.

Health refresh policy changed from 50..250 ms to 50..90 ms (engineering margin, not measured). A rejected hardware feed does not consume health evidence or advance the last-feed timestamp. Deadline violation latches fault. Runtime activation still pending.
