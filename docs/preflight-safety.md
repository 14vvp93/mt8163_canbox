# Preflight safety package

The link-only image reserves the last 4 KiB of flash. Application range is 0x08002800..0x0801efff (114 KiB). The first reserved 2 KiB is a candidate settings region, the last 2 KiB is boot metadata. Range predicates are not permission to erase or program. Actual erase geometry and IAP preservation remain unqualified; no persistent writes are enabled.

Reverse request is evaluated on each standard 0x433 frame, including malformed frames (invalidate), not only after draining the queue. A provisional 500 ms freshness limit is independent of telemetry freshness. A gap, malformed frame, CAN loss or bus-off clears the request. Activation requires fresh repeated frames and the configured delay. No GPIO output is enabled. The timeout requires validation against actual capture cadence before deployment.

ACC physical direction remains unknown. No power switching or sleep mode is enabled. Release 0.0.1 remains blocked by electrical qualification, memory geometry, startup and runtime audit, and bench validation.

The candidate settings region now has a read-only append-log scanner. It selects the last CRC-valid record, skips torn records, never reuses partially programmed slots, and reports exhaustion without erasing. It is not connected to physical flash or startup yet. The ARM size checker uses the same 114 KiB budget as the linker. A latched application health fault blocks subsequent foreground steps even when the watchdog is inactive.

UART backpressure: raw snapshots are limited to 20 offers/s (50 ms), with a quarter-queue admission threshold; decoded data uses a half-queue threshold. Control responses retain foreground queue capacity. This is admission priority, not wire preemption; bytes already queued remain FIFO. No feature is disabled. Actual throughput and latency require bench measurements. Raw snapshots are not a lossless CAN capture.

Settings append writer: explicit qualification gate, no erase, no duplicate writes, two aligned words with immediate readback, recovery after interrupted write. Only mock backend tested; no MMIO backend or runtime activation. Full region returns FULL. N32G43x vendor header in RT-Thread (n32g43x_flash.h) enumerates 64 protection pages across 128 KiB, consistent with 2 KiB pages and stock application stride. Bootloader 1 KiB cursor stride does not establish erase size. IAP erases through the candidate settings region, so persistence across updates is not guaranteed.

Candidate MMIO word programmer follows N32G43x vendor FLASH_ProgramWord and unlock/lock sequence. Only aligned erased words in settings range are accepted. Bounded busy polling, error and readback checks, terminal fault on timeout. A timeout may leave controller unlocked/busy; caller must not resume runtime. No erase, option-byte or mass-erase API. Not wired into runtime; mock tests only, real flash execution stalls and watchdog/supply timing require qualification.

Integrated ARM entry now compiles the settings read, board startup and interrupt-driven application loop together. The link probe has a false qualification gate and halts before peripheral access. No deployment image, watchdog activation, physical outputs, CAN TX authorization or settings writes are enabled. Startup polling budget 100000 is provisional and not a measured timeout.
