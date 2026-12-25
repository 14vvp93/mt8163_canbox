# Application runtime

The foreground application owns one IRQ runtime, steering service and display service. ADC/key processing precedes UART key offers; CAN RX and bus-off handling precede display TX. IRQ handlers must use the embedded IRQ runtime. Zero initialization does not enable ADC or CAN TX. Hardware activation, IRQ vector binding and full application linking remain separate qualification tasks. The ARM object probe reports combined static memory; it is not a flashable image or a complete linked memory budget.

The link-only application probe binds USART1 IRQ37 and CAN RX0 IRQ54 to the shared runtime, using the existing SysTick counter. Weak default handlers preserve the startup-only probe. The combined ELF uses section garbage collection and the provisional 8 KiB RAM linker map. No interrupt enable, clock setup, watchdog feed or flash artifact is introduced. The probe must not be deployed: it accesses peripheral registers without qualified initialization.
