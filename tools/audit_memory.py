import hashlib
import struct
import sys
from pathlib import Path

data = Path(sys.argv[1]).read_bytes()
assert hashlib.sha256(data).hexdigest() == "e04e37d908134553b905fc105344be117a23f454343e9d4c8a9415711b9bd9c0"
for start, end in ((0, 0x2800), (0x2800, len(data))):
    print(f"Region {start:#x}..{end:#x}")
    ram = {}
    peripheral = {}
    for offset in range(start, end - 3, 4):
        value, = struct.unpack_from("<I", data, offset)
        if 0x20000000 <= value <= 0x20010000 and value % 4 == 0:
            ram.setdefault(value, []).append(offset)
        if 0x40002c00 <= value < 0x40003400:
            peripheral.setdefault(value, []).append(offset)
    print("Highest aligned SRAM-like literals (not proof of access):")
    for value in sorted(ram, reverse=True)[:24]:
        print(f"  {value:#010x}: {', '.join(hex(x) for x in ram[value][:8])}")
    print("Candidate watchdog peripheral literals:")
    for value, offsets in sorted(peripheral.items()):
        print(f"  {value:#010x}: {', '.join(hex(x) for x in offsets[:12])}")
    print("Candidate watchdog key halfwords:")
    for key in (0x5555, 0xaaaa, 0xcccc):
        hits = [hex(i) for i in range(start, end-1, 2) if struct.unpack_from("<H", data, i)[0] == key]
        print(f"  {key:#06x}: {len(hits)} hits; {', '.join(hits[:16])}")
