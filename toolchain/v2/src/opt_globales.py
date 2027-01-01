import os
import re
import opt_asm as O
from opt_constantes import dispo, tueurs

REG = O.REG
STAT = {"globales : lectures": 0, "globales : chargements": 0}
_MEM = re.compile(r"\(\(?\s*(_\w+)\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+)\s*)?\)?(?::16|:24)?\)$")
_NUM = re.compile(r"(0x[0-9a-fA-F]+|\d+)$")
_NOM = re.compile(r"(?<!\w)_\w+")
_DECL = re.compile(r"\s*(public|extern)\b")
_LIT = {"ld", "cp", "add", "sub", "and", "or", "xor", "adc", "sbc", "mul", "muls", "div", "divs", "bit", "push", "ex"}
_NOMS = {1: ("C", "B", "E", "D", "L", "H", "A", "W"), 2: ("BC", "DE", "HL", "WA"), 4: ("XBC", "XDE", "XHL", "XWA")}
_CHARGE = {1: 5, 2: 5, 4: 5}

def _acces(i):
    import opt_module as A
    r = []
    b = i.mn[:-1] if i.mn not in O._SUFFIXABLES and i.mn[-1:] in "bw" and i.mn not in ("sub",) else i.mn
    for n, o in enumerate(i.ops):
        m = _MEM.match(o.strip())
        if not m:
            continue
        z = A.taille_acces(i, o) or 4
        if b == "ld":
            s = "w" if n == 0 else "r"
        elif b in ("cp", "bit", "push") or n == 1 and b in ("add", "sub", "and", "or", "xor", "adc", "sbc", "mul", "muls", "div", "divs"):
            s = "r"
        elif b == "lda":
            continue
        else:
            s = "rw"
        if b == "bit":
            z = 1
        r.append((m.group(1), int(m.group(2) or "0", 0), z, s, n))
    return b, r

class Monde:

    def __init__(self, M, asm_nomme, asm_reti=True):
        self.ecrit, self.appelle, self.pointeur, self.inconnu = {}, {}, set(), set()
        self.adresse, self.jamais, self.asm = set(), set(asm_nomme), set(asm_nomme)
        isr, prises = {"<asm>"} if asm_reti else set(), set()
        noms = {n for n, _ in M if n}
        self.definie = noms | {m.group(1) for _, ls in M for l in ls for m in [re.match(r"(_\w+):", l)] if m}
        doubles = {n for n in noms if sum(1 for m, _ in M if m == n) > 1}
        for n, ls in M:
            E, C = set(), set()
            for l in ls:
                t = l.split(";")[0].rstrip()
                if not t or _DECL.match(t):
                    continue
                if re.match(r"\w+:", t):
                    t = t.split(":", 1)[1]
                    if not t.strip():
                        continue
                m = re.match(r"\s*(\w+)\s*(.*)$", t)
                if not m:
                    continue
                mn, reste = m.group(1).lower(), m.group(2)
                if mn in ("cal", "calr", "call", "callr", "j", "jp", "jr", "jrl"):
                    cible = O._ops(reste)[-1].strip() if reste else ""
                    if re.match(r"L\w+$", cible) or mn[0] == "j" and re.match(r"X\w\w\+", cible):
                        continue
                    if cible in noms and cible not in doubles:
                        C.add(cible)
                    elif cible in asm_nomme or cible[:5] == "_C9H_":
                        if cible[:5] != "_C9H_":
                            C.add("<asm>")
                    else:
                        self.inconnu.add(n)
                    continue
                if mn in ("reti",):
                    isr.add(n)
                    continue
                if mn in ("ret", "djnz", "scf", "rcf", "nop", "ei", "di", "extz", "exts", "link", "unlk", "align", "ldf"):
                    continue
                if mn in ("dl", "dw", "db", "dfb", "dsb", "dsw", "dsl", "section"):
                    self.adresse.update(_NOM.findall(reste))
                    prises.update(_NOM.findall(reste))
                    continue
                if mn == "ldc":
                    self.pointeur.add(n)
                    self._dma = getattr(self, "_dma", set()) | {n}
                    continue
                if mn[:3] in ("ldi", "ldd") or mn == "swi" or mn[:2] in ("cpi", "cpd") and mn not in ("cpib",):
                    self.pointeur.add(n)
                    if mn == "swi":
                        self.inconnu.add(n)
                    continue
                ops = [o.strip() for o in O._ops(reste)]
                for k, o in enumerate(ops):
                    g = _MEM.match(o)
                    if g and mn != "lda":
                        lit = mn.rstrip("bw") in ("cp", "bit", "push", "pus") or mn == "cp" or k == 1 and mn not in ("inc", "dec", "incb", "decb", "incw", "decw", "ex") \
                            and not re.match(r"(set|res|chg|tset|stcf|sll|srl|sla|sra|rl|rr|rlc|rrc|pop)", mn)
                        if not lit:
                            E.add(g.group(1))
                        continue
                    a = _NOM.findall(o)
                    self.adresse.update(a)
                    prises.update(a)
                    if o.startswith("(") and "XSP" not in o.upper() and not re.match(r"\((0x[0-9a-fA-F]+|\d+)(:\w+)?\)$", o):
                        if not (mn.rstrip("bw") in ("cp", "bit") or mn == "cp" or mn[:4] == "push" or k == 1 and mn in ("ld", "add", "sub", "and", "or", "xor", "adc", "sbc", "mul", "muls", "div", "divs", "ldb", "ldw") or mn == "lda"):
                            self.pointeur.add(n)
            self.ecrit[n], self.appelle[n] = self.ecrit.get(n, set()) | E, self.appelle.get(n, set()) | C
        self.ecrit["<asm>"], self.appelle["<asm>"] = set(), {x for x in asm_nomme if x in self.ecrit and x != "_main"}
        self.pointeur.add("<asm>")
        self.tout = {}
        chg = True
        E = {n: set(e) for n, e in self.ecrit.items()}
        P = {n: n in self.pointeur for n in E}
        U = {n: n in self.inconnu for n in E}
        while chg:
            chg = False
            for n, C in self.appelle.items():
                for c in C:
                    if not E[c] <= E[n]:
                        E[n] |= E[c]
                        chg = True
                    if P[c] and not P[n]:
                        P[n] = chg = True
                    if U[c] and not U[n]:
                        U[n] = chg = True
        self.E, self.P, self.U = E, P, U
        isr = {n for n in isr if n in E and n != "_main"}
        self.prises = {p for p in prises if p in E and p != "_main"}
        pile, vu = list(isr), set(isr)
        while pile:
            n = pile.pop()
            suite = set(self.appelle[n])
            if n in self.inconnu:
                suite |= self.prises
            for c in suite - vu:
                vu.add(c)
                pile.append(c)
        self.isr = vu
        for n in vu:
            self.jamais |= self.ecrit[n]
        self.isr_pointeur = any(n in self.pointeur for n in vu)
        if self.isr_pointeur:
            self.jamais |= self.adresse
        for n in getattr(self, "_dma", ()):
            for m, ls in M:
                if m == n:
                    self.jamais |= {x for l in ls if not _DECL.match(l) for x in _NOM.findall(l.split(";")[0])}

    def tue_appel(self, cible, g):
        if cible[:5] == "_C9H_":
            return False
        if cible not in self.E and cible in self.asm:
            cible = "<asm>"
        if cible not in self.E or self.U[cible]:
            return True
        return g in self.E[cible] or self.P[cible] and g in self.adresse

