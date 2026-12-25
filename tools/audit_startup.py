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

# Direct call sites and exact startup ranges, independent of literal matching.
for i, line in enumerate(lines):
    if re.search(r"\b(?:bl|b\.w)\s+(?:0x)?0?800(?:6b38|6b4c|6b60|759c|75c4|75d4|75e8)\b", line):
        print("\nCall site:")
        print("\n".join(lines[max(0,i-8):i+3]))
for lo, hi in [(0x08002cd0,0x08002d30),(0x08003718,0x08003764),(0x08006dc0,0x08006e64)]:
    print(f"\nStartup range {lo:#x}..{hi:#x}")
    for line in lines:
        m = re.match(r"\s*([0-9a-f]+):", line)
        if m and lo <= int(m[1],16) < hi:
            print(line)

# GPIO output helpers and status handlers in the pinned full image.
gpio_calls = 0
for i, line in enumerate(lines):
    if re.search(r"\b(?:bl|b\.w)\s+(?:0x)?0?800(?:64a6|64aa)\b", line):
        gpio_calls += 1
        print("\nGPIO helper caller:")
        print("\n".join(lines[max(0,i-12):i+4]))
if not gpio_calls:
    raise SystemExit('No GPIO helper calls matched')
for lo, hi in [(0x080064a6,0x080064ae),(0x08007900,0x08007a50),(0x08004fa0,0x08005060),(0x080053d8,0x080054dc),(0x08007760,0x08007920),(0x08003800,0x08003900)]:
    print(f"\nOutput candidate range {lo:#x}..{hi:#x}")
    for line in lines:
        m = re.match(r"\s*([0-9a-f]+):", line)
        if m and lo <= int(m[1],16) < hi:
            print(line)

# Resolve GPIO literal loads and show their complete local dataflow.
print("\nGPIO register reference evidence:")
gpio_literals = {}
for off in range(0x2800, len(data)-3, 4):
    v = struct.unpack_from("<I", data, off)[0]
    if any(lo <= v < lo+0x40 for lo in (0x40010800,0x40010c00,0x40011000)):
        gpio_literals[base+off] = v
for i,line in enumerate(lines):
    if not re.search(r"\bldr(?:\.w|\.n)?\b",line):
        continue
    for token in re.findall(r"\b(?:0x)?0?8[0-9a-f]{6}\b",line.lower()):
        addr = int(token,16)
        if addr in gpio_literals:
            print(f"\nGPIO literal {gpio_literals[addr]:#010x} at {addr:#010x}")
            print("\n".join(lines[max(0,i-3):i+48]))
            break

# Trace status-byte references, including nearby base pointers.
print("\nVehicle status and UART evidence:")
for i,line in enumerate(lines):
    m = re.search(r"\bldr(?:\.w|\.n)?\b.*@\s*\(?(0x[0-9a-f]+)",line)
    if not m:
        continue
    off = int(m[1],16)-base
    if not 0 <= off <= len(data)-4:
        continue
    v = struct.unpack_from("<I",data,off)[0]
    if 0x200000d0 <= v <= 0x200000f0:
        print(f"\nStatus pointer {v:#010x}")
        print("\n".join(lines[max(0,i-2):i+35]))
    elif re.search(r"\b(?:bl|b\.w)\s+0x800357c\b",line):
        print(line)
for i,line in enumerate(lines):
    if re.search(r"\b(?:bl|b\.w)\s+(?:0x)?0?800357c\b",line):
        print("\nUART packet caller:")
        print("\n".join(lines[max(0,i-16):i+2]))

# Trace the two-byte 0x29 payload and nearby structure pointers.
print("\nUART 0x29 payload references:")
for i,line in enumerate(lines):
    if not re.search(r"\bldr(?:\.w|\.n)?\b",line):
        continue
    for token in re.findall(r"\b(?:0x)?0?8[0-9a-f]{6}\b",line.lower()):
        off=int(token,16)-base
        if 0 <= off <= len(data)-4:
            v=struct.unpack_from("<I",data,off)[0]
            if 0x200003b0 <= v <= 0x200003ed:
                print(f"\nPayload-area pointer {v:#010x}")
                print("\n".join(lines[max(0,i-4):i+90]))
                break

print("\nSoftware serial initialization evidence:")
for line in lines:
    m = re.match(r"\s*([0-9a-f]+):", line)
    if m and 0x08003a28 <= int(m[1],16) < 0x08003b10:
        print(line)
for i,line in enumerate(lines):
    if re.search(r"\b(?:bl|b\.w)\s+(?:0x)?0?800(?:3a28|38a8)\b",line):
        print("\nSoftware serial caller:")
        print("\n".join(lines[max(0,i-20):i+4]))
