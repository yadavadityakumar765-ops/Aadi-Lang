"""Create an Aadi-Lang source archive from nonignored project files."""
from pathlib import Path
from subprocess import check_output
from zipfile import ZipFile, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
names = check_output(["git", "ls-files", "-co", "--exclude-standard", "-z"],
                     cwd=root).decode().split("\0")
output = root / "build" / "Aadi-Lang-0.3.0.zip"
output.parent.mkdir(exist_ok=True)
with ZipFile(output, "w", ZIP_DEFLATED) as archive:
    for name in sorted(filter(None, names)):
        path = root / name
        if path.is_file() and not path.is_symlink():
            archive.write(path, "Aadi-Lang/" + name)
print(output.name)
