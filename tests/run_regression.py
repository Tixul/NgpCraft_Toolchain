#!/usr/bin/env python3
"""run_regression.py - compile every program of tests/regression/ with the NgpCraft
compiler and report the ones that fail to compile.

These programs were produced by the random program generator (tests/random/gen.py)
and reduced; each one once exposed a code-generation bug that has since been fixed.
This script only checks that they still COMPILE. Checking that the generated code
behaves like the vendor compiler's needs that compiler and an emulator, which are not
part of this package.

Usage: python tests/run_regression.py
"""
import os
import sys

ICI = os.path.dirname(os.path.abspath(__file__))
V2 = os.path.join(os.path.dirname(ICI), "toolchain", "v2")
for p in (V2, os.path.join(V2, "src"), os.path.join(V2, "src", "asm900"),
          os.path.join(V2, "scripts")):
    sys.path.insert(0, p)
os.environ.setdefault("PYTHONHASHSEED", "0")
os.environ.setdefault("V2_WORKERS", "1")
import tempfile                                # noqa: E402
os.environ.setdefault("V2_CACHE", os.path.join(tempfile.gettempdir(), "ngpcraft_cache"))

from _compile_cache import compiler_modules   # noqa: E402

DEFINES = {"NGP_FAR": "__far", "NGP_NEAR": "__near", "__TLCS900__": "1"}


def main():
    dossier = os.path.join(ICI, "regression")
    fichiers = sorted(f for f in os.listdir(dossier) if f.endswith(".c"))
    echecs = 0
    for f in fichiers:
        chemin = os.path.join(dossier, f)
        try:
            compiler_modules([(chemin, (dossier,), dict(DEFINES), "m_c")], workers=1)
            print(f"ok    {f}")
        except Exception as e:                       # noqa: BLE001
            echecs += 1
            print(f"FAIL  {f}: {type(e).__name__}: {e}")
    print(f"{len(fichiers) - echecs}/{len(fichiers)} compiled")
    raise SystemExit(1 if echecs else 0)


if __name__ == "__main__":
    main()
