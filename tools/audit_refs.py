import re
import sys
from pathlib import Path

lines = Path(sys.argv[1]).read_text().splitlines()
targets = {0x08000000 + x for x in (0x8f0, 0x1794, 0x1914, 0x493c, 0x54e8, 0x40bc, 0x40c4, 0x47cc, 0x3af4, 0x2a58, 0x2b6c, 0x7580, 0x75a8, 0x75bc, 0x75d0, 0x75e4, 0x7600)}
for i, line in enumerate(lines):
    if not re.search(r"\bldr(?:\.w|\.n)?\b", line):
        continue
    addresses = {int(x, 16) for x in re.findall(r"\b0?8[0-9a-f]{6}\b", line.lower())}
    if addresses & targets:
        print("\nCandidate PC-relative load:")
        print("\n".join(lines[max(0,i-2):i+7]))
