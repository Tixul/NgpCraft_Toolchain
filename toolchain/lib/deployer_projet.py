#!/usr/bin/env python3
"""deployer_projet.py DOSSIER_PROJET [...] : met la bibliothèque libre dans un projet construit
avec la chaîne OFFICIELLE (makefile du template : cc900 + tulink via tools/build_utils.py).

Écrit DOSSIER/lib/ngpcraft.lib (format Toshiba, `construire_toshiba.py`), DOSSIER/lib/include/
(en-têtes C), DOSSIER/lib/README.md, ajoute `SET NGPC_LIB=ngpcraft` au build.bat (choix
ngpcraft / official / none) et remplace dans le makefile le bloc
    ifneq ($(strip $(SYSTEM_LIB)),) / LINK_LIBS = "$(SYSTEM_LIB)" / else / LINK_LIBS = / endif
par un bloc qui lie lib/ngpcraft.lib quand SYSTEM_LIB n'est pas donné. L'éditeur de liens ne
tire que ce qui manque : un projet qui n'appelle rien de la lib garde la MÊME ROM (vérifié sur
le template). Relancer sur un projet déjà équipé met seulement la lib et les en-têtes à jour."""
import os
import shutil
import sys

ICI = os.path.dirname(os.path.abspath(__file__))
LIB = ICI if os.path.isdir(os.path.join(ICI, "include")) else os.path.dirname(ICI)
BINAIRE = next(p for p in (os.path.join(LIB, "dist", "ngpcraft.lib"), os.path.join(LIB, "ngpcraft.lib"))
               if os.path.exists(p))
INCLUDE = os.path.join(LIB, "include")

ANCIEN = ['ifneq ($(strip $(SYSTEM_LIB)),)', 'LINK_LIBS = "$(SYSTEM_LIB)"', 'else', 'LINK_LIBS =',
          'endif']
NOUVEAU = [
    "# Library linked last (see lib/README.md). NGPC_LIB chooses it:",
    "#   ngpcraft (default) : lib/ngpcraft.lib, free and open-source replacement for the kit's",
    "#                        system.lib + c900ml.lib (https://github.com/Tixul/NgpCraft_Toolchain)",
    "#   official           : the kit's c900ml.lib ($(THOME)/LIB) and system.lib (SYSTEM_LIB, or",
    "#                        system.lib at the project root)",
    "#   none               : no library",
    "# e.g. `make NGPC_LIB=official`, or `SET NGPC_LIB=official` in build.bat. The linker only",
    "# takes the routines your code calls and does not define itself. A SYSTEM_LIB given",
    "# explicitly is always linked first.",
    "NGPC_LIB ?= ngpcraft",
    "NGPCRAFT_LIB ?= lib/ngpcraft.lib",
    "",
    "LINK_LIBS =",
    "ifneq ($(strip $(SYSTEM_LIB)),)",
    'LINK_LIBS += "$(SYSTEM_LIB)"',
    "endif",
    "ifeq ($(NGPC_LIB),ngpcraft)",
    "ifneq ($(wildcard $(NGPCRAFT_LIB)),)",
    'LINK_LIBS += "$(NGPCRAFT_LIB)"',
    "# its C headers (stdio.h, string.h, math.h...): after the project's own ones",
    "CDEFS += -I$(dir $(NGPCRAFT_LIB))include",
    "endif",
    "endif",
    "ifeq ($(NGPC_LIB),official)",
    "ifeq ($(strip $(SYSTEM_LIB)),)",
    "ifneq ($(wildcard system.lib),)",
    'LINK_LIBS += "system.lib"',
    "endif",
    "endif",
    'LINK_LIBS += "$(THOME)/LIB/c900ml.lib"',
    "endif",
]

ANCIEN_NGPCRAFT_DEBUT = "# lib/ngpcraft.lib: free, open-source replacement for system.lib + c900ml.lib"
ANCIEN_NGPCRAFT_FIN = ["LINK_LIBS =", "endif", "endif"]

BAT = [
    "REM --- Library linked last: ngpcraft (free, lib\\ngpcraft.lib), official (the kit's",
    "REM     c900ml.lib from compilerPath\\LIB, plus system.lib) or none. See lib\\README.md ---",
    "SET NGPC_LIB=ngpcraft",
    "",
]

