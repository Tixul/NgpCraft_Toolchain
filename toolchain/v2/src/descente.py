import copy
import os

from integration import _ecrit, _operandes, _Types, _IMMS
from tac_parser import Branch, Call, CallArg, FuncEnd, Label, OperandKind as K, Quad

_PURS = {"=", "+", "-", "&", "|", "^", "<<", ">>", "~", "UMINUS", "ADDR"}

def garde(nom):
    return nom not in os.environ.get("V2_SANS_GARDE", "").split(",")

def _coupe(nom):
    v = os.environ.get("V2_NO_DESCENTE", "")
    return v == "1" or bool(v) and nom in v.split(",")

def _volatil(T, t, prof=0):
    m = T.mod
    while t is not None and prof < 12:
        if t in m.qualified_types:
            if t not in m.const_types:
                return True
            t = m.qualified_types[t]
        elif t in m.typedefs:
            t = m.typedefs[t]
        elif t in m.ptr_types:
            t = m.ptr_types[t]
        elif t in m.array_types:
            a = m.array_types[t]
            t = a if isinstance(a, int) else a[0] if isinstance(a, (tuple, list)) else getattr(a, "base", getattr(a, "elem", None))
            if t is None:
                return True
        else:
            return False
        prof += 1
    return t is not None

def _nu(o):
    return o.raw.lstrip("*")

def _lus(it):
    w = _ecrit(it)
    out = set()
    if isinstance(it, Quad):
        ecrase = it.op == "=" or not (it.op.endswith("=") and w is it.a1)
        for o in (it.a1, it.a2, it.re):
            if o is None or o.kind in _IMMS:
                continue
            if o is w and ecrase and o.kind != K.DEREF:
                continue
            if o is it.re and o is not w and it.op != "ADDR":
                continue
            out.add(_nu(o))
        return out
    for o in _operandes(it):
        if not (o is w and o.kind != K.DEREF):
            out.add(_nu(o))
    return out

def _vivantes(corps, noms):
    n = len(corps)
    ou = {it.target: i for i, it in enumerate(corps) if isinstance(it, Label)}
    vin = [frozenset()] * (n + 1)
    lus = [frozenset(_lus(it) & noms) for it in corps]
    tue = []
    for it in corps:
        w = _ecrit(it)
        tue.append(w.raw if w is not None and w.kind != K.DEREF and w.raw in noms else None)
    change = True
    while change:
        change = False
        for i in range(n - 1, -1, -1):
            it = corps[i]
            if isinstance(it, FuncEnd):
                s = frozenset()
            elif isinstance(it, Branch):
                if it.target not in ou:
                    return None
                s = vin[ou[it.target]]
                if it.kind != "jmp":
                    s = s | vin[i + 1]
            else:
                s = vin[i + 1]
            if tue[i] is not None:
                s = s - {tue[i]}
            s = s | lus[i]
            if s != vin[i]:
                vin[i] = s
                change = True
    return vin

def descendre(fn, mod):
    if _coupe(fn.name) or fn.is_interrupt or fn.static_consts or not any(isinstance(it, Branch) and it.kind != "jmp" for it in fn.body):
        return None
    if not all(isinstance(it, (Quad, Branch, Label, Call, CallArg, FuncEnd)) for it in fn.body):
        return None
    T = getattr(mod, "_types_descente", None) or _Types(mod)
    mod._types_descente = T
    adresses = {it.a1.raw for it in fn.body if isinstance(it, Quad) and it.op == "ADDR"}
    noms = frozenset("I%d" % l.index for l in fn.locals if T.scalaire(l.type_) is not None and "I%d" % l.index not in adresses
                     and not _volatil(T, l.type_))
    if not noms:
        return None
    vises = {it.target for it in fn.body if isinstance(it, Branch)}
    corps = [it for it in fn.body if not (isinstance(it, Label) and it.target not in vises)]
    nb = 0
    while nb < 300:
        c2 = _un_pas(corps, fn, T, noms, adresses)
        if c2 is None:
            break
        corps, nb = c2, nb + 1
    if not nb:
        return None
    f2 = copy.copy(fn)
    f2.body = corps
    return f2

