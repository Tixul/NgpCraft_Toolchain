import collections, os, re, sys
import opt_module as A
MOT = re.compile(r"\b_\w+")
DECL = re.compile(r"(?m)^\s*(?:public|extern)\b.*$")
STAT = collections.Counter()

def corps_sur_place(F, serie):
    fo, D = F.fo, F.D; N = []; fin = "L7%d" % serie; use = False; L = F.ls
    dernier = max((k for k, i in enumerate(fo.ins) if i.kind not in ("vide", "label")), default=-1)
    for k, i in enumerate(fo.ins):
        l = L[k]
        if re.match(r"_\w+:", l): continue
        if i.kind in ("vide", "label"): N.append(l); continue
        if D[k] is None: return None
        if i.kind in ("ret", "cret"):
            if D[k] != 0: return None
            if i.kind == "cret": N.append("\tj\t%s,%s" % (i.ops[0], fin)); use = True
            elif k != dernier: N.append("\tj\t" + fin); use = True
            continue
        t = l.split(";")[0]
        if i.barriere or i.kind == "ext" or re.match(r"\s*(j|jp|jr|jrl)\s+(\w+,)?_", t): return None
        if "XSP" in t.upper() and A.ajuste_xsp(i) is None and not re.match(r"\s*(dec\s+\w+,XSP|lda\s+XSP,XSP-)", t, re.I):
            def f(d, k=k): return d if d < D[k] else d - 4 if d >= D[k] + 4 else None
            l = A.decale(l, f)
            if l is None: return None
        N.append(l)
    return N + ([fin + ":"] if use else [])

