# Development rules

Use GitHub Actions for builds and tests. Inspect all runs after each commit; fix failures before release. Keep code small, deterministic, and free of vendor branding. Preserve user README edits. Use decimal X.Y.Z versions. No unverified CAN transmissions, GPIO assignments, or flash writes. Document evidence and unknowns. Never publish a flashable artifact before hardware and recovery qualification.

## Established hardware baseline

N32G432CB is the selected development target, backed by the previous vehicle-tested firmware. Read docs/hardware.md before hardware work. Do not repeat MCU identification or reopen established decisions without new contradictory evidence. Distinguish selected compatibility baseline from physical die identification and new firmware hardware qualification. Preserve prior confirmed findings; update obsolete documentation when a decision changes. Use targeted reference checks only for unresolved implementation details.
