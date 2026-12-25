from pathlib import Path
import re
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
layout = (root / "firmware/storage/flash_layout.h").read_text()
linker = (root / "firmware/board/probe.ld").read_text()

def address(name):
    return int(re.search(r"\b" + name + r"\s*=\s*(0x[0-9a-fA-F]+)", layout)[1], 16)

def region(name):
    match = re.search(r"\b" + name + r"\s*\([^)]*\)\s*:\s*ORIGIN\s*=\s*(0x[0-9a-fA-F]+),\s*LENGTH\s*=\s*(\d+)K", linker)
    return int(match[1], 16), int(match[2]) * 1024

flash_origin, flash_budget = region("FLASH")
ram_origin, ram_budget = region("RAM")
stack = int(re.search(r"ASSERT\(__bss_end\s*\+\s*(\d+)\s*<=\s*__stack_top", linker)[1])
if flash_origin != address("CB_APP_BASE") or flash_origin + flash_budget != address("CB_SETTINGS_BASE"):
    raise SystemExit("Linker flash region disagrees with firmware layout")
if not 0 < stack < ram_budget:
    raise SystemExit("Invalid stack reservation")
# Link-only budget; not a physical SRAM capacity claim.
lines = subprocess.check_output(["arm-none-eabi-size", sys.argv[1]], text=True).splitlines()
text, data, bss = map(int, lines[1].split()[:3])
flash, ram = text + data, data + bss
print(f"Flash: {flash}/{flash_budget} bytes; static RAM: {ram}/{ram_budget-stack} bytes ({stack} reserved for stack)")
if flash > flash_budget or ram > ram_budget - stack:
    raise SystemExit("Link-only memory budget exceeded")
