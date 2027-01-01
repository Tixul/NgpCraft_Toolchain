import os, re, zlib
SAUT = re.compile(r"(\s*)j\s+(?:(\w+),)?(L\w+|_\w+)\s*(;.*)?$")
VARIABLE = re.compile(r"\s*j\s+X\w\w\+\w\w\s*;@cibles (\S+)")
FIN = re.compile(r"\s*(?:reti|ret|jp\s+\w+|j\s+(?:X\w\w\+\w\w|L\w+|_\w+))\s*(?:;.*)?$")
INVERSE = {x: y for b in ("Z NZ", "EQ NE", "C NC", "ULT UGE", "ULE UGT", "LT GE", "LE GT", "MI PL", "M P", "OV NOV", "PE PO") for a in (b, b.lower()) for x, y in (a.split(), a.split()[::-1])}
CTRL = re.compile(r"\s*(?:reti?|jp?)\b")
REFUS = re.compile(r"\s*(?:djnz|jr|jrl|calr|swi|halt|dw|dl|db|dfb|org)\b|.*\$")
COL0 = re.compile(r"(?!\w+:|f_\w+\s+section|public|extern|end\b)[a-z]\w*\b")
CODE = re.compile(r"\s*(f_\w+)\s+section\s+code\b")
instr = lambda l: bool(re.match(r"\s+\w", l)) and not re.match(r"\s*align\b", l)

def blocs(ls):
    B, plein = [[]], False
    for l in ls:
        if re.match(r"\w+:", l) and plein or plein == 2 and instr(l): B.append([]); plein = False
        B[-1].append(l)
        if instr(l): plein = 2 if CTRL.match(l) else 1
    return B

def secable(ls, B):
    ins = [l.split(";")[0] for l in ls if instr(l)]
    if not ins or any(REFUS.match(l) for l in ins) or not FIN.match(ins[-1]): return False
    return all(VARIABLE.match(l) or not re.match(r"\s*jp?\s+(?:\w+,)?[(X]", l) for l in ls)

def lire(f):
    L = {}
    for x in open(f).read().split("\n"):
        n, _, b = x.strip().partition(":")
        if n: L[n] = None if not b else {i for p in b.split(",") for i in range(int(p.split("-")[0]), int(p.split("-")[-1]) + 1)}
    return L

def lire_ordre(f): return {n: [int(k) for k in b.split(",")] for x in open(f).read().split() for n, b in [x.split(":")]}

def couper(ls, chauds, ordre=None):
    B = blocs(ls); sec = [k in chauds for k in range(len(B))]; ordre = ordre or list(range(len(B)))
    if ordre[0] != 0 or sorted(ordre) != list(range(len(B))): raise ValueError("ordre des blocs")
    suit = {}
    for s in (False, True):
        q = [k for k in ordre if sec[k] == s]; suit.update(zip(q, q[1:]))
    dern = [next((l for l in reversed(b) if instr(l)), "\tnop").split(";")[0].rstrip() for b in B]
    etq = {m.group(1): k for k, b in enumerate(B) for l in b for m in [re.match(r"(\w+):", l)] if m}
    fige = [{}, {}]
    for k, b in enumerate(B):
        for i, l in enumerate(b):
            m = VARIABLE.match(l)
            if not m: continue
            base = next(n.group(1) for x in reversed(b[:i]) for n in [re.match(r"\s*lda?\s+X\w\w,(L\w+)\s*(?:;.*)?$", x)] if n)
            for e in m.group(1).split(",") + [base]:
                if e in fige[1 - sec[k]]: raise ValueError("table partagee entre deux sections")
                fige[sec[k]][e] = 1
    vrai = {e: e + "r" if e in fige[1 - sec[k]] else e for e, k in etq.items()}
    out, relais, neuf = [[], []], [{}, {}], [0]
    def vers(e, s):
        if e not in etq or sec[etq[e]] == s: return vrai.get(e, e)
        if e in fige[s]: return e
        return relais[s].setdefault(e, e + "s")
    def nom_de(k):
        for e, j in etq.items():
            if j == k: return vrai[e]
        e = "L8%s%d" % (ls_nom, k); etq[e] = k; vrai[e] = e; return e
    ls_nom = next(m.group(1) for l in ls for m in [re.match(r"(\w+):", l)] if m).strip("_")
    for k in range(len(B) - 1):
        if suit.get(k) != k + 1 and not FIN.match(dern[k]): nom_de(k + 1)
    for k in ordre:
        b = B[k]; chute = k + 1 < len(B) and not FIN.match(dern[k]) and suit.get(k) != k + 1
        n = SAUT.match(dern[k]); ote = None
        if n and n.group(3) in etq and suit.get(k, -1) == etq[n.group(3)] and (chute and n.group(2) in INVERSE or not n.group(2)):
            ote = max(i for i, l in enumerate(b) if instr(l))
        s, o = sec[k], out[sec[k]]; tete = {re.match(r"(\w+):", l).group(1) for l in b if re.match(r"\w+:", l)}
        o += [vrai[e] + ":" for e, j in etq.items() if j == k and e not in tete]
        for i, l in enumerate(b):
            if i == ote:
                if n.group(2): o.append("\tj\t" + INVERSE[n.group(2)] + "," + vers(nom_de(k + 1), s)); chute = False
                continue
            m = re.match(r"(\w+):(.*)", l); n2 = SAUT.match(l)
            if m: o.append(vrai[m.group(1)] + ":" + m.group(2))
            elif n2 and n2.group(3)[0] == "L" and n2.group(3) in etq:
                e = n2.group(3)
                if not n2.group(2) and sec[etq[e]] != s: o.append("\tjp\t" + vrai[e])
                else: o.append("\tj\t" + (n2.group(2) + "," if n2.group(2) else "") + vers(e, s))
            else: o.append(l)
        if chute: o.append(("\tj\t" if sec[k + 1] == s else "\tjp\t") + nom_de(k + 1))
    for s in (0, 1):
        for e, r in relais[s].items(): out[s] += [r + ":", "\tjp\t" + vrai[e]]
        for e in fige[s]:
            if sec[etq[e]] != s: out[s] += [e + ":", "\tjp\t" + vrai[e]]
    return out[1], out[0]

