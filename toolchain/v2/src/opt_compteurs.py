import os
import re
import opt_asm as O

REG, F = O.REG, O.F
STAT = {"reg": 0, "pile": 0}
_NUM = r"(?:0x[0-9a-fA-F]+|\d+)"
_XSP = re.compile(r"\(XSP(?:\+(" + _NUM + r"))?\)", re.I)

def _cases(fo, D):
    from opt_module import taille_acces
    acces, pris = {}, 0
    for k, i in enumerate(fo.ins):
        if i.kind != "op":
            continue
        t = i.txt.split(";")[0]
        if "XSP" not in t.upper():
            continue
        if D[k] is None or i.barriere:
            return None
        if re.match(r"\s*(?:(?:inc|dec)\s+" + _NUM + r",XSP|lda\s+XSP,XSP[+-]" + _NUM + r")\s*$", t, re.I):
            continue
        m = re.fullmatch(r"\s*lda\s+X\w\w,XSP(?:\+(" + _NUM + r"))?\s*", t, re.I)
        if m:
            pris = max(pris, D[k] - int(m.group(1) or "0", 0))
            continue
        if "XSP" in _XSP.sub("", t).upper():
            return None
        acces[k] = [(D[k] - int(m.group(1) or "0", 0), taille_acces(i, m.group(0)), m.group(0)) for m in _XSP.finditer(t)]
    return acces, pris

def _toile(fo, k0, touche, tue, vit_avant, vit_apres):
    T, defs, pile = set(), set(), [k0]
    while pile:
        k = pile.pop()
        if k in T:
            continue
        T.add(k)
        for q in fo.pred[k]:
            if not vit_avant(k):
                break
            if tue(q):
                defs.add(q)
                pile += [s for s in fo.succ[q] if vit_avant(s)]
            elif q not in T:
                pile.append(q)
        if vit_apres(k):
            pile += [s for s in fo.succ[k] if s not in T and vit_avant(s)]
    return T, defs

def _un(ls, fo, D, cases):
    n = len(fo.ins)
    for k1, c in enumerate(fo.ins):
        if c.kind != "op" or c.mn not in ("cp", "cpb", "cpw") or len(c.ops) != 2 or not re.fullmatch(_NUM, c.ops[1]) or k1 + 1 >= n:
            continue
        s = k1 + 1
        while s < n and fo.ins[s].kind == "vide":
            s += 1
        if s >= n:
            continue
        j = fo.ins[s]
        if j.kind != "cjump" or j.mn == "djnz" or j.ops[0].lower() not in ("ult", "c", "ne", "nz", "lt") or any(fo.lin[x] & F for x in fo.succ[s]):
            continue
        N, o = int(c.ops[1], 0), c.ops[0]
        r = O._reg_de(o)
        if r is not None:
            if O._bits(r) > 2:
                continue
            larg = O._bits(r)
            touche = lambda k: O._touche(fo.ins[k], r) if fo.ins[k].kind not in ("label", "vide") else 0
            tue = lambda k: (fo.ins[k].wmust & r) == r and not fo.ins[k].reads & r
            vav, vap = (lambda k: fo.lin[k] & r), (lambda k: fo.lout[k] & r)
            bas = o.upper() if larg == 1 else O._NOM[(O._banc(r), (r >> (4 * O._banc(r))) & -(r >> (4 * O._banc(r))))]
        else:
            if cases is None or not _XSP.fullmatch(o):
                continue
            acces, pris = cases
            larg = 1 if c.mn == "cpb" else 2 if c.mn == "cpw" else 0
            if not larg or k1 not in acces:
                continue
            case = acces[k1][0][0]
            if case - larg + 1 <= max(pris, 0):
                continue
            occ = range(case - larg + 1, case + 1)
            ko = False
            tch = {}
            for k, L in acces.items():
                for (b, w, _t) in L:
                    if w is None:
                        ko = True
                    elif b - w + 1 <= case and b > case - larg:
                        tch[k] = "tout" if (b, w) == (case, larg) and len(L) == 1 else "partiel"
            if ko or "partiel" in tch.values():
                continue
            lit = {k for k in tch if not (fo.ins[k].mn in ("ld", "ldb", "ldw") and fo.ins[k].ops[0].startswith("("))}
            lin, lout = [False] * n, [False] * n
            W = list(range(n))
            while W:
                k = W.pop()
                a = any(lin[x] for x in fo.succ[k])
                b = k in lit or (a and k not in tch)
                lout[k] = a
                if b and not lin[k]:
                    lin[k] = True
                    W += fo.pred[k]
            touche = lambda k: k in tch
            tue = lambda k: k in tch and k not in lit
            vav, vap = (lambda k: lin[k]), (lambda k: lout[k])
            bas = None
        suite = [x for x in fo.succ[s] if x != fo.labels[j.cible]]
        if len(suite) != 1 or vav(suite[0]):
            continue
        T, defs = _toile(fo, k1, touche, tue, vav, vap)
        if r is None and any(D[k] is None or D[k] < case for k in T):
            continue
        tt = [k for k in T if touche(k) and k != k1]
        if len(tt) != 1:
            continue
        k0 = tt[0]
        i = fo.ins[k0]
        if i.kind != "op" or i.mn not in ("inc", "incb", "incw") or len(i.ops) != 2 or i.ops[0] not in ("0x1", "1"):
            continue
        z = k0 + 1
        while z < k1 and fo.ins[z].kind in ("op", "vide") and not fo.ins[z].barriere:
            z += 1
        if z != k1:
            continue
        ed, ok = {}, bool(defs)
        for d in defs:
            x = fo.ins[d]
            if x.kind != "op" or x.mn not in ("ld", "ldb", "ldw") or len(x.ops) != 2 or not re.fullmatch(_NUM, x.ops[1]):
                ok = False
                break
            v = int(x.ops[1], 0)
            if r is not None and O._reg_de(x.ops[0]) != r or not 0 <= v < N or N - v > 255 or N > 0x7F and j.ops[0].lower() == "lt":
                ok = False
                break
            ed[d] = "\tld\t%s,0x%x" % (bas, N - v) if r is not None else "\tldb\t%s,0x%x" % (x.ops[0], N - v)
        if not ok:
            continue
        ed[k0] = None
        ed[k1] = "\tdec\t0x1,%s" % bas if r is not None else "\tdecb\t0x1,%s" % o
        ed[s] = "\t%s\tne,%s" % (j.mn, j.ops[1])
        a = sum(O._taille(ls[k]) or 99 for k in ed)
        t = [O._taille(x) for x in ed.values() if x]
        if None in t or sum(t) >= a:
            continue
        STAT["reg" if r is not None else "pile"] += 1
        return [ed.get(k, l) for k, l in enumerate(ls) if ed.get(k, l) is not None]
    return None

def compteurs(ls, ctx):
    if os.environ.get("V2_NO_COMPTEURS") or not any("\tinc" in l for l in ls):
        return ls
    from opt_module import profondeurs
    for _ in range(60):
        try:
            fo = O._Fonction(list(ls), dict(ctx))
        except O._Inconnu:
            return ls
        D = None if any(i.kind in ("ext", "cext") for i in fo.ins) else profondeurs(fo)
        r = _un(ls, fo, D, _cases(fo, D) if D is not None else None)
        if r is None:
            return ls
        ls = r
    return ls
