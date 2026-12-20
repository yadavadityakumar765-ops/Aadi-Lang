"""Install and verify local Aadi libraries without executing package code."""
import argparse
import hashlib
import json
import re
import tempfile
import urllib.request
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
    commands.add_parser("catalog")
    fetch = commands.add_parser("fetch")
    fetch.add_argument("package", help="exact name@version from catalog")
    fetch.add_argument("--offline", action="store_true")
    commands.add_parser("list")
    commands.add_parser("verify")
    args = parser.parse_args()
    if args.action in ("catalog", "fetch"):
        directory = Path(__file__).resolve().parents[1]/"registry"
        catalog = json.loads((directory/"index.json").read_text(encoding="utf8"))
        if args.action == "catalog":
            print(*sorted(catalog), sep="\n")
            return
        if args.package not in catalog or not re.fullmatch(r"[a-z][a-z0-9_-]*@\d+\.\d+\.\d+",args.package):
            raise ValueError("unknown package or version")
        name, version = args.package.split("@")
        if args.offline:
            data = (directory/(name+".aadi")).read_bytes()
        else:
            url = "https://raw.githubusercontent.com/yadavadityakumar765-ops/Aadi-Lang/e2a56b817972ebaccbefe87c1b4cd0633821b19a/registry/"
            with urllib.request.urlopen(url+name+".aadi",timeout=15) as response:
                data = response.read(1048577)
        if len(data)>1048576 or hashlib.sha256(data).hexdigest()!=catalog[args.package]:
            raise ValueError("registry integrity check failed")
        with tempfile.TemporaryDirectory() as tmp:
            source=Path(tmp)
            (source/"main.aadi").write_bytes(data)
            (source/"aadi.json").write_text(json.dumps(dict(name=name,version=version)),encoding="utf8")
            install_local(source)
        return
    install_local(args.directory if args.action=="install" else None,args.action)


def install_local(directory, action="install"):
    root = Path("packages")
    if root.is_symlink():
        raise ValueError("expected a local packages directory")
    if action == "install":
        src = directory.resolve(strict=True)
        plan = {}
        active = set()

        def resolve(directory, expected=None):
            if directory.is_symlink() or (directory/"aadi.json").is_symlink():
                raise ValueError("linked dependencies are not supported")
            meta = json.loads((directory/"aadi.json").read_text(encoding="utf8"))
            name, version = meta["name"], meta["version"]
            if not re.fullmatch(r"[a-z][a-z0-9_-]*", name) or not re.fullmatch(r"\d+\.\d+\.\d+", version):
                raise ValueError("invalid package name or version")
            if expected and expected != (name, version):
                raise ValueError(f"dependency mismatch for {expected[0]}")
            if name in active:
                raise ValueError(f"dependency cycle at {name}")
            if name in plan:
                if plan[name][0] != version:
                    raise ValueError(f"version conflict for {name}")
                return
            deps = meta.get("dependencies", {})
            if not isinstance(deps, dict):
                raise ValueError("dependencies must be an object")
            active.add(name)
            for key, pin in sorted(deps.items()):
                if not re.fullmatch(r"[a-z][a-z0-9_-]*", key):
                    raise ValueError("invalid dependency name")
                resolve(src.parent/key, (key, pin))
            active.remove(name)
            target = root/name
            files = snapshot(directory)
            if target.is_symlink():
                raise ValueError("linked package target")
            if target.exists():
                if not expected:
                    raise ValueError("package already installed")
                old = json.loads((target/"aadi.lock").read_text(encoding="utf8"))
                if (old["version"] != version or old.get("dependencies", {}) != deps
                        or digest(files) != old["sha256"] or snapshot(target) != files):
                    raise ValueError(f"installed dependency conflicts with {name}")
            plan[name] = version, deps, files

        resolve(src)
        root.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=root) as tmp:
            for name, (version, deps, files) in plan.items():
                if (root/name).exists():
                    continue
                staging = Path(tmp)/name
                for key, data in files.items():
                    dest = staging/key
                    dest.parent.mkdir(parents=True, exist_ok=True)
                    dest.write_bytes(data)
                lock = dict(name=name, version=version, dependencies=deps, sha256=digest(files))
                (staging/"aadi.lock").write_text(json.dumps(lock, indent=2)+"\n", encoding="utf8")
            for staged in list(Path(tmp).iterdir()):
                staged.rename(root/staged.name)
        print(f'import "packages/{name}/main.aadi";')
    else:
        for installed in sorted(root.glob("*")):
            if installed.is_symlink() or not installed.is_dir():
                raise ValueError(f"invalid package path {installed}")
            lock = json.loads((installed/"aadi.lock").read_text(encoding="utf8"))
            if action == "verify" and (lock["name"] != installed.name or
                                            digest(snapshot(installed)) != lock["sha256"]):
                raise ValueError(f"modified package {installed.name}")
            if action == "verify":
                for key, pin in lock.get("dependencies", {}).items():
                    if not re.fullmatch(r"[a-z][a-z0-9_-]*", key) or (root/key).is_symlink():
                        raise ValueError("invalid dependency")
                    dep = json.loads((root/key/"aadi.lock").read_text(encoding="utf8"))
                    if dep["version"] != pin:
                        raise ValueError(f"wrong version of {key}")
            print(installed.name, lock["version"])


if __name__ == "__main__":
    try:
        run()
    except (OSError, KeyError, ValueError, TypeError) as error:
        raise SystemExit(f"aadi-pkg: {error}")