def finir(M, asm):
    nommer, liste = os.environ.get("V2_NOMMER"), os.environ.get("V2_CHAUD")
    place = os.environ.get("V2_PLACE"); P = lire_ordre(place) if place and place[:5] != "alea:" else {}; liste = liste or place and "/dev/null"
    if not nommer and not liste: return "\n".join(l for _, ls in M for l in ls)
    M = [(n, ["\t" + l if COL0.match(l) else l for l in ls]) for n, ls in M]
    pub = set(re.findall(r"^\s*public\s+(\w+)", asm, re.M)); noms = sorted(n for n, _ in M if n)
    h = "%05x" % (zlib.crc32(" ".join(noms).encode()) & 0xFFFFF); L = lire(liste) if liste and liste[:5] != "alea:" and liste != "/dev/null" else {}; out = []
    nom = lambda n: n if n in pub else "_st%s_%s" % (n, h)
    if liste and liste[:5] == "alea:":
        import random
        for n, ls in M:
            if n and any(instr(l) for l in ls):
                r = random.Random(liste + n); B = blocs(([nom(n) + ":"] if nom(n) != n else []) + ls); p = r.choice([.2, .5, .8])
                if secable(ls, B): L[nom(n)] = {k for k in range(len(B)) if r.random() < p}
    ent, cour, N = {}, "f_code", []
    for n, ls in M:
        sl = [l for l in ls if CODE.match(l)]
        if n:
            c = L.get(nom(n), 0) if cour == "f_code" else 0; ent[n] = "f_ramc" if c is None or bool(c) and 0 in c else cour
            N.append((n, [l for l in ls if not CODE.match(l)], cour, sl))
        else: N.append((n, ls, cour, []))
        if sl: cour = CODE.match(sl[-1]).group(1)
    RAM, ROM = "\tf_ramc section code large align=1,1", "\tf_code section code large align=1,1"
    for n, ls, sec, sl in N:
        if not n: out += ls; continue
        s = nom(n); c = L.get(s, 0) if sec == "f_code" else 0; f_code = any(re.match(r"\s+ret", l) for l in ls) or c != 0 or n == "_main" and not any(re.match(r"\s+(d[bwl]|dfb)\b", l) for l in ls)
        if s != n and f_code: out.append("\tpublic\t" + s); ls = [s + ":"] + ls
        if nommer == "2" and f_code:
            B = blocs(ls)
            if secable(ls, B):
                for k, b in enumerate(B):
                    if k: b.insert(0, "_bb%s_%d:" % (s, k)); out.append("\tpublic\t_bb%s_%d" % (s, k))
                ls = [l for b in B for l in b]
        if place and place[:5] == "alea:" and f_code and n in os.environ.get("V2_PLACE_SEULES", n).split(","):
            import random
            B = blocs(ls)
            if len(B) > 2 and secable(ls, B): q = list(range(1, len(B))); random.Random(place + n).shuffle(q); P[s] = [0] + q
        if s in P and sec == "f_code":
            B = blocs(ls); assert secable(ls, B) and len(B) == len(P[s]), ("ordre", n, len(B), len(P[s]))
            r, o = couper(ls, set(range(len(B))) if c is None else c or (), P[s]); o = sauts(o, ent, "f_code")
            out += ([RAM] + sauts(r, ent, "f_ramc") + [ROM] if r else []) + o + sl; continue
        if c != 0 and not FIN.match([l for l in ls if instr(l)][-1].split(";")[0]): raise ValueError("fonction sans fin : " + n)
        if c:
            B = blocs(ls); assert secable(ls, B) and max(c) < len(B), ("blocs", n)
            if len(c) < len(B):
                r, o = couper(ls, c)
                out += [RAM] + sauts(r, ent, "f_ramc") + [ROM] + sauts(o, ent, "f_code") + sl; continue
            c = None
        if liste: ls = sauts(ls, ent, ent[n])
        out += ([RAM] + ls + [ROM] if c is None else ls) + sl
    return "\n".join(out)

def sauts(ls, ou, ici):
    r, fin = [], []
    for l in ls:
        m = re.match(r"(\s*)j\s+(?:(\w+),)?(_\w+)\s*(;.*)?$", l)
        if not m or m.group(3) not in ou or ou[m.group(3)] == ici: r.append(l); continue
        if not m.group(2): r.append("\tjp\t" + m.group(3)); continue
        e = "L7%s%d%d" % (m.group(3).strip("_"), len(r), ici != "f_code"); r.append("\tj\t%s,%s" % (m.group(2), e)); fin += [e + ":", "\tjp\t" + m.group(3)]
    return r + fin
