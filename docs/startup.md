# Link-only startup probe

Application vector base 0x08002800; candidate 118 KiB flash region, conservative 8 KiB RAM link budget (not confirmed silicon capacity). 128 vectors, data copy, BSS clear, VTOR update, default fault halt, 2 KiB reserved stack. Interrupts remain masked. SysTick reload arithmetic tested but timer not enabled. No clocks, watchdog, peripheral IRQs or outputs configured. Probe ELF is compile/link evidence only; do not flash. Bootloader handoff, RAM reservation, exact vector count and watchdog behavior require qualification.
