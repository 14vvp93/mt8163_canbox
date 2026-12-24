"""Read-only inventory of a pinned full flash image; no flashing."""
import hashlib
import struct
import sys
from pathlib import Path

data = Path(sys.argv[1]).read_bytes()
assert len(data) == 131072, "Unexpected image size"
assert hashlib.sha1(b"blob 131072\0" + data).hexdigest() == "b4a9fdf88904eaa4f5de3e05023ad6664dbefa52", "Unexpected Git blob"
base = 0x08000000
print("SHA256:", hashlib.sha256(data).hexdigest())
for offset in (0, 0x2800):
    sp, reset = struct.unpack_from("<II", data, offset)
    print(f"Vector candidate {base+offset:#010x}: SP={sp:#010x} RESET={reset:#010x}")
    for i in range(1, 64):
        value, = struct.unpack_from("<I", data, offset+4*i)
        if value & 1 and base <= (value & ~1) < base+len(data):
            print(f"  vector {i:2}: {value:#010x}")
print("Aligned literal candidates (not proof of register access):")
for addr in (0x40021000,0x40010800,0x40010c00,0x40011000,0x40006400,0x40013800,0x40020800,0xe000ed08):
    needle = struct.pack("<I", addr)
    hits = [base+i for i in range(0,len(data)-3,4) if data[i:i+4]==needle]
    print(f"{addr:#010x}: {len(hits)} hits", " ".join(f"{x:#010x}" for x in hits[:32]))