def sur_place(M, bornes, pubs, interdits, serie=[0]):
    f = os.environ.get("V2_SUR_PLACE_LISTE"); liste = set(open(f).read().split()) if f and os.path.exists(f) else set()
    journal = os.environ.get("V2_SUR_PLACE_JOURNAL")
    def refus(n, pourquoi):
        STAT["sur place : " + pourquoi] += 1
        if journal: open(journal, "a").write(f"{n} {pourquoi}\n")
    if os.environ.get("V2_NO_SUR_PLACE"): return M
    prives = not os.environ.get("V2_NO_LTO_PRIVES")
    debuts = {a for a, _ in bornes.values()}
    mod = {k: i for i, (a, b) in bornes.items() for k in range(a, b)}; maxi = int(os.environ.get("V2_SUR_PLACE_MAX", "8000"))
    garder = set(os.environ.get("V2_LTO_GARDER", "_ngpc_input_update,_ngpc_vsync").split(","))
    M = [(n, list(ls)) for n, ls in M]; ou = {n: k for k, (n, _) in enumerate(M) if n}
    mots, app = collections.Counter(), collections.defaultdict(list)
    for k, (n, ls) in enumerate(M):
        for j, l in enumerate(ls):
            if DECL.match(l): continue
            t = l.split(";")[0]; mots.update(MOT.findall(t)); m = re.match(r"\s+calr?\s+(_\w+)\s*$", t)
            if m: app[m.group(1)].append(k)
    sec, cur = {}, ""
    for k, (n, ls) in enumerate(M):
        if k in debuts: cur = ""
        sec[k] = cur
        for l in ls:
            m = re.match(r"\s*(\w+)\s+section\s+code\b", l)
            if m: cur = m.group(1); sec[k] = cur if not n else sec[k]
    donnees = lambda ls: any(re.match(r"\s+(d[bwl]|dfb)\b", l) for l in ls); F = {}
    fn = lambda k: F.setdefault(k, None) or F.__setitem__(k, A.Fn(M[k][0], M[k][1])) or F[k]
    def poids(ls): return sum(A.O._taille(l) or 4 for l in ls if re.match(r"\s+\w", l) and not DECL.match(l))
    C = [n for n in ou if n not in interdits and n not in garder and app[n] and mots[n] == len(app[n]) + 1]
    faits = {}
    def copier(n, k, g, seule):
        f, h = fn(k), fn(g)
        if f.fo is None: refus(n, "appele incompris"); return False
        if h.fo is None: refus(n + " dans " + M[g][0], "appelant incompris"); return False
        if sec[k] != sec[g]: refus(n, "autre section"); return False
        serie[0] += 1; c = corps_sur_place(f, 90000 + serie[0])
        if c is None: refus(n, "forme"); return False
        ici = mod[k] == mod[g]
        if not (ici and seule):
            txt = "\n".join(x.split(";")[0] for x in c); loc = set(re.findall(r"(?m)^(L\w+):", txt)); vus = set(re.findall(r"\b[LS]\d\w*\b", txt))
            hors = vus - loc
            if ";@cibles" in "\n".join(c) or any(x[0] == "L" for x in hors) or hors and not ici and not prives: refus(n, "etiquette du module"); return False
            if hors and not ici:
                r = re.compile(r"\b(" + "|".join(sorted(hors, key=len, reverse=True)) + r")\b"); neufs = lambda l: r.sub(r"_\g<1>__m%d" % mod[k], l)
                for a in range(*bornes[mod[k]]):
                    ls = [neufs(l) for l in M[a][1]]
                    if ls != M[a][1]: M[a][1][:] = ls; F.pop(a, None)
                c = [neufs(l) for l in c]; txt = neufs(txt)
            c = [re.sub(r"\b(L\w+)\b", lambda m: m.group(1) + "m%d" % serie[0] if m.group(1) in loc else m.group(1), x) for x in c]
            if not ici:
                sy = set(MOT.findall(txt)); mk = [l for a in range(*bornes[mod[k]]) for l in M[a][1]]; dk = {m.group(1) for l in mk for m in [re.match(r"(_\w+):", l)] if m}
                if not prives and any(x in dk and x not in pubs[mod[k]] for x in sy): refus(n, "prive du module"); return False
                mg = [l for a in range(*bornes[mod[g]]) for l in M[a][1]]; dg = {m.group(1) for l in mg for m in [re.match(r"(_\w+):", l)] if m} | {x for l in mg if re.match(r"\s*extern\b", l) for x in MOT.findall(l)}
                neuf = sorted(sy - dg); a, b = bornes[mod[g]]
                if neuf:
                    e = next(j for j in range(b - 1, a - 1, -1) if M[j][0] is None and any(re.match(r"\s*end\b", l) for l in M[j][1])); q = next(j for j, l in enumerate(M[e][1]) if re.match(r"\s*end\b", l))
                    M[e][1][q:q] = ["\textern large " + ",".join(neuf[j:j + 8]) for j in range(0, len(neuf), 8)]
        ls = M[g][1]; j = next(j for j, l in enumerate(ls) if re.match(r"\s+calr?\s+" + n + r"\s*(;.*)?$", l))
        ls[j:j + 1] = c; F.pop(g, None); AP.pop(g, None); return True
    AP = {}
    def app_de(n):
        r = []
        for j in range(len(M)):
            if M[j][0]:
                a = AP.get(j)
                if a is None: a = AP[j] = [m.group(1) for l in M[j][1] if "\tcal" in l or " cal" in l for m in [re.match(r"\s+calr?\s+(_\w+)\s*(;.*)?$", l)] if m]
                if n in a: r += [j] * a.count(n)
        return r
    for n in sorted(C, key=lambda n: poids(M[ou[n]][1])):
        k = ou[n]; S = app_de(n); t = poids(M[k][1])
        if not S or k in S or donnees(M[k][1]) or any(donnees(M[g][1]) for g in S): continue
        if len(S) > 1:
            nu = lambda x: re.sub(r"__m\d+$", "", x)
            if nu(n) not in liste and len(S) * (t - 6) > t:
                G = [g for g in S if nu(n) + "@" + nu(M[g][0]) in liste]
                if G and t <= maxi and not any(poids(M[g][1]) > 4 * maxi for g in G): STAT["sur place chez un appelant"] += sum(copier(n, k, g, False) for g in G)
                continue
        if t > maxi or any(poids(M[g][1]) > 4 * maxi for g in S): refus(n, "trop gros"); continue
        N = sum(copier(n, k, g, len(S) == 1) for g in S); STAT["sur place"] += N
        if N < len(S): continue
        M[k] = (None, []); F.pop(k, None); AP.pop(k, None); faits[n] = 1
    if faits:
        for k, (n, ls) in enumerate(M):
            for j, l in enumerate(ls):
                m = re.match(r"(\s*)(public|extern large|extern)\s+(.*?)\s*$", l)
                if m and any(x in faits for x in MOT.findall(l)):
                    r = [x for x in re.split(r"\s*,\s*", m.group(3)) if x not in faits]; ls[j] = m.group(1) + m.group(2) + " " + ",".join(r) if r else ""
    return M

QUEUE = re.compile(r"\s*j\s+(_\w+)\s*(;.*)?$")

