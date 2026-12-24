"""Passive byte census; no physical attribution from correlation alone."""
import collections
import csv
import gzip
import pathlib
import statistics
import sys

for path in sorted(pathlib.Path(sys.argv[1]).glob("*.csv*")):
    op = gzip.open if path.suffix == ".gz" else open
    groups = collections.defaultdict(list)
    with op(path, "rt", encoding="utf-8-sig") as stream:
        for row in csv.DictReader(stream):
            if row.get("kind", "frame") != "frame":
                continue
            try:
                ident = int(row["id_hex"], 16)
                data = bytes.fromhex(row["data_hex"])
            except (ValueError, KeyError):
                continue
            if len(data) > 8 or ident > 0x7ff:
                continue
            groups[ident, len(data)].append(data)
    print("\n", path.name, "frames", sum(map(len, groups.values())))
    for (ident, dlc), rows in sorted(groups.items()):
        masks = [0] * dlc
        for data in rows:
            for i, v in enumerate(data):
                masks[i] |= v ^ rows[0][i]
        print(f"{ident:03X}/{dlc} n={len(rows)} unique={len(set(rows))} varying={bytes(masks).hex()}")
        if ident in (0x201, 0x420, 0x433, 0x43e, 0x2a0, 0x295, 0x460):
            for i in range(dlc):
                counts = collections.Counter(d[i] for d in rows)
                print(" B", i, "range", min(counts), max(counts), "top", counts.most_common(8))
        if ident == 0x420 and dlc == 8:
            for i in (1, 2):
                deltas = collections.Counter((b[i]-a[i]) & 255 for a,b in zip(rows,rows[1:]))
                print(" modulo deltas B", i, deltas.most_common(12))
        if ident == 0x201 and dlc == 8:
            print(" speed word range", min(int.from_bytes(d[4:6],"big") for d in rows), max(int.from_bytes(d[4:6],"big") for d in rows))
