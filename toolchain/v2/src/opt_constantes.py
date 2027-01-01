import os
import re
import opt_asm as O

REG = O.REG
STAT = {"chargements": 0, "tests": 0}
_NUM = re.compile(r"(0x[0-9a-fA-F]+|\d+)$")
_OPS = {"cp", "ld", "add", "sub", "and", "or", "xor"}
_R8 = ("C", "B", "E", "D", "L", "H", "A", "W")
_R16 = ("BC", "DE", "HL", "WA")
_GAIN = {("cp", 1): 6, ("cp", 2): 12, ("ld", 1): 4, ("ld", 2): 10}
_CHARGE = {1: 6, 2: 8}

def _tests(fo):
    T = {}
    for k, i in enumerate(fo.ins):
        if i.kind != "op" or i.barriere or len(i.ops) != 2 or i.mn[-1:] not in ("b", "w") or i.mn[:-1] not in _OPS:
            continue
        m = _NUM.match(i.ops[1])
        if not i.ops[0].startswith("(") or not m or "+:" in i.ops[0] or "(-X" in i.ops[0].upper() or "+)" in i.ops[0]:
            continue
        z = 1 if i.mn[-1] == "b" else 2
        T[k] = (i.mn[:-1], z, int(i.ops[1], 0) & (0xFF if z == 1 else 0xFFFF), i.ops[0])
    return T

def _prof(fo):
    n, B = len(fo.ins), {}
    w = [0] * n
    for k in range(n):
        for t in fo.succ[k]:
            if t <= k:
                B[t] = max(k, B.get(t, 0))
    for h, e in B.items():
        for x in range(h, e + 1):
            w[x] += 1
    return [6 ** min(x, 4) for x in w]

def tueurs(fo, m):
    c = fo.__dict__.setdefault("_tueurs", {})
    if m not in c:
        c[m] = {k for k, i in enumerate(fo.ins) if (i.wmust | i.wmay) & m}
    return c[m]

def dispo(fo, gen, tr, tg=(), nat=()):
    succ, pred = fo.succ, fo.pred
    R, P = set(), [t for k in gen if k not in tr and k not in tg for t in succ[k]] + [t for k in nat for t in succ[k]]
    while P:
        k = P.pop()
        if k not in R:
            R.add(k)
            if k not in tr and k not in tg:
                P += succ[k]
    W = [k for k in R if not k or any(p not in nat and (p in tr or p in tg or p not in R and p not in gen) for p in pred[k])]
    R.difference_update(W)
    while W:
        k = W.pop()
        if k in nat or k in gen or k in tr or k in tg:
            continue
        for t in succ[k]:
            if t in R:
                R.discard(t)
                W.append(t)
    return R

def _essai(fo, T, w, r, c, D):
    m, z = REG[r], O._bits(REG[r])
    vis = {}
    for k, (op, zt, v, mem) in T.items():
        if zt == z and v == c:
            vis[k] = r
        elif z == 2 and zt == 1:
            for part, val in ((O._NOM[(O._banc(m), (m >> (4 * O._banc(m))) & 1)], c & 0xFF), (O._NOM[(O._banc(m), (m >> (4 * O._banc(m))) & 2)], c >> 8)):
                if v == val:
                    vis[k] = part
                    break
    if len(vis) < 2:
        return None
    tue = tueurs(fo, m)
    gen = {k for k in vis if not fo.lin[k] & m and not O._touche(fo.ins[k], m)}
    if len(gen) < 2:
        return None
    for _ in range(6):
        E = dispo(fo, gen, tue)
        charge = gen - E
        sat = gen & E
        inutile = set()
        for p in charge:
            vu, pile, ok = set(), [] if p in tue else list(fo.succ[p]), False
            while pile and not ok:
                k = pile.pop()
                if k in vu or k not in E:
                    continue
                vu.add(k)
                if k in sat:
                    ok = True
                elif k not in tue:
                    pile += fo.succ[k]
            if not ok:
                inutile.add(p)
        if not inutile:
            break
        gen -= inutile
    else:
        return None
    if not sat:
        return None
    g = 0
    oct_ = 0
    ed = {}
    for k in sat | charge:
        op, zt, v, mem = T[k]
        t = "\t%s\t%s,%s" % (op, mem, vis[k])
        a, b = O._taille(fo.lines[k]), O._taille(t)
        if a is None or b is None or b >= a:
            return None
        ed[k] = t
        oct_ += a - b
        g += w[k] * _GAIN.get((op, zt), _GAIN[("ld", zt)])
    for k in charge:
        g -= w[k] * _CHARGE[z]
        oct_ -= z + 1
    return (g, oct_, charge, ed) if g > 0 and oct_ >= -4 else None

def passe(ls, ctx):
    if os.environ.get("V2_NO_CONSTANTES"):
        return ls
    for _ in range(12):
        try:
            fo = O._Fonction(list(ls), dict(ctx))
        except O._Inconnu:
            return ls
        T = _tests(fo)
        if len(T) < 2:
            return ls
        C = {}
        for op, z, v, _m in T.values():
            C[(z, v)] = C.get((z, v), 0) + 1
        w = _prof(fo)
        essais = []
        val8 = [v for (z, v), n in C.items() if z == 1 and n + C.get((2, v), 0) >= 2]
        val16 = [v for (z, v), n in C.items() if z == 2 and n + C.get((1, v & 0xFF), 0) >= 2]
        for noms, vals in ((_R8, val8), (_R16, val16)):
            for c in vals:
                for j, r in enumerate(noms):
                    e = _essai(fo, T, w, r, c, None)
                    if e:
                        essais.append((e[0], e[1], -j, r, c, e))
        if not essais:
            return ls
        pris, faits, charges, edits = 0, set(), {}, {}
        for _g, _o, _j, r, c, (g, o, charge, ed) in sorted(essais, key=lambda x: x[:3], reverse=True):
            if REG[r] & pris or faits & set(ed):
                continue
            pris |= REG[r]
            faits |= set(ed)
            edits.update(ed)
            for k in charge:
                charges[k] = "\tld\t%s,0x%x" % (r, c)
            STAT["chargements"] += len(charge)
            STAT["tests"] += len(ed)
        out = []
        for k, l in enumerate(ls):
            if k in charges:
                out.append(charges[k])
            out.append(edits.get(k, l))
        ls = out
    return ls