def ouvrir_queues(M, code, double):
    T = dict((n, ls) for n, ls in M if n and code(n, ls) and n not in double); sur = {}
    def libre(f):
        if f not in sur: sur[f] = False; sur[f] = f in T and A.lus([x for l in T[f] for x in (["\tcal\t" + QUEUE.match(l).group(1), "\tret"] if QUEUE.match(l) else [l])]) == set()
        return sur[f]
    R = []
    for n, ls in M:
        if code(n, ls) and any(QUEUE.match(l) for l in ls):
            N = []
            for l in ls:
                m = QUEUE.match(l)
                if m and libre(m.group(1)): N += ["\tcal\t" + m.group(1) + ("\t" + m.group(2) if m.group(2) else ""), "\tret"]; STAT["queues ouvertes"] += 1
                else: N.append(l)
            ls = N
        R.append((n, ls))
    return R

def rendre_queues(M, code):
    T = {n: ls for n, ls in M if n and code(n, ls)}; nb = collections.Counter(n for n, _ in M if n); sur = {}
    for n, ls in M:
        if not code(n, ls): continue
        k = 0
        while k < len(ls):
            m = re.match(r"\s+calr?\s+(_\w+)\s*(;.*)?$", ls[k]); j = k + 1
            if m:
                while j < len(ls) and (not ls[j].split(";")[0].strip() or re.match(r"L\w+:\s*(;.*)?$", ls[j])): j += 1
                f = m.group(1)
                if j < len(ls) and re.match(r"\s+ret\s*(;.*)?$", ls[j]) and f in T and nb[f] == 1:
                    if f not in sur: sur[f] = A.lus(T[f]) == set()
                    if sur[f]:
                        seul = not any(ls[x][:1] == "L" for x in range(k + 1, j)); ls[k] = "\tj\t" + f; STAT["queues"] += 1
                        if seul: del ls[j]
            k += 1

def ram_du_jeu(M, bornes, pubs):
    siennes, autres = {}, {}
    for i, (a, b) in bornes.items():
        ram, rom, sec = set(), set(), ""
        for _, ls in M[a:b]:
            for l in ls:
                if l[:1] == ";": continue
                m = re.search(r"\bsection\s+(\w+)", l)
                if m: sec = l
                m = re.match(r"(_\w+):", l)
                if m: (ram if "f_area" in sec else rom).add(m.group(1))
                ram.update(re.findall(r"\(\(?(_\w+)[^():]*\)?:16\)", l))
        siennes[i], autres[i] = ram - rom, rom
    commun = set().union(*(siennes[i] & pubs[i] for i in bornes)) if bornes else set()
    return {i: siennes[i] | (commun - autres[i]) for i in bornes}

def adresses_courtes(ls, ram):
    N = []
    for l in ls:
        t = l.split(";")[0].rstrip(); n = None; m = re.match(r"\t(?:lda|ld)\t(X[A-Z]{2}),(_\w+)(?:\s*\+\s*(0x[0-9a-f]+|\d+))?$", t)
        court = lambda s, k: "(%s:16)" % s if not int(k or "0", 0) else "((%s+0x%x):16)" % (s, int(k, 0))
        if m and m.group(2) in ram and int(m.group(3) or "0", 0) < 0x1000: n = "\tlda\t%s,%s" % (m.group(1), court(m.group(2), m.group(3)))
        elif not m and "(_" in t and l[:1] == "\t" and not DECL.match(l):
            n = re.sub(r"\((_\w+)(?:\s*\+\s*(0x[0-9a-f]+|\d+))?\)(?!:)", lambda m: court(m.group(1), m.group(2)) if m.group(1) in ram and int(m.group(2) or "0", 0) < 0x1000 else m.group(0), t)
            if n == t: n = None
        if n:
            a, b = A.O._taille(t), A.O._taille(n)
            if a and b and b < a: STAT["adresses courtes"] += 1; N.append(n + l[len(t):]); continue
        N.append(l)
    return N

def _cle(modules, libs):
    import glob, hashlib
    h = hashlib.sha256(repr(modules).encode("utf-8", "replace"))
    for x in libs: h.update(x)
    for k in sorted(os.environ):
        if k.startswith("V2_") and k not in ("V2_NOMMER", "V2_CHAUD", "V2_PLACE", "V2_PLACE_SEULES", "V2_LTO_MEMO", "V2_LTO_JOURNAL", "V2_WORKERS", "V2_CACHE", "V2_RACINE"):
            v = os.environ[k]; h.update(("%s=%s" % (k, open(v).read() if k == "V2_SUR_PLACE_LISTE" and os.path.exists(v) else v)).encode())
    for f in sorted(glob.glob(os.path.join(os.path.dirname(os.path.abspath(__file__)), "opt_*.py"))):
        if not f.endswith("opt_chaud.py"): h.update(open(f, "rb").read())
    return h.hexdigest()[:24]