README = """# lib/ — NgpCraft free library

`ngpcraft.lib` replaces the two proprietary libraries of the original kit, `system.lib` (SNK)
and `c900ml.lib` (Toshiba): BIOS helpers (`SYSTEM_CALL`, `WRITE_FLASH_RAM`, `CLR_FLASH_RAM`...),
32-bit multiply/divide, `float`/`double`/`long double`, and the C library (`string.h`,
`ctype.h`, `stdlib.h`, `stdio.h` with `sprintf`/`sscanf`, `math.h`). Headers are in `include/`.

Written from scratch, MIT licensed. Sources, tests and notes:
https://github.com/Tixul/NgpCraft_Toolchain (`toolchain/lib`).

The linker only pulls the routines your code calls and does not define itself, so a project
that uses none of them gets exactly the same ROM.

## Choosing the library

The makefile variable `NGPC_LIB` (also read from the environment) selects what is linked last:

| `NGPC_LIB` | Linked |
|---|---|
| `ngpcraft` (default) | `lib/ngpcraft.lib`, and `lib/include/` is added after the project's include folders |
| `official` | the kit's `c900ml.lib` from `$(THOME)/LIB`, and `system.lib` (`SYSTEM_LIB`, or `system.lib` at the project root) |
| `none` | nothing |

- `build.bat`: change the line `SET NGPC_LIB=ngpcraft`.
- `make`: `make NGPC_LIB=official`.
- A `SYSTEM_LIB` given explicitly is always linked, before the chosen library.
"""

def ecrire(chemin, octets):
    tmp = chemin + ".tmp"
    with open(tmp, "wb") as f:
        f.write(octets)
    os.replace(tmp, chemin)

def deployer(projet):
    mk = next((os.path.join(projet, n) for n in ("makefile", "Makefile")
               if os.path.isfile(os.path.join(projet, n))), None)
    if not mk:
        return f"{projet} : pas de makefile"
    brut = open(mk, "rb").read()
    texte = brut.decode("utf-8")
    nl = "\r\n" if "\r\n" in texte else "\n"
    ancien, nouveau = nl.join(ANCIEN) + nl, nl.join(NOUVEAU) + nl
    if "NGPC_LIB ?=" in texte:
        etat = "makefile déjà équipé"
    elif ANCIEN_NGPCRAFT_DEBUT in texte:
        lignes = texte.split(nl)
        i0 = lignes.index(ANCIEN_NGPCRAFT_DEBUT)
        i1 = next(k for k in range(i0, len(lignes) - 2) if lignes[k:k + 3] == ANCIEN_NGPCRAFT_FIN) + 3
        lignes[i0:i1] = NOUVEAU
        ecrire(mk, nl.join(lignes).encode("utf-8"))
        etat = "makefile mis à jour (choix NGPC_LIB)"
    elif texte.count(ancien) == 1:
        ecrire(mk, texte.replace(ancien, nouveau).encode("utf-8"))
        etat = "makefile modifié"
    else:
        return f"{projet} : bloc LINK_LIBS attendu introuvable, rien fait"
    dl = os.path.join(projet, "lib")
    os.makedirs(os.path.join(dl, "include"), exist_ok=True)
    ecrire(os.path.join(dl, "ngpcraft.lib"), open(BINAIRE, "rb").read())
    for h in sorted(os.listdir(INCLUDE)):
        if h.endswith(".h"):
            ecrire(os.path.join(dl, "include", h), open(os.path.join(INCLUDE, h), "rb").read())
    ecrire(os.path.join(dl, "README.md"), README.replace("\n", nl).encode("utf-8"))
    for bat in ("build.bat",):
        pb = os.path.join(projet, bat)
        if not os.path.isfile(pb):
            continue
        bb = open(pb, "rb").read()
        bt = bb.decode("latin-1")
        if "NGPC_LIB" in bt:
            continue
        bn = "\r\n" if "\r\n" in bt else "\n"
        bl = bt.split(bn)
        k = next((n for n, l in enumerate(bl) if l.upper().startswith("SET COMPILERPATH=")), None)
        if k is None:
            etat += f" ; {bat} : ligne compilerPath introuvable, NON modifié"
            continue
        bl[k + 1:k + 1] = [""] + BAT[:-1]
        ecrire(pb, bn.join(bl).encode("latin-1"))
        etat += f" ; {bat} : SET NGPC_LIB ajouté"
    return f"{projet} : {etat}, lib/ à jour"

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)
    for p in sys.argv[1:]:
        print(deployer(os.path.abspath(p)))
