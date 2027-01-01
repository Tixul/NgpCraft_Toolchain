import os
import re
import opt_asm as O
from opt_compteurs import _cases

REG, F, TR = O.REG, O.F, O.TOUS_REGS
STAT = {"forme1": 0, "forme2": 0}
_PUR = {"ld", "lda", "extz", "exts", "mul", "muls", "neg", "cpl", "inc", "dec", "sll", "srl", "sla", "sra", "add", "sub", "and", "or", "xor"}
_NUM = re.compile(r"-?(0x[0-9a-fA-F]+|\d+)$")

def cout(i):
    if i.kind in ("label", "vide"):
        return 0
    t = O._taille(i.txt) or 4
    c = 4 + 2 * max(0, t - 2)
    if any(o.startswith("(") for o in i.ops):
        c += 4
    if i.mn in ("mul", "muls"):
        c += 14 if len(i.ops[0]) < 3 else 22
    elif i.mn in ("div", "divs"):
        c += 30
    elif i.mn in ("sll", "srl", "sla", "sra") and len(i.ops) == 2 and _NUM.match(i.ops[0]):
        c += 2 * int(i.ops[0], 0)
    elif i.kind == "op" and i.mn in ("cal", "calr"):
        c += 8
    return c

def boucles(fo):
    fin = {}
    for e in range(len(fo.ins)):
        for h in fo.succ[e]:
            if h <= e:
                fin[h] = max(e, fin.get(h, 0))
    out = []
    for h, e in fin.items():
        if h == 0 or fo.ins[h].kind != "label":
            continue
        ok = True
        for k in range(h, e + 1):
            for q in fo.pred[k]:
                if not h <= q <= e and (k != h or q != h - 1 or fo.ins[q].kind not in ("op", "label", "vide")):
                    ok = False
        if ok and h - 1 in fo.pred[h] and not any(fo.ins[k].barriere for k in range(h, e + 1)):
            out.append((h, e))
    return sorted(out, key=lambda x: x[1] - x[0])

def _contourne(fo, h, e, K):
    vus, pile = set(), [h]
    while pile:
        k = pile.pop()
        if k in vus or k in K or not h <= k <= e:
            continue
        vus.add(k)
        if h in fo.succ[k]:
            return True
        pile += fo.succ[k]
    return False

def _pur(fo, k, cs, region):
    i = fo.ins[k]
    if i.kind != "op" or i.mn not in _PUR or i.barriere or not i.toks or i.reads & F:
        return None
    if (i.wmust | i.wmay) & F & fo.lout[k]:
        return None
    d = O._reg_de(i.ops[-1] if len(i.ops) == 1 or i.mn in ("inc", "dec", "sll", "srl", "sla", "sra") else i.ops[0])
    if d is None or (i.wmust & TR) & ~d or i.wmay & TR:
        return None
    if i.mn in ("sll", "srl", "sla", "sra") and len(i.ops) == 2 and not _NUM.match(i.ops[0]):
        return None
    if "XSP" in i.txt.split(";")[0].upper():
        if i.mn != "ld" or cs is None or k not in cs[0] or len(cs[0][k]) != 1:
            return None
        b, z, _t = cs[0][k][0]
        if z is None or b - z + 1 <= max(cs[1], 0) and any(x.kind == "op" and x.mn == "lda" and "XSP" in x.ops[1].upper() and x.ops[0].upper() != "XSP" for x in fo.ins):
            return None
        for q, V in cs[0].items():
            if q in region and q != k and any(b2 - (z2 or 4) + 1 <= b and b - z + 1 <= b2 for b2, z2, _ in V):
                x = fo.ins[q]
                if not (x.mn in ("ld", "cp") and not x.ops[0].startswith("(")) and x.mn not in ("push", "pushw", "cp", "cpb", "cpw", "bit"):
                    return None
        for q in region:
            if fo.ins[q].kind == "op" and fo.ins[q].mn.startswith(("push", "pop")):
                return None
    elif any(o.startswith("(") for o in i.ops):
        return None
    return i.reads & TR, i.wmust & TR

def _forme1(fo, h, e, cs):
    region = range(h, e + 1)
    ecrit = {}
    for k in region:
        w = (fo.ins[k].wmust | fo.ins[k].wmay) & TR
        if w:
            ecrit[k] = w
    tout = 0
    for w in ecrit.values():
        tout |= w
    vus = set()
    for k in region:
        t = fo.lines[k].split(";")[0].strip()
        if t in vus or k not in ecrit:
            continue
        p = _pur(fo, k, cs, region)
        if p is None or p[0] & tout or not p[1] or p[1] & fo.lin[h]:
            continue
        U = p[1]
        K = [q for q, w in ecrit.items() if w & U]
        if any(fo.lines[q].split(";")[0].strip() != t for q in K):
            continue
        vus.add(t)
        if any(_pur(fo, q, cs, region) is None for q in K) or (fo.ins[k].wmust | fo.ins[k].wmay) & F & fo.lin[h]:
            continue
        if _contourne(fo, h, e, set(K)):
            continue
        return [l for q, l in enumerate(fo.lines) if q < h] + ["\t" + t] + [l for q, l in enumerate(fo.lines) if q >= h and q not in K]
    return None

