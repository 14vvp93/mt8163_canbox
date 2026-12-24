# UART TX IRQ control candidate

TXE interrupt is enabled only when queued data exists and disabled after the last byte is handed to the peripheral. Foreground kick and session reset require exclusion of the UART ISR; register mapping remains a candidate. Reset discards queued TX and inserts a delimiter; already transmitted or in-flight bytes cannot be recalled. This helper is not wired into runtime or hardware IRQs yet. No claim of concurrent loss safety until critical sections and session transitions are integrated.

Package 18 ARM object: text 1564, data 0, BSS 2668 bytes. Host runtime size 2688 bytes. With the provisional 2048-byte stack reservation, runtime storage plus reserved stack is 4716 bytes, excluding other modules and actual stack measurement.
