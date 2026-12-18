"""Install and verify local Aadi libraries without executing package code."""
import argparse
import hashlib
import json
import re
import tempfile
from pathlib import Path


def snapshot(source):
    files = {}
    for file in sorted(source.rglob("*")):
        if file.is_symlink():
            raise ValueError("links are not allowed in packages")
        if file.is_file() and file.suffix == ".aadi":
            files[file.relative_to(source).as_posix()] = file.read_bytes()
    if "main.aadi" not in files:
        raise ValueError("package needs a main.aadi entry point")
    return files


def digest(files):
    return {k: hashlib.sha256(v).hexdigest() for k, v in files.items()}


def run():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="action", required=True)
    install = commands.add_parser("install")
    install.add_argument("directory", type=Path)
    commands.add_parser("list")
    commands.add_parser("verify")
    args = parser.parse_args()
    root = Path("packages")
    if root.is_symlink():
        raise ValueError("expected a local packages directory")
    if args.action == "install":
        src = args.directory.resolve(strict=True)
        meta = json.loads((src/"aadi.json").read_text(encoding="utf8"))
        name, version = meta["name"], meta["version"]
        if not re.fullmatch(r"[a-z][a-z0-9_-]*", name) or not re.fullmatch(r"\d+\.\d+\.\d+", version):
            raise ValueError("invalid package name or version")
        target = root/name
        if target.exists() or target.is_symlink():
            raise ValueError("package already installed")
        files = snapshot(src)
        root.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=root) as tmp:
            staging = Path(tmp)/name
            for key, data in files.items():
                dest = staging/key
                dest.parent.mkdir(parents=True, exist_ok=True)
                dest.write_bytes(data)
            lock = dict(name=name, version=version, sha256=digest(files))
            (staging/"aadi.lock").write_text(json.dumps(lock, indent=2)+"\n", encoding="utf8")
            staging.rename(target)
        print(f'import "packages/{name}/main.aadi";')
    else:
        for installed in sorted(root.glob("*")):
            if installed.is_symlink() or not installed.is_dir():
                raise ValueError(f"invalid package path {installed}")
            lock = json.loads((installed/"aadi.lock").read_text(encoding="utf8"))
            if args.action == "verify" and (lock["name"] != installed.name or
                                            digest(snapshot(installed)) != lock["sha256"]):
                raise ValueError(f"modified package {installed.name}")
            print(installed.name, lock["version"])


if __name__ == "__main__":
    try:
        run()
    except (OSError, KeyError, ValueError, TypeError) as error:
        raise SystemExit(f"aadi-pkg: {error}")