def lier(modules, libs=()):
    if not A.demandees(): return [t for t, _ in modules]
    d = os.environ.get("V2_LTO_MEMO"); f = d and os.path.join(d, "lto_%s.json" % _cle(modules, libs)); R = None
    if f and os.path.exists(f):
        import json
        R, st = json.load(open(f, encoding="utf-8")); STAT.clear(); STAT.update(st); STAT["memo"] = 1
    if R is None:
        R = optimiser_jeu(modules, libs)
        if f:
            import json
            os.makedirs(d, exist_ok=True); json.dump([R, dict(STAT)], open(f + ".tmp%d" % os.getpid(), "w", encoding="utf-8")); os.replace(f + ".tmp%d" % os.getpid(), f)
    if any(os.environ.get(x) for x in ("V2_NOMMER", "V2_CHAUD", "V2_PLACE")):
        import opt_chaud
        return [t if N is None else opt_chaud.finir([(n, list(ls)) for n, ls in N], t).rstrip("\n") + "\n" for N, t in R]
    return [t if N is None else "\n".join(l for _, ls in N for l in ls) for N, t in R]

def optimiser_jeu(modules, libs):
    passes = A.demandees()
    interdits = {"_main"}
    for t in libs: interdits |= set(x.decode("latin-1") for x in re.findall(rb"_\w+", t))
    for t, c in modules:
        if not c: interdits |= set(MOT.findall(re.sub(r";[^\n]*", "", t)))
    M, bornes, pubs, prives = [], {}, {}, not os.environ.get("V2_NO_LTO_PRIVES")
    for i, (t, c) in enumerate(modules):
        if not c: continue
        pub = set(re.findall(r"(?m)^\s*public\s+(_\w+)", t)); D = A.decouper(t)
        pubs[i] = pub; loc = ({n for n, _ in D if n} | (set(re.findall(r"(?m)^(_\w+):", t)) if prives else set())) - pub
        f = (lambda l, loc=loc, i=i: MOT.sub(lambda m: m.group(0) + "__m%d" % i if m.group(0) in loc else m.group(0), l)) if loc else (lambda l: l)
        bornes[i] = (len(M), len(M) + len(D))
        M += [(n and f(n), [f(l) for l in ls]) for n, ls in D]
    avant = [list(ls) for _, ls in M]; T0 = {n for n, _ in M if n}
    double = {n for n, k in collections.Counter(n for n, _ in M if n).items() if k > 1}
    tout = lambda: DECL.sub("", "\n".join(l for _, ls in M for l in ls))
    code = lambda n, ls: n and not any(re.match(r"\s+(d[bwl]|dfb)\b", l) for l in ls)
    def nettoyer(M, vu):
        from opt_pp import passe_pp, passe_bornes
        from opt_vn import passe as vn
        R = []
        for (n, ls), v in zip(M, vu):
            if code(n, ls) and ls != v:
                ls = A._opt_asm(vn(ls), n)
                if "pp" in passes: ls = passe_bornes(A._opt_asm(passe_pp(ls, n), n), n)
                ls = A._opt_asm(vn(A._opt_asm(ls, n)), n)
            R.append((n, ls))
        return R
    A.STAT.clear(); A.REFUS.clear(); STAT.clear(); queues = not os.environ.get("V2_NO_LTO_QUEUES")
    if queues: M = ouvrir_queues(M, code, double)
    for tour in range(2):
        vu = [list(ls) for _, ls in M]
        if "arg8" in passes:
            A._T.clear(); A._T.update({n: None if n in double else A.lus(ls) for n, ls in M if n})
            M = [(n, A.passe_arg8(ls, None) if code(n, ls) else ls) for n, ls in M]
        M = A.passe_regarg(M, tout(), interdits | double)
        M = A._affiner(M); M = nettoyer(M, vu)
        if tour == 0:
            v2 = [list(ls) for _, ls in M]; M = sur_place(M, bornes, pubs, interdits | double, [0]); M = nettoyer(M, v2)
        if all(ls == v for (_, ls), v in zip(M, vu)): break
    if "idx16" in passes and not os.environ.get("V2_NO_LTO_RAM"):
        ram = ram_du_jeu(M, bornes, pubs); mod = {k: i for i, (a, b) in bornes.items() for k in range(a, b)}; vu = [list(ls) for _, ls in M]
        M = [(n, A.passe_idx16(ls, {"ram": ram[mod[k]]}) if code(n, ls) else ls) for k, (n, ls) in enumerate(M)]
        if os.environ.get("V2_LTO_TOUT"): vu = [None] * len(M)
        STAT["ram du jeu"] = sum(ls != v for (_, ls), v in zip(M, vu)); M = nettoyer(M, vu)
    if "pp" in passes:
        from opt_pp import passe_cadre
        M = [(n, passe_cadre(A.promo(ls, n), n) if code(n, ls) and ls != v else ls) for (n, ls), v in zip(M, avant)]
    if "idx16" in passes and not os.environ.get("V2_NO_LTO_RAM"): M = [(n, adresses_courtes(ls, ram[mod[k]]) if code(n, ls) else ls) for k, (n, ls) in enumerate(M)]
    if "opt_asm" in passes and not os.environ.get("V2_NO_GLOBALES"):
        import opt_globales as OG
        W = OG.Monde(M, interdits - {"_main"}, any(re.search(r"(?im)^[^;\n]*\breti\b", t) for t, c in modules if not c)); vu = [list(ls) for _, ls in M]
        M = [(n, OG.passe(ls, A.CTX, W) if code(n, ls) else ls) for n, ls in M]
        STAT["globales : fonctions"] = sum(ls != v for (_, ls), v in zip(M, vu)); STAT.update(OG.STAT); M = nettoyer(M, vu)
    if "opt_asm" in passes:
        from opt_constantes import passe as constantes
        M = [(n, constantes(ls, A.CTX) if code(n, ls) else ls) for n, ls in M]
    if "opt_asm" in passes and not os.environ.get("V2_NO_BASE"):
        import opt_base as OB
        from opt_invariants import sortir
        P = OB.plan(M, bornes, {x for x, k in collections.Counter(m.group(1) for _, ls in M for l in ls for m in [re.match(r"(_\w+):", l)] if m).items() if k > 1})
        for k, (n, ls) in enumerate(M):
            if code(n, ls):
                r = OB.passe(ls, A.CTX, P)
                if r != ls: M[k] = (n, sortir(r, A.CTX, lambda x: x))
        STAT.update(OB.STAT)
    STAT["fonctions touchees"] = sum(ls != v for (_, ls), v in zip(M, avant))
    if os.environ.get("V2_LTO_JOURNAL"):
        open(os.environ["V2_LTO_JOURNAL"], "a", encoding="utf-8").write(f"{dict(A.STAT)} {dict(STAT)}\n  refus {A.REFUS.most_common(12)}\n")
    if queues: rendre_queues(M, code)
    out = []; PRIVE = re.compile(r"\b(_\w+)__m(\d+)\b"); partage = collections.defaultdict(set)
    for i, (a, b) in bornes.items():
        for _, ls in M[a:b]:
            for l in ls:
                if "__m" in l and not DECL.match(l):
                    for x, k in PRIVE.findall(l.split(";")[0]):
                        if int(k) != i: partage[int(k)].add(x)
    STAT["noms prives partages"] = sum(map(len, partage.values()))
    for i, (t, c) in enumerate(modules):
        if not c: out.append((None, t)); continue
        a, b = bornes[i]; mien = partage[i]
        f = lambda l: PRIVE.sub(lambda m: m.group(1) if int(m.group(2)) == i and m.group(1) not in mien else m.group(0), l).split("\t;@ret ")[0]
        N = [(n and f(n), [f(l) for l in ls]) for n, ls in M[a:b]]
        if mien:
            d = ["\tpublic\t%s__m%d" % (x, i) for x in sorted(mien)]; t += "\n" + "\n".join(d) + "\n"
            q = next((j for j, l in enumerate(N[0][1]) if DECL.match(l) or re.search(r"\bsection\b", l)), len(N[0][1])); N[0] = (N[0][0], N[0][1][:q] + d + N[0][1][q:])
        out.append((N, t))
    return out

def lier_taches(taches, rendus, libs=()):
    if not os.environ.get("V2_LTO") or any(a is None for a, _ in rendus): return rendus
    c = [str(t[0]).lower().endswith(".c") for t in taches]
    N = lier([(a, x) for (a, _), x in zip(rendus, c)], [open(l, "rb").read() for l in libs])
    return [(a, info) for a, (_, info) in zip(N, rendus)]
