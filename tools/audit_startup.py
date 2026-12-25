import re
import struct
import sys
from pathlib import Path

data = Path(sys.argv[1]).read_bytes()
lines = Path(sys.argv[2]).read_text().splitlines()
base = 0x08000000
# Include register aliases within each peripheral, not only base literals.
regions = [(0x40021000, 0x40021048, "RCC"),
           (0x40022000, 0x40022040, "FLASH"),
           (0x40003000, 0x40003010, "IWDG"),
           (0x40002c00, 0x40002c10, "WWDG")]
hits = {}
for off in range(0, len(data)-3, 4):
    v = struct.unpack_from("<I", data, off)[0]
    for lo, hi, name in regions:
        if lo <= v < hi and v % 4 == 0:
            hits[base+off] = (name, v)
count = 0
for i, line in enumerate(lines):
    if not re.search(r"\bldr(?:\.w|\.n)?\b", line):
        continue
    for token in re.findall(r"\b(?:0x)?0?8[0-9a-f]{6}\b", line.lower()):
        addr = int(token, 16)
        if addr in hits:
            count += 1
            name, value = hits[addr]
            print(f"\n{name} literal {value:#010x} at {addr:#010x}")
            print("\n".join(lines[max(0,i-4):i+32]))
            break
if not count:
    raise SystemExit("No references matched; inspect disassembler format")
print(f"Matched {count} references")
print("\nCandidates only: verify instruction boundaries, register dataflow and reachability.")
