import os
import re
import lectures_perimees
_SAUT = re.compile(r"\t(?:j|jr|jrl|jp|djnz)\t(?:\w+,)?(L\d+)\b")

def _profondeurs(lignes):
    ou, deb = {}, [0]
    for i, l in enumerate(lignes):
        if l[:1] not in "\t " and ":" in l and l[:1] != ";":
            ou[l.split(":")[0]] = i
            deb.append(i)
        elif _SAUT.match(l) or l.startswith(("\tret", "\tj\t")):
            deb.append(i + 1)
    deb = sorted({d for d in deb if d < len(lignes)})
    bloc = {}
    for b, d in enumerate(deb):
        bloc[d] = b
    n = len(deb)
    succ = []
    for b, d in enumerate(deb):
        f = (deb[b + 1] if b + 1 < n else len(lignes)) - 1
        l = lignes[f]
        m = _SAUT.match(l)
        s = [bloc[ou[m[1]]]] if m and m[1] in ou else []
        inconditionnel = (m and not re.match(r"\t\w+\t\w+,", l)) or re.match(r"\tret[i]?\s*(;|$)", l) or re.match(r"\tj\t[^,]*(;|$)", l)
        if not inconditionnel and b + 1 < n:
            s.append(b + 1)
        succ.append(s)
    prof = [0] * n
    pile = [(list(range(n)), 0)]
    while pile:
        noeuds, niv = pile.pop()
        ens = set(noeuds)
        for comp in _cfc(noeuds, succ, ens):
            c = set(comp)
            if len(comp) == 1 and comp[0] not in succ[comp[0]]:
                continue
            for b in comp:
                prof[b] = niv + 1
            entrees = {x for q in range(n) if q not in c for x in succ[q] if x in c} or {min(comp)}
            pile.append(([b for b in comp if b not in entrees], niv + 1))
    out = []
    for b, d in enumerate(deb):
        out += [prof[b]] * ((deb[b + 1] if b + 1 < n else len(lignes)) - d)
    return out

def _cfc(noeuds, succ, ens):
    num, bas, pile, sur, out, k = {}, {}, [], set(), [], 0
    for r in noeuds:
        if r in num:
            continue
        travail = [(r, iter(succ[r]))]
        num[r] = bas[r] = k; k += 1; pile.append(r); sur.add(r)
        while travail:
            v, it = travail[-1]
            for w in it:
                if w not in ens:
                    continue
                if w not in num:
                    num[w] = bas[w] = k; k += 1; pile.append(w); sur.add(w)
                    travail.append((w, iter(succ[w])))
                    break
                if w in sur:
                    bas[v] = min(bas[v], num[w])
            else:
                travail.pop()
                if travail:
                    bas[travail[-1][0]] = min(bas[travail[-1][0]], bas[v])
                if bas[v] == num[v]:
                    c = []
                    while True:
                        w = pile.pop(); sur.discard(w); c.append(w)
                        if w == v:
                            break
                    out.append(c)
    return out

def cout(lignes, corps={}):
    from isel import _taille_octets
    lignes = [x for l in lignes for x in l.split("\n")]
    c = 0
    for l, p in zip(lignes, _profondeurs(lignes)):
        if l[:1] != "\t":
            continue
        mn = l.split("\t")[1]
        x = _taille_octets([l]) + (2 if "(" in l or mn.startswith(("push", "pop")) else 0)
        x += 4 if mn.startswith("mul") else 8 if mn.startswith("div") else 0
        if corps and (mn == "cal" or mn in ("j", "jp") and l.split("\t")[2][:1] == "_"):
            x += corps.get(l.split("\t")[2].split(";")[0].strip().lstrip("_"), 0)
        c += x * 8 ** min(p, 3)
    return c

def propre(res):
    import isel
    from module_asm import _largeurs_melangees
    return not (isel._adresses_entamees(isel._lignes_jugees(*res)) or lectures_perimees.fautes(res[1])
                or lectures_perimees.bases_perdues(res[1]) or lectures_perimees.index_perdus(res[1])
                or _largeurs_melangees(res[0]))