def _un_pas(corps, fn, T, noms, adresses):
    vin = _vivantes(corps, noms)
    if vin is None:
        return None
    entrees, defs, usages = {}, {}, {}
    for i, it in enumerate(corps):
        if isinstance(it, Branch):
            entrees[it.target] = entrees.get(it.target, 0) + 1
        w = _ecrit(it)
        if w is not None and w.kind == K.TEMP:
            defs.setdefault(w.raw, []).append(i)
        for x in _lus(it):
            usages.setdefault(x, []).append(i)
    ou = {it.target: i for i, it in enumerate(corps) if isinstance(it, Label)}
    for b in range(len(corps) - 1, 0, -1):
        br = corps[b]
        if not isinstance(br, Branch) or br.kind == "jmp" or br.target not in ou:
            continue
        i = b - 1
        while i >= 0 and not isinstance(corps[i], (Label, Branch, FuncEnd)):
            it = corps[i]
            if isinstance(it, Quad) and it.op == "=" and it.a1.kind == K.LOCAL and it.a1.raw in noms:
                x = it.a1.raw
                sur_saut, sur_chute = x in vin[ou[br.target]], x in vin[b + 1]
                if sur_saut and sur_chute and not garde("descente.vivante"):
                    sur_saut = False
                if sur_saut != sur_chute:
                    dest = ou[br.target] if sur_saut else b
                    seule = (entrees[br.target] == 1 and dest > 0 and (isinstance(corps[dest - 1], FuncEnd) or
                             isinstance(corps[dest - 1], Branch) and corps[dest - 1].kind == "jmp")) if sur_saut \
                        else not isinstance(corps[b + 1], Label)
                    ch = _chaine(corps, i, b, fn, T, x, defs, usages, adresses) if seule else None
                    if ch is not None:
                        bouge = [corps[k] for k in ch]
                        pris = set(ch)
                        out = []
                        for k, z in enumerate(corps):
                            if k not in pris:
                                out.append(z)
                            if k == dest:
                                out += bouge
                        return out
            i -= 1
    return None

def _chaine(corps, i, b, fn, T, x, defs, usages, adresses):
    ch, lit, sources = [i], False, set()
    pile = [corps[i]]
    debut = i
    while pile:
        it = pile.pop()
        if it.op not in _PURS or it.op == "=" and it.re is not None and it.re.kind == K.TEMP and it.re.raw != it.a1.raw \
                and usages.get(it.re.raw) and it.re.raw != (it.a2.raw if it.a2 is not None else ""):
            return None
        ops = [it.a1] if it.op == "ADDR" else [o for o in ((it.a2,) if it.op == "=" else (it.a1, it.a2)) if o is not None]
        for o in ops:
            if o.kind in _IMMS:
                continue
            if it.op == "ADDR":
                if o.kind != K.SYMBOL and o.kind not in (K.LOCAL, K.PARAM):
                    return None
                continue
            c = o
            while c.kind == K.DEREF and c.base is not None:
                c = c.base
            if c.kind not in (K.TEMP, K.LOCAL, K.PARAM, K.SYMBOL) or o.kind == K.DEREF and o.raw.startswith("**"):
                return None
            t = T.de(fn, c)
            if t is None or T.scalaire(t) is None or _volatil(T, t):
                return None
            if o.kind == K.DEREF or c.kind == K.SYMBOL or c.raw in adresses:
                lit = True
            n = c.raw
            if c.kind == K.TEMP:
                d = defs.get(n, [])
                if len(d) != 1 or not usages.get(n):
                    return None
                if len(usages[n]) != 1 or d[0] >= i:
                    return None
                if any(isinstance(corps[k], (Label, Branch, FuncEnd)) for k in range(d[0], i)):
                    return None
                if not isinstance(corps[d[0]], Quad) or corps[d[0]].op != "ADDR" and corps[d[0]].op not in _PURS:
                    return None
                ch.append(d[0])
                pile.append(corps[d[0]])
                debut = min(debut, d[0])
            else:
                sources.add(n)
    pris = set(ch)
    for k in range(debut, b + 1):
        if k in pris:
            continue
        it = corps[k]
        w = _ecrit(it)
        if isinstance(it, Call) and lit and garde("descente.appel"):
            return None
        if k > i and x in _lus(it) or w is not None and w.raw == x:
            return None
        if w is not None and w.kind != K.DEREF and w.raw in sources and garde("descente.source"):
            return None
        if lit and garde("descente.memoire") and w is not None and (w.kind in (K.DEREF, K.SYMBOL) or w.raw in adresses or w.kind not in (K.TEMP, K.LOCAL, K.PARAM, K.RETREG)):
            return None
        if isinstance(it, Call) and any(s.startswith("@") for s in sources):
            return None
    return sorted(ch)
