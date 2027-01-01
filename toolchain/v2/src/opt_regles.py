import re
import opt_asm as O

REG = O.REG
F = O.F
STAT = {}
_NUM = r"(?:0x[0-9a-fA-F]+|\d+)"
_ZERO = re.compile(r"0x0+$|0$")

def _avance(fo, k):
    j = k + 1
    while j < len(fo.ins):
        i = fo.ins[j]
        if i.kind == "vide":
            j += 1
            continue
        if i.kind != "op" or i.barriere or i.mn in ("cal", "calr"):
            return
        yield j
        j += 1

def _lecteurs_eq_ne(fo, k):
    vu, pile = set(), list(fo.succ[k])
    if not pile:
        return False
    while pile:
        p = pile.pop()
        if p in vu or not fo.lin[p] & F:
            continue
        vu.add(p)
        i = fo.ins[p]
        if i.reads & F:
            if i.barriere or i.mn not in ("j", "jr", "jrl", "jp", "ret", "scc", "cal", "calr") \
                    or not i.ops or i.ops[0].lower() not in ("eq", "ne", "z", "nz"):
                return False
        if i.kind == "ext":
            return False
        if not i.wmust & F:
            pile.extend(fo.succ[p])
    return True

def _cp0(fo, k):
    c = fo.ins[k]
    if c.kind != "op" or c.mn != "cp" or len(c.ops) != 2 or not _ZERO.match(c.ops[1]):
        return None
    r = O._reg_de(c.ops[0])
    if r is None:
        return None
    j = k - 1
    while j >= 0:
        i = fo.ins[j]
        if i.kind == "vide":
            j -= 1
            continue
        if i.kind != "op" or i.barriere or i.mn in ("cal", "calr"):
            return None
        if (i.wmust | i.wmay) & (r | F):
            break
        j -= 1
    else:
        return None
    n, o = i.mn, i.ops
    if not o:
        return None
    if n in ("and", "or", "xor", "add", "sub", "adc", "sbc"):
        ok = len(o) == 2 and O._reg_de(o[0]) == r
    elif n in ("inc", "dec"):
        ok = O._reg_de(o[-1]) == r and O._bits(r) == 1
    elif n in ("sll", "srl", "sla", "sra"):
        ok = O._reg_de(o[-1]) == r and (len(o) == 1 or re.fullmatch(_NUM, o[0]) is not None)
    elif n == "neg":
        ok = O._reg_de(o[0]) == r and O._bits(r) <= 2
    else:
        ok = False
    if not ok or not _lecteurs_eq_ne(fo, k):
        return None
    return {k: []}, range(j, k + 1)

def _taille(ls):
    t = 0
    for l in ls:
        x = O._taille(l)
        if x is None:
            return None
        t += x
    return t

def _bon(fo, ed):
    a, b = _taille([fo.lines[k] for k in ed]), _taille([l for v in ed.values() for l in v])
    return a is not None and b is not None and b < a

def _lda(fo, k):
    i = fo.ins[k]
    if i.kind == "op" and i.mn == "inc" and len(i.ops) == 2 and i.ops[1].upper() in REG and i.ops[1].upper().startswith("X"):
        return i.ops[1].upper(), REG[i.ops[1].upper()], i.ops[1].upper() + "+" + i.ops[0]
    if i.kind != "op" or i.mn != "lda" or i.classe != "ok" or len(i.ops) != 2:
        return None
    b = i.ops[0].upper()
    if b not in REG or not b.startswith("X"):
        return None
    return b, REG[b], i.ops[1]

def _index(fo, k):
    d = _lda(fo, k)
    if d is None:
        return None
    b, mb, src = d
    m = re.fullmatch(r"(X\w\w)\+(WA|BC|DE|HL|IX|IY|IZ)", src, re.I)
    if not m or m.group(1).upper() not in REG:
        return None
    lus = REG[m.group(1).upper()] | REG[m.group(2).upper()]
    for j in _avance(fo, k):
        i = fo.ins[j]
        if i.reads & mb:
            t = [z for z, o in enumerate(i.ops) if re.fullmatch(r"\(" + b + r"\)", o, re.I)]
            if len(t) != 1 or i.classe != "ok":
                return None
            autres = [o for z, o in enumerate(i.ops) if z != t[0]]
            if any(O._reg_de(o) is not None and O._reg_de(o) & mb and not (i.mn == "ld" and z == 0)
                   for z, o in enumerate(i.ops) if z != t[0]) or any("(" in o for o in autres):
                return None
            if fo.lout[j] & mb & ~i.wmust:
                return None
            ops = list(i.ops)
            ops[t[0]] = "(" + src + ")"
            ed = {k: [], j: ["\t" + i.mn + "\t" + ",".join(ops)]}
            return (ed, range(k, j + 1)) if _bon(fo, ed) else None
        if (i.wmust | i.wmay) & (mb | lus):
            return None
    return None

