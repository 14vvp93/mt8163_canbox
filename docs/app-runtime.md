# Application runtime

The foreground application owns one IRQ runtime, steering service and display service. ADC/key processing precedes UART key offers; CAN RX and bus-off handling precede display TX. IRQ handlers must use the embedded IRQ runtime. Zero initialization does not enable ADC or CAN TX. Hardware activation, IRQ vector binding and full application linking remain separate qualification tasks. The ARM object probe reports combined static memory; it is not a flashable image or a complete linked memory budget.
