import os
import re
import opt_asm as O
from opt_constantes import dispo, tueurs

REG = O.REG
STAT = {"base : accès": 0, "base : chargements": 0}
_MEM = re.compile(r"\(\(?\s*(_\w+)\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+)\s*)?\)?(?::16|:24)?\)$")
MARGE = float(os.environ.get("V2_BASE_MARGE", "1"))
_NOMS = ("XIX", "XIY", "XIZ", "XBC", "XDE", "XHL", "XWA")

def plan(M, bornes, doubles=()):
    P, g = {}, 0
    for i, (a, b) in bornes.items():
        ou, sec = {}, None
        for _, ls in M[a:b]:
            for l in ls:
                t = l.split(";")[0].strip()
                if not t:
                    continue
                m = re.match(r"(\w+)\s+section\s+(\w+)(.*)$", t)
                if m:
                    sec = None
                    if m.group(2) == "data" and m.group(1).startswith("f_area"):
                        sec = m.group(1)
                        k = re.search(r"align\s*=\s*(\d+)", m.group(3))
                        al = int(k.group(1)) if k else 1
                        if sec not in ou:
                            g += 1
                            ou[sec] = [g, 0, al, []]
                        c = ou[sec]
                        c[2] = max(c[2], al)
                        c[1] = -(-c[1] // al) * al
                    continue
                if sec is None:
                    continue
                c = ou[sec]
                m = re.match(r"(_\w+):\s*(.*)$", t)
                if m:
                    c[3].append(m.group(1))
                    t = m.group(2)
                    if not t:
                        continue
                if re.match(r"(public|extern|end)\b", t):
                    continue
                m = re.match(r"(align|dsb|dsw|dsl)\s+(0x[0-9a-fA-F]+|\d+)$", t)
                n = int(m.group(2), 0) if m else 0
                if m and m.group(1) == "align" and n and c[2] % n == 0:
                    c[1] = -(-c[1] // n) * n
                elif m and m.group(1) != "align":
                    c[1] = -(-c[1] // c[2]) * c[2]
                    for x in c[3]:
                        if x not in doubles:
                            P[x] = (c[0], c[1])
                    c[3] = []
                    c[1] += n * {"dsb": 1, "dsw": 2, "dsl": 4}[m.group(1)]
                else:
                    g += 1
                    c[0], c[1], c[3] = g, 0, []
    return P

def _acces(fo, P):
    T = {}
    for k, i in enumerate(fo.ins):
        if i.kind != "op" or i.barriere or i.mn in ("cal", "calr", "call", "callr"):
            continue
        q = [(n, m) for n, o in enumerate(i.ops) for m in [_MEM.match(o.strip())] if m]
        if len(q) != 1 or q[0][1].group(1) not in P:
            continue
        n, m = q[0]
        d = int(m.group(2) or "0", 0)
        g, a = P[m.group(1)]
        T[k] = (g, a + d, n, m.group(1), d)
    return T

def _forme(i, n, r, d):
    c = r + ("" if not d else "+0x%x" % d if d > 0 else "-0x%x" % -d)
    ops = [o.strip() for o in i.ops]
    if i.mn == "lda":
        if n != 1:
            return None
        return "\tld\t%s,%s" % (ops[0], r) if not d else "\tlda\t%s,%s" % (ops[0], c)
    ops[n] = "(" + c + ")"
    return "\t" + i.mn + "\t" + ",".join(ops)

def _parts(fo, k):
    S = fo.succ[k]
    if len(S) < 2:
        return [(t, .6 if fo.ins[k].kind in ("cret", "cext") else 1.0) for t in S]
    if len(S) > 2:
        return [(t, 1.0 / len(S)) for t in S]
    a, b = S
    if (a <= k) != (b <= k):
        return [(a, .85), (b, .15)] if a <= k else [(a, .15), (b, .85)]
    return [(a, .3), (b, .7)] if a == k + 1 else [(a, .7), (b, .3)]

def esperance(fo, dep, val, dans=None, stop=(), tours=12):
    import heapq
    m, H, s = {}, [], 0.0
    P = fo.__dict__.setdefault("_parts", {})
    for k, x in dep:
        if (0, k) not in m:
            heapq.heappush(H, (0, k))
        m[(0, k)] = m.get((0, k), 0.0) + x
    while H:
        q = heapq.heappop(H)
        x = m.pop(q)
        t, k = q
        if x < .002 or dans is not None and k not in dans:
            continue
        s += x * val.get(k, 0)
        if k in stop:
            continue
        if k not in P:
            P[k] = _parts(fo, k)
        for u, f in P[k]:
            v = (t + (u <= k), u)
            if v[0] < tours:
                if v not in m:
                    m[v] = 0.0
                    heapq.heappush(H, v)
                m[v] += x * f
    return s

def frequences(fo):
    import heapq
    F, n = {}, len(fo.ins)
    m, H = {(0, 0): 1.0}, [(0, 0)]
    while H:
        q = heapq.heappop(H)
        x = m.pop(q)
        t, k = q
        F[k] = F.get(k, 0.0) + x
        if x < 1e-5:
            continue
        for u, f in _parts(fo, k):
            v = (t + (u <= k), u)
            if v[0] < 12:
                if v not in m:
                    m[v] = 0.0
                    heapq.heappush(H, v)
                m[v] += x * f
    return [F.get(k, 0.0) for k in range(n)]

def _essai(fo, T, w, r, g, base, C):
    m = REG[r]
    lit = {}
    for k, (h, a, n, _s, _d) in T.items():
        if h != g or not -128 <= a - base <= 127:
            continue
        c = C.get((k, a - base))
        if c is None:
            t = _forme(fo.ins[k], n, "XIX", a - base)
            x, y = O._taille(fo.lines[k]), O._taille(t) if t else None
            c = C[(k, a - base)] = x - y if x and y and y < x else 0
        if c:
            lit[k] = c
    if len(lit) < 4:
        return None
    tr = tueurs(fo, m)
    gen = {k for k in lit if not fo.lin[k] & m and not O._touche(fo.ins[k], m)}
    for _ in range(12):
        E = dispo(fo, gen, tr)
        sat = {k for k in lit if k in E}
        val = {k: 6 * lit[k] for k in lit if k in E or k in gen}
        charge = gen - E
        inutile = set()
        for p in charge:
            s = val[p] + (0 if p in tr else esperance(fo, [(k, f) for k, f in _parts(fo, p)], val, E, tr))
            if s <= 22 * MARGE:
                inutile.add(p)
        if not inutile:
            break
        gen -= inutile
    else:
        return None
    if not sat:
        return None
    ed = {k: _forme(fo.ins[k], T[k][2], r, T[k][1] - base) for k in sat | charge}
    gain = sum(6 * lit[k] * w[k] for k in ed) - 22 * sum(w[k] for k in charge)
    if gain <= 0 or any(O._taille(t) is None for t in ed.values()):
        return None
    return gain, charge, ed

def passe(ls, ctx, P):
    if os.environ.get("V2_NO_BASE"):
        return ls
    for _ in range(12):
        try:
            fo = O._Fonction(list(ls), dict(ctx))
        except O._Inconnu:
            return ls
        T = _acces(fo, P)
        if len(T) < 4:
            return ls
        w = frequences(fo)
        G = {}
        for k, (g, a, *_r) in T.items():
            G.setdefault(g, {})[a] = G.get(g, {}).get(a, 0) + w[k]
        essais = []
        for g, A in G.items():
            if sum(1 for t in T.values() if t[0] == g) < 4:
                continue
            B = sorted(A, key=lambda b: (-sum(x for a, x in A.items() if -128 <= a - b <= 127) - A[b], b))[:3]
            C = {}
            for b in B:
                for j, r in enumerate(_NOMS):
                    e = _essai(fo, T, w, r, g, b, C)
                    if e:
                        essais.append((e[0], -j, -b, r, g, b, e))
        if not essais:
            return ls
        pris, faits, charges, edits = 0, set(), {}, {}
        for _g, _j, _b, r, g, b, (gain, charge, ed) in sorted(essais, key=lambda x: x[:3] + (x[4],), reverse=True):
            if REG[r] & pris or faits & set(ed):
                continue
            pris |= REG[r]
            faits |= set(ed)
            edits.update(ed)
            nom, d = next((t[3], t[4]) for k, t in T.items() if t[0] == g and t[1] == b)
            for k in charge:
                charges[k] = "\tlda\t%s,%s" % (r, "((%s+0x%x):16)" % (nom, d) if d else "(%s:16)" % nom)
            STAT["base : chargements"] += len(charge)
            STAT["base : accès"] += len(ed)
        out = []
        for k, l in enumerate(ls):
            if k in charges:
                out.append(charges[k])
            out.append(edits.get(k, l))
        ls = out
    return ls
