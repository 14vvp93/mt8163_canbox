# Hardware evidence baseline

Pinned full image: public_worker commit 3a5896257a5a8836324d6ab48f8aeec1400f4d91, Git blob b4a9fdf88904eaa4f5de3e05023ad6664dbefa52, 131072 bytes. Audit workflow verifies blob identity and records SHA256, vector candidates and aligned peripheral literals. Linear disassembly includes data and must not be treated as a recovered control-flow graph.

Prior static evidence: PA9/PA10 UART AF4, PA11/PA12 CAN AF1; GPIOA 0x40010800, RCC 0x40021000, CAN 0x40006400. N32-compatible peripheral layout, exact part unresolved. Observed application VTOR 0x08002800. RAM size and output polarity not established. No production register writes or linker configuration authorized by this inventory alone.
