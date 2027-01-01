import os
import re
import opt_asm as O
from opt_compteurs import _cases, _XSP

REG, F = O.REG, O.F
STAT = {"cases": 0}
_ORDRE = {1: ("C", "B", "E", "D", "L", "H", "A", "W", "IXL", "IXH", "IYL", "IYH", "IZL", "IZH", "QIXL", "QIXH", "QIYL", "QIYH", "QIZL", "QIZH"),
          2: ("BC", "DE", "HL", "WA", "IX", "IY", "IZ", "QBC", "QDE", "QHL", "QWA", "QIX", "QIY", "QIZ"),
          4: ("XBC", "XDE", "XHL", "XIX", "XIY", "XWA", "XIZ")}
_ADMIS = O._ALU | {"ld", "cp", "inc", "dec", "push", "mul", "muls", "sll", "srl", "sla", "sra", "bit", "set", "res", "extz", "exts"}

def _groupes(acces):
    G = []
    for (b, z), K in sorted({(b, z): None for L in acces.values() for b, z, _ in L}.items(), key=lambda x: (x[0][0], x[0][1] or 0)):
        if z is None:
            G.append([b, 99, b - 3])
            continue
        bas = b - z + 1
        fus = [g for g in G if g[2] <= b and bas <= g[0]]
        G = [g for g in G if g not in fus] + [[max([b] + [g[0] for g in fus]), 0, min([bas] + [g[2] for g in fus])]]
    out = []
    for h, bad, bas in G:
        z = h - bas + 1
        if bad == 99 or z not in (1, 2, 4):
            continue
        K = {k for k, L in acces.items() if any(b2 >= bas and b2 - (z2 or 4) + 1 <= h for b2, z2, _ in L)}
        out.append((h, z, K))
    return out

def _poids(fo):
    n = len(fo.ins)
    p = [0] * n
    for k in range(n):
        for t in fo.succ[k]:
            if t <= k:
                for x in range(t, k + 1):
                    p[x] = min(p[x] + 1, 4)
    return [8 ** x for x in p]

def _reecrit(fo, k, h, z, r, D):
    i = fo.ins[k]
    mn = i.mn
    base = mn[:-1] if mn not in O._SUFFIXABLES and mn[-1:] in ("b", "w") and mn[:-1] in O._SUFFIXABLES else mn
    if base not in _ADMIS:
        return None
    ops, n = list(i.ops), 0
    from opt_module import taille_acces
    for q, o in enumerate(ops):
        m = _XSP.fullmatch(o)
        if not m:
            if "XSP" in o.upper():
                return None
            continue
        b2, z2 = D[k] - int(m.group(1) or "0", 0), taille_acces(i, o)
        if z2 is None or not (b2 <= h and b2 - z2 + 1 >= h - z + 1):
            continue
        dec = h - b2
        if dec % z2:
            return None
        banc = O._banc(REG[r])
        rel = (REG[r] >> (4 * banc))
        prem = (rel & -rel).bit_length() - 1
        nom = O._NOM.get((banc, ((1 << z2) - 1) << (prem + dec)))
        if nom is None:
            return None
        ops[q] = nom
        n += 1
        larg = z2
    if n != 1:
        return None
    if base in ("inc", "dec") and larg != 1 and fo.lout[k] & F:
        return None
    if base in ("sll", "srl", "sla", "sra") and len(ops) == 1:
        ops = ["0x1"] + ops
    c = i.txt.partition(";")
    return "\t" + base + "\t" + ",".join(ops) + ("\t;" + c[2] if c[1] else "")

def _un(ls, fo, D, refus):
    c = _cases(fo, D)
    if c is None:
        return None
    acces, pris = c
    n = len(fo.ins)
    poids = _poids(fo)
    empil = []
    for k, i in enumerate(fo.ins):
        if i.kind == "op" and i.mn.startswith(("push", "pop")):
            if D[k] is None:
                continue
            t = next((D[s] for s in fo.succ[k] if D[s] is not None), None)
            if t is None:
                return None
            empil.append((min(D[k], t) + 1, max(D[k], t)))
    cand = []
    for h, z, K in _groupes(acces):
        bas = h - z + 1
        if bas <= max(pris, 0) or (h, z) in refus or any(a <= h and bas <= b for a, b in empil):
            continue
        cand.append((sum(poids[k] for k in K), h, z, K))
    for _p, h, z, K in sorted(cand, key=lambda x: (-x[0], x[1])):
        refus.add((h, z))
        lit = set()
        for k in K:
            i = fo.ins[k]
            plein = i.mn in ("ld", "ldb", "ldw") and _XSP.fullmatch(i.ops[0]) and not _XSP.search(i.ops[1]) and acces[k][0][:2] == (h, z)
            if not plein:
                lit.add(k)
        lin, lout = [False] * n, [False] * n
        W = list(range(n))
        while W:
            k = W.pop()
            a = any(lin[x] for x in fo.succ[k])
            b = k in lit or (a and k not in K)
            lout[k] = a
            if b and not lin[k]:
                lin[k] = True
                W += fo.pred[k]
        T = [k for k in range(n) if lin[k] or lout[k] or k in K]
        if lin[0] or any(D[k] is None or D[k] < h for k in T):
            continue
        for r in _ORDRE[z]:
            m = REG[r]
            if any((lin[k] and fo.lin[k] & m) or ((lout[k] or k in K) and fo.lout[k] & m)
                   or ((lin[k] or lout[k]) and O._touche(fo.ins[k], m)) or (k in K and O._touche(fo.ins[k], m)) for k in T):
                continue
            ed, g = {}, 0
            for k in K:
                t = _reecrit(fo, k, h, z, r, D)
                a, b = O._taille(ls[k]), O._taille(t) if t else None
                if t is None or a is None or b is None:
                    ed = None
                    break
                ed[k] = t
                g += (a - b + 1) * poids[k]
            if ed is None or g <= 0:
                continue
            STAT["cases"] += 1
            return [ed.get(k, l) for k, l in enumerate(ls)]
    return None

def promouvoir(ls, ctx):
    if os.environ.get("V2_NO_PROMO") or not any("(XSP" in l for l in ls):
        return ls
    from opt_module import profondeurs
    refus = set()
    for _ in range(40):
        try:
            fo = O._Fonction(list(ls), dict(ctx))
        except O._Inconnu:
            return ls
        if any(i.kind in ("ext", "cext") or i.barriere for i in fo.ins):
            return ls
        D = profondeurs(fo)
        r = _un(ls, fo, D, refus) if D is not None else None
        if r is None:
            return ls
        ls = r
    return ls