def _recouvre(a, b):
    return a[0] == b[0] and a[1] < b[1] + b[2] and b[1] < a[1] + a[2]

def _prepare(fo, W):
    A = [None] * len(fo.ins)
    ecr = []
    for k, i in enumerate(fo.ins):
        if i.kind == "op":
            if i.mn in ("cal", "calr", "call", "callr"):
                c = i.ops[0].strip() if i.ops else ""
                A[k] = ("appel", c)
                ecr.append(k)
                continue
            b, r = _acces(i)
            A[k] = (b, r)
            t = i.txt.split(";")[0]
            brut = i.barriere or i.mn[:3] in ("ldi", "ldd", "swi", "ldc")
            ptr = brut or any(o.strip().startswith("(") and "XSP" not in o.upper() and not _MEM.match(o.strip())
                              and not re.match(r"\((0x[0-9a-fA-F]+|\d+)(:\w+)?\)$", o.strip()) for o in i.ops) \
                and not (b in ("cp", "bit", "push", "lda") or i.ops and not i.ops[0].strip().startswith("(") and b in ("ld", "add", "sub", "and", "or", "xor", "adc", "sbc", "mul", "muls", "div", "divs"))
            if brut or ptr or any(x[3] != "r" for x in r):
                ecr.append(k)
                A[k] = (b, r, "tout" if brut else "ptr" if ptr else None)
        elif i.kind in ("ext", "cext"):
            A[k] = ("appel", "?")
            ecr.append(k)
    return A, ecr

def _tueurs(g, A, ecr, W):
    T = set()
    for k in ecr:
        a = A[k]
        if a[0] == "appel":
            if W.tue_appel(a[1], g[0]):
                T.add(k)
            continue
        if a[2] == "tout" or a[2] == "ptr" and g[0] in W.adresse or any(x[3] != "r" and _recouvre(g, x) for x in a[1]):
            T.add(k)
    return T

def _forme(i, b, n, r, z):
    ops = [o.strip() for o in i.ops]
    if b == "ld" and n == 1:
        d = ops[0].upper()
        if d not in REG or O._bits(REG[d]) != z:
            return None
        return "\tld\t%s,%s" % (ops[0], r) if d != r else ""
    if b in ("cp", "add", "sub", "and", "or", "xor", "adc", "sbc") and n == 1:
        return "\t%s\t%s,%s" % (b, ops[0], r) if ops[0].upper() in REG and O._bits(REG[ops[0].upper()]) == z else None
    if b == "cp" and n == 0:
        if _NUM.match(ops[1]):
            return "\tcp\t%s,%s" % (r, ops[1]) if z < 4 else None
        return "\tcp\t%s,%s" % (r, ops[1]) if ops[1].upper() in REG and O._bits(REG[ops[1].upper()]) == z else None
    if b == "bit" and n == 1 and z == 1 and _NUM.match(ops[0]):
        return "\tbit\t%s,%s" % (ops[0], r)
    if b in ("mul", "muls", "div", "divs") and n == 1:
        return "\t%s\t%s,%s" % (b, ops[0], r)
    return None