def _sym(o, plus):
    m = re.fullmatch(r"(?:\(\s*(_\w+)\s*\+\s*(" + _NUM + r")\s*\)|(_\w+)):16", o)
    if not m:
        return None
    v = int(m.group(2) or "0", 0) + plus
    return "(%s+0x%x):16" % (m.group(1) or m.group(3), v) if 0 < v < 0x1000 else None

def _deplace(fo, k):
    d = _lda(fo, k)
    if d is None:
        return None
    b, mb, src = d
    m = re.fullmatch(r"(X\w\w)\+(" + _NUM + ")", src, re.I)
    if not m or m.group(1).upper() not in REG and m.group(1).upper() != "XSP":
        return None
    xi, n0 = m.group(1).upper(), int(m.group(2), 0)
    mi = REG.get(xi, 0)
    if not 0 < n0 < 0x1000:
        return None
    ed = {k: []}
    for j in _avance(fo, k):
        i = fo.ins[j]
        if xi == "XSP" and O._ecrit_xsp(i):
            return None
        if i.reads & mb:
            if i.classe != "ok":
                return None
            ops, vu = list(i.ops), 0
            for z, o in enumerate(ops):
                r = O._reg_de(o)
                if r is not None:
                    if r & mb and not (i.mn in ("ld", "lda") and z == 0):
                        return None
                    continue
                if b not in o.upper():
                    continue
                q = re.fullmatch(r"(\(?)" + b + r"(?:\+(.+?))?(\)?)", o, re.I) if o.startswith("(") or i.mn == "lda" else None
                if not q or bool(q.group(1)) != o.startswith("("):
                    return None
                corps = o[1:-1] if o.startswith("(") else o
                reste = corps[len(b) + 1:]
                if corps.upper() == b:
                    t = "%s+0x%x" % (xi, n0)
                elif re.fullmatch(_NUM, reste):
                    v = n0 + int(reste, 0)
                    if v >= 0x1000:
                        return None
                    t = "%s+0x%x" % (xi, v)
                else:
                    y = _sym(reste, n0)
                    if y is None:
                        return None
                    t = "%s+%s" % (xi, y)
                ops[z] = "(" + t + ")" if o.startswith("(") else t
                vu += 1
            if vu != 1:
                return None
            ed[j] = ["\t" + i.mn + "\t" + ",".join(ops)]
        if not fo.lout[j] & mb or i.wmust & mb == mb:
            if len(ed) < 2 or not _bon(fo, ed):
                return None
            return ed, range(k, j + 1)
        if (i.wmust | i.wmay) & (mb | mi):
            return None
    return None

def _haut(fo, k):
    i = fo.ins[k]
    if i.kind != "op" or i.mn != "srl" or len(i.ops) != 2 or i.ops[0] not in ("0x8", "8") or fo.lout[k] & F:
        return None
    r = O._reg_de(i.ops[1])
    if r is None or O._bits(r) != 2:
        return None
    b = O._banc(r)
    rel = r >> (4 * b)
    lo, hi = O._NOM[(b, rel & -rel)], O._NOM[(b, rel & ~(rel & -rel))]
    mlo, mhi = REG[lo], REG[hi]
    fin = ["\textz\t" + i.ops[1]] if fo.lout[k] & mhi else []
    j = k - 1
    while j >= 0 and fo.ins[j].kind == "vide":
        j -= 1
    p = fo.ins[j] if j >= 0 else None
    if p is not None and p.kind == "op" and p.mn == "ld" and p.classe == "ok" and O._reg_de(p.ops[0]) == r:
        d = O._case_pile(p.ops[1])
        if d is not None:
            ed = {j: ["\tld\t%s,(XSP+0x%x)" % (lo, d + 1)], k: fin}
            if _bon(fo, ed):
                return ed, range(j, k + 1)
    ed = {k: ["\tld\t%s,%s" % (lo, hi)] + fin}
    return (ed, range(k, k + 1)) if _bon(fo, ed) else None

