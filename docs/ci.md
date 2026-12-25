# Firmware CI

One workflow with foundation, host and ARM jobs. Host tests use CMake/Ninja and CTest; all 32 existing host commands retain their sanitizer flags. ARM commands are preserved in tools/arm_check.sh. ARM GNU 14.2.Rel1 is pinned by release and cached; archive checksum verification remains a follow-up before release. Documentation-only pushes run foundation checks; PRs and manual runs always run full checks. Audit workflows remain independent. No flashable artifact is produced.