def _essai(fo, A, g, L, tue_g, w, r):
    m, z = REG[r], g[2]
    nat, gen, lit = set(), set(), {}
    for k, (b, rang, s) in L.items():
        i = fo.ins[k]
        if s == "w":
            if i.ops[1].strip().upper() == r:
                nat.add(k)
            continue
        if b == "ld" and i.ops[0].strip().upper() == r:
            nat.add(k)
            lit[k] = ""
            continue
        t = _forme(i, b, rang, r, z)
        if t is None:
            continue
        a, c = O._taille(fo.lines[k]), O._taille(t)
        if a is None or c is None or c >= a:
            continue
        lit[k] = t
        if not fo.lin[k] & m and not O._touche(i, m):
            gen.add(k)
    if not lit or len(nat) + len(gen) < 1 or len(lit) + len(nat - set(lit)) < 2:
        return None
    tr = tueurs(fo, m)
    for _ in range(8):
        E = dispo(fo, gen, tr, tue_g, nat)
        sat = {k for k in lit if k in E}
        charge = gen - E
        inutile = set()
        for p in charge:
            vu, q, ok = set(), [] if p in tr or p in tue_g else list(fo.succ[p]), False
            while q and not ok:
                k = q.pop()
                if k in vu or k not in E:
                    continue
                vu.add(k)
                if k in sat:
                    ok = True
                elif k not in tr and k not in tue_g:
                    q += fo.succ[k]
            if not ok:
                inutile.add(p)
        if not inutile:
            break
        gen -= inutile
    else:
        return None
    if not sat:
        return None
    ed, gain = {}, 0
    for k in sat:
        ed[k] = lit[k]
        b = L[k][0]
        gain += w[k] * ((23 if lit[k] == "" else 17) + (4 if b == "cp" and z == 2 else 0) + (8 if z == 4 else 0))
    for k in charge:
        ed[k] = lit[k]
        gain -= w[k] * _CHARGE[z]
    return (gain, charge, ed) if gain > 0 else None

def passe(ls, ctx, W):
    if os.environ.get("V2_NO_GLOBALES"):
        return ls
    from opt_constantes import _prof
    for _ in range(12):
        try:
            fo = O._Fonction(list(ls), dict(ctx))
        except O._Inconnu:
            return ls
        A, ecr = _prepare(fo, W)
        G = {}
        for k, a in enumerate(A):
            if not a or a[0] == "appel" or len(a[1]) != 1:
                continue
            nom, off, z, s, rang = a[1][0]
            if nom in W.jamais or nom not in W.definie or z not in _NOMS or s == "rw":
                continue
            if s == "w" and (a[0] != "ld" or fo.ins[k].ops[1].strip().upper() not in REG):
                continue
            G.setdefault((nom, off, z), {})[k] = (a[0], rang, s)
        w = _prof(fo)
        essais = []
        for g, L in G.items():
            if len(L) < 2:
                continue
            tue = _tueurs(g, A, ecr, W) - {k for k, x in L.items() if x[2] == "w"}
            tue_w = {k for k, x in L.items() if x[2] == "w"}
            E = dispo(fo, (), (), tue, L)
            if not any(k in E for k, x in L.items() if x[2] == "r"):
                continue
            for j, r in enumerate(_NOMS[g[2]] + (("IX", "IY", "IZ") if g[2] == 2 else ("XIX", "XIY", "XIZ") if g[2] == 4 else ())):
                m = REG[r]
                ix = r[-2:] in ("IX", "IY", "IZ")
                if ix and not any(L[k][0] == "ld" and fo.ins[k].ops[L[k][1] ^ 1].strip().upper() == r for k in L):
                    continue
                t2 = tue | {k for k in tue_w if fo.ins[k].ops[1].strip().upper() != r}
                e = _essai(fo, A, g, L, t2, w, r)
                if e and ix and e[1]:
                    continue
                if e:
                    essais.append((e[0], -j, r, g, e))
        if not essais:
            return ls
        pris, faits, charges, edits = 0, set(), {}, {}
        for _g, _j, r, g, (gain, charge, ed) in sorted(essais, key=lambda x: (x[0], x[1], x[3]), reverse=True):
            if REG[r] & pris or faits & set(ed):
                continue
            pris |= REG[r]
            faits |= set(ed)
            edits.update(ed)
            for k in charge:
                o = next(o.strip() for o in fo.ins[k].ops if _MEM.match(o.strip()))
                charges[k] = "\tld\t%s,%s" % (r, o)
            STAT["globales : chargements"] += len(charge)
            STAT["globales : lectures"] += len(ed) - len(charge)
        out = []
        for k, l in enumerate(ls):
            if k in charges:
                out.append(charges[k])
            l = edits.get(k, l)
            if l != "":
                out.append(l)
        ls = out
    return ls
