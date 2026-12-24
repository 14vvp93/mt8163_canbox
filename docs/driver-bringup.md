# Driver bring-up

The MMIO interface permits host mock tests without touching hardware. UART polling primitives use the matching N32 USART status/data layout and handle receive errors by status then data read. They do not configure pins, clocks or interrupts. ARM CI compiles objects only; no linker, image or flash artifact. The register semantics remain subject to exact silicon and bench verification. CAN initialization and transmit remain disabled until independently checked.
