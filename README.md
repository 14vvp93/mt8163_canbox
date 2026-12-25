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

## 0.0.1 accelerated bench milestone

Full file-by-file audit, additional fuzzing and maximum branch coverage move to 0.0.2. Existing host, sanitizer, coverage and ARM CI remain mandatory; critical findings must be fixed. Hardware and recovery gates above remain unchanged. A link-only artifact is not a flashable UPG.
