#!/usr/bin/env python3
import json
import os
import sys

ICI = os.path.dirname(os.path.abspath(__file__))
TC = os.path.dirname(ICI)
V2 = os.path.join(TC, "NgpCraft_Toolchain_v2")
PUBLIE = not os.path.isdir(V2)
if PUBLIE:
    V2 = os.path.join(TC, "v2")
for _p in (os.path.join(V2, "scripts"), os.path.join(V2, "src", "asm900"),
           os.path.join(V2, "src"), V2):
    if _p not in sys.path:
        sys.path.insert(0, _p)

SORTIE = os.path.join(ICI, "ngpcraft.t9lib") if PUBLIE else os.path.join(ICI, "dist", "ngpcraft.t9lib")
INCLUDE = os.path.join(ICI, "include")

def sources():
    out = []
    for famille in ("runtime", "system", "float", "libc"):
        d = os.path.join(ICI, "src", famille)
        for racine, dirs, fichiers in os.walk(d):
            dirs.sort()
            for f in sorted(fichiers):
                if f.endswith((".asm", ".c")):
                    out.append(os.path.join(racine, f))
    return out

def construire(liste=False) -> int:
    from _compile_cache import compiler_modules, assembler
    srcs = sources()
    taches = []
    for s in srcs:
        nom = os.path.splitext(os.path.relpath(s, ICI))[0].replace(os.sep, "_")
        taches.append((s, [INCLUDE], {}, nom))
    modules, echecs = [], []
    vus = {}
    for s, t, (asm, info) in zip(srcs, taches, compiler_modules(taches, tolerant=True)):
        rel = os.path.relpath(s, ICI).replace(os.sep, "/")
        try:
            if asm is None:
                raise RuntimeError(info)
            obj = json.loads(assembler(asm, os.path.basename(s)))
        except Exception as e:
            echecs.append(f"{rel}: {type(e).__name__}: {str(e)[:200]}")
            continue
        obj["source"] = rel
        obj.pop("fichier_c", None)
        for sec in obj.get("sections", []):
            sec.pop("lignes", None)
        for sym in obj.get("publics", []):
            if sym in vus:
                echecs.append(f"{rel}: '{sym}' déjà défini par {vus[sym]}")
            vus[sym] = rel
        modules.append(obj)
        if liste:
            taille = sum(len(sec.get("data", "")) // 2 for sec in obj.get("sections", []))
            print(f"  {rel:40s} {taille:5d} o.  {' '.join(obj.get('publics', []))}")
    if echecs:
        print("construire : ÉCHEC")
        for e in echecs:
            print("  " + e)
        return 1
    os.makedirs(os.path.dirname(SORTIE), exist_ok=True)
    tmp = SORTIE + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as f:
        json.dump({"format": "t9lib", "version": 1, "modules": modules}, f,
                  separators=(",", ":"))
    os.replace(tmp, SORTIE)
    print(f"construire : {len(modules)} modules, {len(vus)} symboles -> {SORTIE}")
    return 0

if __name__ == "__main__":
    if os.environ.get("PYTHONHASHSEED") != "0":
        import subprocess
        sys.exit(subprocess.run([sys.executable, "-B"] + sys.argv,
                                env=dict(os.environ, PYTHONHASHSEED="0")).returncode)
    sys.exit(construire("--liste" in sys.argv))
