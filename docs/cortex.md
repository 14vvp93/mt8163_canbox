# Cortex-M4 interrupt primitives

NVIC enable, disable and pending clear use write-one registers without read-modify-write. IRQ range limited to the candidate 128-entry vector table; this does not qualify individual peripheral IRQs. SysTick configuration accepts an already verified core clock and programs a 1 ms tick. Caller must establish clock, vector handlers and interrupt state before enabling interrupts. No peripheral clock or watchdog writes are enabled. RAM remains a link-only budget; stock initial SP 0x200026a8 is evidence of an address above 8 KiB, not proof of total capacity.
