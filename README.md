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
4. Qualify display transmission on an isolated test bus before any vehicle connection. Validate the REVERSE electrical path; ILL is excluded from 0.0.1 and unknown ACC direction remains untouched.
5. Confirm reset/fault behavior and recovery; only then consider a deployment package.

Passing host tests and ARM linking is not hardware acceptance. The existing false qualification gate remains in place until evidence supports a separate bench activation decision. No UPG release or physical flash writes are authorized by this checklist.

## 0.0.1 accelerated bench milestone

Full file-by-file audit, additional fuzzing and maximum branch coverage move to 0.0.2. Existing host, sanitizer, coverage and ARM CI remain mandatory; critical findings must be fixed. Hardware and recovery gates above remain unchanged. A link-only artifact is not a flashable UPG.

## Vehicle-use sleep and wake acceptance

Deep sleep implementation is deferred pending actual ACC-off supply and current measurements. Low-power behavior remains a vehicle-use acceptance requirement, not a blocker for isolated bench qualification. Qualify sleep entry after ignition-off and bus inactivity, including loss of CAN traffic immediately after ACC-off. Stop periodic display TX, deassert qualified outputs, and prevent stale telemetry on wake. Verify wake sources against the actual board and stock behavior; do not assume ACC pin direction or CAN transceiver standby support. Measure total adapter current before and after sleep against stock under identical conditions, and verify repeated sleep/wake cycles without reset loops or bus disturbance. WFI with periodic SysTick alone is not proof of low-power acceptance. Do not release a vehicle-use UPG until these checks pass.
