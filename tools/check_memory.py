import subprocess
import sys

# Link-only budget; not a physical SRAM capacity claim.
lines = subprocess.check_output(["arm-none-eabi-size", sys.argv[1]], text=True).splitlines()
text, data, bss = map(int, lines[1].split()[:3])
flash, ram = text + data, data + bss
print(f"Flash: {flash}/120832 bytes; static RAM: {ram}/6144 bytes (2048 reserved for stack)")
if flash > 120832 or ram > 6144:
    raise SystemExit("Link-only memory budget exceeded")
