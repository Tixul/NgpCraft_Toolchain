#!/usr/bin/env python3
import os
import re
import shutil
import subprocess
import sys
import unicodedata

ICI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, ICI)
import construire as C

THOME = os.environ.get("THOME", "C:/t900")
SORTIE = os.path.join(os.path.dirname(C.SORTIE), "ngpcraft.lib")
TRAVAIL = os.environ.get("NGPCRAFT_LIB_TRAVAIL", "C:/tmp/ngpcraft_lib_toshiba")

def ascii_asm(texte: str, nom: str) -> str:
    out = []
    for n, ligne in enumerate(texte.splitlines(), 1):
        code, sep, com = ligne.partition(";")
        if not code.isascii():
            raise RuntimeError(f"{nom}:{n} : caractère non ASCII hors commentaire")
        com = unicodedata.normalize("NFKD", com).encode("ascii", "ignore").decode()
        code = re.sub(r"(?i)(align\s*=\s*\w+)\s*,\s*\w+", r"\1,1", code)
        out.append(code + sep + com)
    return "\r\n".join(out) + "\r\n"

def main() -> int:
    from _compile_cache import compiler_modules
    asm900 = os.path.join(THOME, "BIN", "asm900.exe")
    tulib = os.path.join(THOME, "BIN", "tulib.exe")
    if not (os.path.exists(asm900) and os.path.exists(tulib)):
        print(f"outils Toshiba introuvables dans {THOME} (variable THOME)")
        return 1
    shutil.rmtree(TRAVAIL, ignore_errors=True)
    os.makedirs(TRAVAIL)
    srcs = C.sources()
    taches = [(s, [C.INCLUDE], {}, os.path.splitext(os.path.relpath(s, ICI))[0].replace(os.sep, "_"))
              for s in srcs]
    rels, echecs = [], []
    env = dict(os.environ, THOME=THOME)
    for s, t, (asm, info) in zip(srcs, taches, compiler_modules(taches, tolerant=True)):
        nom = t[3]
        try:
            if asm is None:
                raise RuntimeError(info)
            chemin = os.path.join(TRAVAIL, nom + ".asm")
            with open(chemin, "w", encoding="ascii", newline="") as f:
                f.write(ascii_asm(asm, nom))
            r = subprocess.run([asm900, nom + ".asm"], cwd=TRAVAIL, env=env,
                               capture_output=True, text=True)
            rel = os.path.join(TRAVAIL, nom + ".rel")
            if r.returncode != 0 or not os.path.exists(rel):
                raise RuntimeError((r.stdout + r.stderr)[-600:])
            rels.append(nom + ".rel")
        except Exception as e:
            echecs.append(f"{nom}: {str(e)[:600]}")
    if echecs:
        print("construire_toshiba : ÉCHEC")
        for e in echecs:
            print("  " + e)
        return 1
    lib = os.path.join(TRAVAIL, "ngpcraft.lib")
    r = subprocess.run([tulib, "-r", "ngpcraft.lib"] + rels, cwd=TRAVAIL, env=env,
                       capture_output=True, text=True)
    if r.returncode != 0 or not os.path.exists(lib):
        print("tulib : ÉCHEC\n" + (r.stdout + r.stderr)[-1500:])
        return 1
    contenu = open(lib, "rb").read()
    perso = os.path.expanduser("~")
    marques = {perso.encode(), perso.replace("\\", "/").encode(), os.path.basename(perso).encode()}
    fuite = [m.decode() for m in marques if m and m in contenu]
    if fuite:
        print("construire_toshiba : REFUSÉ, chemin du dossier personnel inscrit dans la bibliothèque ; "
              "THOME et NGPCRAFT_LIB_TRAVAIL doivent être des dossiers neutres (ex. C:/t900, C:/tmp)")
        return 1
    os.makedirs(os.path.dirname(SORTIE), exist_ok=True)
    shutil.copyfile(lib, SORTIE + ".tmp")
    os.replace(SORTIE + ".tmp", SORTIE)
    print(f"construire_toshiba : {len(rels)} modules -> {SORTIE}")
    return 0

if __name__ == "__main__":
    if os.environ.get("PYTHONHASHSEED") != "0":
        sys.exit(subprocess.run([sys.executable, "-B"] + sys.argv,
                                env=dict(os.environ, PYTHONHASHSEED="0")).returncode)
    sys.exit(main())
