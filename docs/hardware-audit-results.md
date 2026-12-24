# Full image audit results

Run: https://github.com/14vvp93/mt8163_canbox/actions/runs/51594881772 (success).
SHA256: e04e37d908134553b905fc105344be117a23f454343e9d4c8a9415711b9bd9c0.
Boot vectors at 0x08000000: SP 0x20001b68, reset 0x0800015d.
Application vectors at 0x08002800: SP 0x200026a8, reset 0x0800295d.
Non-default external vector candidates (IRQ = vector index minus 16): 6 -> 0x08005dd7, 9 -> 0x08005e0b, 23 -> 0x08005e23, 29 -> 0x08007059, 30 -> 0x0800705d, 37 -> 0x080073e5, 39 -> 0x0800741d, 40 -> 0x08005def. SysTick candidate 0x08006fb5. Handler semantics not established by addresses alone.
Aligned literal hits: RCC 23, GPIOA 8, GPIOB 9, GPIOC 8, CAN 5, USART1 10, ADC candidate 4, VTOR 2. These are literal candidates, not proof of accesses.
The stock application SP is not proof of total SRAM. The image size does not establish writable application limits or reserved flash pages. No production linker or GPIO outputs enabled.
