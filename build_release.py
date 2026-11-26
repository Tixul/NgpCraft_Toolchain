#!/usr/bin/env python3
"""build_release.py - build the ready-to-use `ngpcraft` program for THIS system and zip it.

    python -m pip install pyinstaller
    python build_release.py

Result: dist/ngpcraft-<version>-<system>.zip (windows, linux, macos-arm64, macos-x64).
The toolchain sources are shipped as data (`toolchain/`) and imported at run time.
"""
import ast
import os
import platform
import shutil
import stat
import subprocess
import sys
import zipfile

ICI = os.path.dirname(os.path.abspath(__file__))
DIST = os.path.join(ICI, "dist")
WORK = os.path.join(ICI, "build_release")

sys.path.insert(0, ICI)
from ngpcraft import VERSION  # noqa: E402


def system_name():
    if sys.platform.startswith("win"):
        return "windows"
    if sys.platform == "darwin":
        return "macos-arm64" if platform.machine() in ("arm64", "aarch64") else "macos-x64"
    return "linux"


def stdlib_imports(root):
    noms = set()
    for d, _dirs, fs in os.walk(root):
        for f in fs:
            if f.endswith(".py"):
                tree = ast.parse(open(os.path.join(d, f), encoding="utf-8").read())
                for n in ast.walk(tree):
                    if isinstance(n, ast.Import):
                        noms.update(a.name.split(".")[0] for a in n.names)
                    elif isinstance(n, ast.ImportFrom) and n.module and not n.level:
                        noms.add(n.module.split(".")[0])
    return sorted(n for n in noms if n in sys.stdlib_module_names)


def main():
    toolchain = os.path.join(ICI, "toolchain")
    hidden = stdlib_imports(toolchain) + ["concurrent.futures", "concurrent.futures.process",
                                          "multiprocessing.spawn"]
    cmd = [sys.executable, "-m", "PyInstaller", "--noconfirm", "--clean", "--onedir",
           "--console", "--name", "ngpcraft",
           "--distpath", DIST, "--workpath", os.path.join(WORK, "work"), "--specpath", WORK,
           "--add-data", f"{toolchain}{os.pathsep}toolchain"]
    for h in hidden:
        cmd += ["--hidden-import", h]
    cmd.append(os.path.join(ICI, "ngpcraft.py"))
    subprocess.run(cmd, check=True)

    app = os.path.join(DIST, "ngpcraft")
    for f in ("README.md", "LICENSE"):
        shutil.copy2(os.path.join(ICI, f), os.path.join(app, f))
    z = os.path.join(DIST, f"ngpcraft-{VERSION}-{system_name()}.zip")
    with zipfile.ZipFile(z + ".tmp", "w", zipfile.ZIP_DEFLATED) as zf:
        for d, _dirs, fs in os.walk(app):
            for f in fs:
                p = os.path.join(d, f)
                info = zipfile.ZipInfo.from_file(p, os.path.join("ngpcraft", os.path.relpath(p, app)))
                info.compress_type = zipfile.ZIP_DEFLATED
                # keep the executable bit (Linux / macOS)
                info.external_attr = (os.stat(p).st_mode & 0xFFFF) << 16
                with open(p, "rb") as fh:
                    zf.writestr(info, fh.read())
    os.replace(z + ".tmp", z)
    print("OK:", z)


if __name__ == "__main__":
    main()