def _moities(r):
    b = O._banc(r)
    rel = r >> (4 * b)
    return O._NOM[(b, rel & -rel)], O._NOM[(b, rel & ~(rel & -rel))]

def _sll8(fo, k):
    i = fo.ins[k]
    if i.kind != "op" or i.mn not in ("sll", "sla") or len(i.ops) != 2 or i.ops[0] not in ("0x8", "8") or fo.lout[k] & F:
        return None
    r = O._reg_de(i.ops[1])
    if r is None or O._bits(r) != 2:
        return None
    lo, hi = _moities(r)
    if fo.lout[k] & REG[lo]:
        return None
    ed = {k: ["\tld\t%s,%s" % (hi, lo)]}
    return (ed, range(k, k + 1)) if _bon(fo, ed) else None

def _compose(fo, k):
    i = fo.ins[k]
    if i.kind != "op" or i.mn not in ("or", "add", "xor") or len(i.ops) != 2 or fo.lout[k] & F:
        return None
    a, b = O._reg_de(i.ops[0]), O._reg_de(i.ops[1])
    if a is None or b is None or a & b or O._bits(a) != 2 or O._bits(b) != 2:
        return None
    f = _faits(fo)[k]
    if f is None:
        return None
    (al, ah), (bl, bh) = _moities(a), _moities(b)
    nul = lambda n: f.get(O._unites(REG[n])[0]) == ("c", 0)
    t = "\tld\t%s,%s" % (al, bl) if nul(al) and nul(bh) else "\tld\t%s,%s" % (ah, bh) if nul(ah) and nul(bl) else None
    if t is None or O._taille(t) is None or O._taille(t) > O._taille(fo.lines[k]):
        return None
    return {k: [t]}, range(k, k + 1)

def _pushpop(fo, k):
    i = fo.ins[k]
    if i.kind != "op" or i.mn != "push" or O._reg_de(i.ops[0]) is None:
        return None
    r = O._reg_de(i.ops[0])
    for j in _avance(fo, k):
        p = fo.ins[j]
        if p.mn == "pop" and p.ops[0].upper() == i.ops[0].upper():
            return {k: [], j: []}, range(k, j + 1)
        if p.mn.startswith(("push", "pop")) or "SP" in p.txt.split(";")[0].upper() or (p.wmust | p.wmay) & r:
            return None
    return None

def _bit(fo, k):
    i = fo.ins[k]
    if i.kind != "op" or i.mn != "ld" or i.classe != "ok" or len(i.ops) != 2 or not i.ops[1].startswith("("):
        return None
    r = O._reg_de(i.ops[0])
    if r is None or O._bits(r) != 1:
        return None
    j = next(_avance(fo, k), None)
    p = fo.ins[j] if j is not None else None
    if p is None or p.mn != "and" or len(p.ops) != 2 or O._reg_de(p.ops[0]) != r or not re.fullmatch(_NUM, p.ops[1]) or fo.lout[j] & r:
        return None
    v = int(p.ops[1], 0)
    if v not in (1, 2, 4, 8, 16, 32, 64, 128) or not _lecteurs_eq_ne(fo, j):
        return None
    ed = {k: [], j: ["\tbit\t0x%x,%s" % (v.bit_length() - 1, i.ops[1])]}
    return (ed, range(k, j + 1)) if _bon(fo, ed) else None

def _faits(fo):
    if getattr(fo, "_faits_regles", None) is None:
        fo._faits_regles = O._valeurs(fo)
    return fo._faits_regles

REGLES = (("PUSHPOP", _pushpop), ("SLL8", _sll8), ("COMPOSE", _compose), ("CP0", _cp0), ("INDEX", _index), ("DEPLACE", _deplace), ("HAUT", _haut), ("BIT", _bit))

def appliquer(fo):
    if O._genv("V2_NO_REGLES"):
        return None
    regles = [(n, f) for n, f in REGLES if not O._genv("V2_NO_REGLE_" + n)]
    occupe, tout = set(), {}
    for k, i in enumerate(fo.ins):
        if i.kind != "op":
            continue
        for n, f in regles:
            r = f(fo, k)
            if r is None:
                continue
            ed, zone = r
            if occupe & set(zone):
                continue
            occupe |= set(zone)
            tout.update(ed)
            STAT[n] = STAT.get(n, 0) + 1
            break
    if not tout:
        return None
    return [l for k, x in enumerate(fo.lines) for l in tout.get(k, [x])]