def _chaines(fo, h, e, cs):
    region = range(h, e + 1)
    tout = 0
    for k in region:
        tout |= (fo.ins[k].wmust | fo.ins[k].wmay) & TR
    base = {u: frozenset() for u in range(28) if not tout >> u & 1}
    st, out = dict(base), []
    for k in region:
        i = fo.ins[k]
        if i.kind == "label":
            st = dict(base)
            continue
        if i.kind == "vide":
            continue
        w = (i.wmust | i.wmay) & TR
        p = _pur(fo, k, cs, region)
        if p is not None and all(u in st for u in O._unites(p[0])):
            s = frozenset([k]).union(*[st[u] for u in O._unites(p[0])])
            d = O._reg_de(i.ops[-1] if len(i.ops) == 1 or i.mn in ("inc", "dec", "sll", "srl", "sla", "sra") else i.ops[0])
            for u in O._unites(p[1]):
                st[u] = s
            if all(u in st for u in O._unites(d)):
                s = s.union(*[st[u] for u in O._unites(d)])
                out.append((k, d, sorted(s)))
        else:
            for u in O._unites(w):
                st.pop(u, None)
    return out[::-1]

def _forme2(fo, h, e, cs, refus, nettoie, poids):
    region = range(h, e + 1)
    pris = fo.lin[h]
    for k in region:
        pris |= (O._touche(fo.ins[k], TR) | fo.lin[k] | fo.lout[k]) & TR
    for k, d, S in _chaines(fo, h, e, cs):
        cle = tuple(fo.lines[x].split(";")[0].strip() for x in S)
        if cle in refus or sum(cout(fo.ins[x]) for x in S) < 8 or _contourne(fo, h, e, {k}):
            continue
        bas = O._banc(d)
        rel = d >> (4 * bas)
        if any((O._reg_de(o) or 0) and O._banc(O._reg_de(o)) != bas for x in S for o in [fo.ins[x].ops[-1] if len(fo.ins[x].ops) == 1 or fo.ins[x].mn in ("inc", "dec", "sll", "srl", "sla", "sra") else fo.ins[x].ops[0]]):
            continue
        lu = 0
        for x in S:
            lu |= fo.ins[x].reads & TR
        essais = []
        nom = O._NOM[(bas, rel)]
        mort = 0
        for x in S:
            mort |= fo.ins[x].wmust & TR
        for r, m in REG.items():
            if O._bits(m) != O._bits(d) or m & pris or m & (15 << (4 * bas)):
                continue
            if (m >> (4 * O._banc(m))) != rel and O._bits(d) == 4:
                continue
            essais.append((len(r), r, m))
        existe = lambda a, b: O._taille("\tld\t%s,%s" % (a, b)) is not None
        essais = sorted(x for x in essais if existe(nom, x[1]) and existe(x[1], nom))
        propre = not (lu & (15 << (4 * bas)) | d) & ~mort
        directs = [b for b in range(7) if propre and b != bas and not (15 << (4 * b)) & pris]
        pre = None
        for b in directs:
            pre = [O._renommer_banc(fo.ins[x], bas, b) for x in S]
            r = O._NOM[(b, rel)]
            if any(O._taille(x) is None for x in pre) or not existe(nom, r):
                pre = None
                continue
            break
        if pre is None:
            if mort & fo.lin[h] or not essais:
                refus.add(cle)
                continue
            r = essais[0][1]
            pre = ["\t" + fo.lines[x].split(";")[0].strip() for x in S] + ["\tld\t%s,%s" % (r, nom)]
        if any(O._taille(x) is None for x in pre) or fo.lin[h] & F:
            refus.add(cle)
            continue
        refus.add(cle)
        neuf = fo.lines[:h] + pre + fo.lines[h:k + 1] + ["\tld\t%s,%s" % (nom, r)] + fo.lines[k + 1:]
        neuf = nettoie(neuf)
        if poids(neuf) < poids(fo.lines):
            STAT["forme2"] += 1
            return neuf
    return None

def _poids(ctx):
    def p(ls):
        fo = O._Fonction(list(ls), dict(ctx))
        n = len(fo.ins)
        w = [0] * n
        B = {}
        for k in range(n):
            for t in fo.succ[k]:
                if t <= k:
                    B[t] = max(k, B.get(t, 0))
        for h, e in B.items():
            for x in range(h, e + 1):
                w[x] += 1
        return sum(cout(i) * 6 ** min(w[k], 5) for k, i in enumerate(fo.ins))
    return p

def sortir(ls, ctx, nettoie):
    if os.environ.get("V2_NO_INVARIANTS_ASM"):
        return ls
    from opt_module import profondeurs
    refus, n1, n2 = {}, not os.environ.get("V2_NO_INVARIANTS_ASM_1"), not os.environ.get("V2_NO_INVARIANTS_ASM_2")
    poids = _poids(ctx)
    for _ in range(60):
        try:
            fo = O._Fonction(list(ls), dict(ctx))
        except O._Inconnu:
            return ls
        B = boucles(fo)
        if not B:
            return ls
        D = None if any(i.kind in ("ext", "cext") for i in fo.ins) else profondeurs(fo)
        cs = _cases(fo, D) if D is not None else None
        r = None
        for h, e in B:
            if n1:
                r = _forme1(fo, h, e, cs)
                if r is not None:
                    STAT["forme1"] += 1
                    break
            if n2:
                r = _forme2(fo, h, e, cs, refus.setdefault(fo.ins[h].label, set()), nettoie, poids)
                if r is not None:
                    break
        if r is None:
            return ls
        ls = r
    return ls
