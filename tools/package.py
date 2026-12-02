# Python, file: tools/package.py
# Runtime: Python 3.10+
# Target: Build an importable Minecraft Bedrock .mcpack archive

from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile

ROOT = Path(__file__).resolve().parents[1]
PACK_DIR = ROOT / "behavior_pack"
OUTPUT = ROOT / "dist" / "Askal-Client.mcpack"

required = [PACK_DIR / "manifest.json", PACK_DIR / "scripts" / "main.js", PACK_DIR / "scripts" / "utils.js"]
for path in required:
    if not path.is_file():
        raise SystemExit(f"Required pack file is missing: {path.relative_to(ROOT)}")

OUTPUT.parent.mkdir(parents=True, exist_ok=True)
with ZipFile(OUTPUT, "w", compression=ZIP_DEFLATED) as archive:
    for path in sorted(PACK_DIR.rglob("*")):
        if path.is_file():
            archive.write(path, path.relative_to(PACK_DIR).as_posix())

with ZipFile(OUTPUT, "r") as archive:
    names = set(archive.namelist())
    assert "manifest.json" in names, "manifest.json must be at archive root"
    assert "scripts/main.js" in names
    assert "scripts/utils.js" in names

print(f"Built {OUTPUT.relative_to(ROOT)} ({OUTPUT.stat().st_size} bytes)")
