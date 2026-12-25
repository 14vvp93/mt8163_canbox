# MT8163 CANBOX

Independent CAN bus adapter firmware and Android host for MT8163 (Android 9).

Target version: 0.0.1 (development, not flashable).

All builds and tests run on GitHub Actions. No physical flashing before hardware and recovery qualification.

## 0.0.1 scope freeze

Firmware only. Android app, SDK and new features are deferred to 0.0.2 after hardware tests. Remaining work is release-critical integration, safety fixes, reproducible bench build and recovery validation.

Bench acceptance gates (in order):

1. Verify stock backup and recovery path; confirm MCU memory geometry and application boundaries without destructive probing.
2. On an isolated, current-limited bench, qualify clock, reset, RAM, pin routing and UART; keep CAN silent and physical outputs disabled.
3. Validate passive CAN reception, freshness, loss handling and steering ADC against recorded inputs.
4. Qualify display transmission on an isolated test bus before any vehicle connection. Validate REVERSE and ILL electrical paths independently; leave unknown ACC direction untouched.
5. Confirm reset/fault behavior and recovery; only then consider a deployment package.

Passing host tests and ARM linking is not hardware acceptance. The existing false qualification gate remains in place until evidence supports a separate bench activation decision. No UPG release or physical flash writes are authorized by this checklist.

## Mandatory pre-build source audit

Review every tracked source, header, linker script, build script and test before the 0.0.1 bench build. Record file-level findings, fixes, tests and hardware-only exclusions. Target 100% reachable host line coverage and maximum branch coverage; explicitly justify each uncovered path. Coverage is not proof of correctness. Run all host tests with ASan/UBSan, static analysis, malformed-input tests, ARM linking and memory checks. Do not waive failures or enable hardware based on coverage alone. The full-code-audit CI artifact is a baseline, not a completed audit or release authorization.
