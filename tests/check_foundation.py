from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
assert re.fullmatch(r'[0-9]+\.[0-9]+\.[0-9]+', (root / 'VERSION').read_text().strip())
for name in ('AGENTS.md', 'CHANGELOG.md', 'docs/architecture.md', 'docs/hardware.md', 'protocol/README.md'):
    assert (root / name).stat().st_size > 0, name
for name in ('firmware/board', 'firmware/drivers', 'firmware/core', 'firmware/vehicle', 'firmware/display', 'firmware/power', 'firmware/storage', 'firmware/diagnostics', 'firmware/safety', 'android/native', 'android/service', 'android/sdk', 'android/app', 'boot', 'tools'):
    assert (root / name).is_dir(), name
print('Foundation checks passed')

header = (root / 'firmware/core/fw_version.h').read_text()
parts = [int(re.search(r'#define CB_FW_' + key + r' (\d+)', header).group(1)) for key in ('MAJOR', 'MINOR', 'PATCH')]
assert all(0 <= n <= 255 for n in parts)
assert '.'.join(map(str, parts)) == (root / 'VERSION').read_text().strip()
