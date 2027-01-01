from __future__ import annotations

import copy
import os
import re

from tac_parser import Branch, Call, CallArg, FuncEnd, InlineAsm, Label, LocalDecl, OperandKind as K, Quad, \
    parse_operand

POIDS_MAX = 24
TOTAL_MAX = 160
GROS_MAX, GROS_TOTAL, GROS_COPIE = 400, 500, 90
ETIQ_PARTIELLE = 100000
OCTETS_APPEL = 4
OCTETS_BOUCLE = 32
_IMMS = (K.IMM_RAW, K.IMM_U, K.IMM_L, K.IMM_LU)
_VREG = re.compile(r"^(\**)([TIP])(\d+)$")
_COMPARE = {"==": lambda a, b: a == b, "!=": lambda a, b: a != b, "<": lambda a, b: a < b, "<=": lambda a, b: a <= b,
            ">": lambda a, b: a > b, ">=": lambda a, b: a >= b}
_CALCUL = {"+": lambda a, b: a + b, "-": lambda a, b: a - b, "*": lambda a, b: a * b, "&": lambda a, b: a & b,
           "|": lambda a, b: a | b, "^": lambda a, b: a ^ b, "<<": lambda a, b: a << b if b < 16 else -1,
           ">>": lambda a, b: a >> b if b < 16 else -1}

class Refus(Exception):
    pass

def _coupe(nom):
    v = os.environ.get("V2_NO_INTEGRATION", "")
    return v == "1" or (bool(v) and nom in v.split(","))

def _ecrit(it):
    if isinstance(it, Quad):
        if it.op == "=" or (it.op.endswith("=") and it.op not in _COMPARE):
            return it.a1
        return it.re
    if isinstance(it, Call):
        return it.result
    return None

def _operandes(it):
    if isinstance(it, Quad):
        return [o for o in (it.a1, it.a2, it.re) if o is not None]
    if isinstance(it, Branch):
        return [it.cond] if it.cond is not None else []
    if isinstance(it, CallArg):
        return [it.arg]
    if isinstance(it, Call):
        return [o for o in (it.result, it.callee) if o is not None]
    return []

class _Types:
    def __init__(self, mod):
        from module_asm import _size_of
        self.mod, self._t = mod, _size_of
        self.globales = {g.name.lstrip("@"): g.type_ for g in mod.globals}

    def base(self, t):
        vus = set()
        while t not in vus and (t in self.mod.typedefs or t in self.mod.qualified_types):
            vus.add(t)
            t = self.mod.typedefs.get(t) or self.mod.qualified_types.get(t)
        return t

    def scalaire(self, t):
        if t is None:
            return None
        b = self.base(t)
        if b in self.mod.ptr_types or 17 <= b <= 25:
            return 4
        if b in self.mod.array_types or b in self.mod.bitfield_types or any(s.sid == b for s in self.mod.structs):
            return None
        return {2: 1, 3: 1, 4: 2, 5: 2, 6: 2, 7: 2, 8: 4, 9: 4, 16: 1}.get(b)

    def entier(self, t):
        b = self.base(t)
        return b not in self.mod.ptr_types and not 17 <= b <= 25

    def de(self, fn, o):
        if o.kind == K.TEMP:
            return fn.temps.get(o.index)
        if o.kind == K.LOCAL:
            return next((l.type_ for l in fn.locals if l.index == o.index), None)
        if o.kind == K.PARAM:
            return fn.params[o.index - 1].type_ if o.index <= len(fn.params) else None
        if o.kind == K.SYMBOL:
            return self.globales.get(o.name)
        return None

def _nettoyer(corps):
    while True:
        out, mort = [], False
        for it in corps:
            if isinstance(it, Label):
                mort = False
            if not mort:
                out.append(it)
            if isinstance(it, FuncEnd) or (isinstance(it, Branch) and it.kind == "jmp"):
                mort = True
        vises = {it.target for it in out if isinstance(it, Branch)}
        out = [it for it in out if not (isinstance(it, Label) and it.target not in vises)]
        fin = []
        for i, it in enumerate(out):
            if isinstance(it, Branch) and it.kind == "jmp":
                j = i + 1
                while j < len(out) and isinstance(out[j], Label) and out[j].target != it.target:
                    j += 1
                if j < len(out) and isinstance(out[j], Label):
                    continue
            fin.append(it)
        if len(fin) == len(corps):
            return fin
        corps = fin

def _candidate(fn, T, gros=False):
    if fn.is_interrupt or fn.static_consts or _coupe(fn.name):
        return False
    corps = _nettoyer(list(fn.body))
    n = sum(1 for it in corps if not isinstance(it, (Label, FuncEnd)))
    if not n or n > (GROS_MAX if gros else 3 * POIDS_MAX):
        return False
    if any(T.scalaire(p.type_) is None for p in fn.params):
        return False
    vus = set()
    for it in corps:
        if isinstance(it, InlineAsm) or (isinstance(it, (Call, CallArg)) and not gros):
            return False
        if isinstance(it, Label):
            vus.add(it.target)
        elif isinstance(it, Branch) and it.target in vus and not gros:
            return False
        for k, o in enumerate(_operandes(it)):
            while o.kind == K.DEREF and o.base is not None:
                o = o.base
            if o.kind == K.SYMBOL and re.match(r"S\d+$|__|(X?(WA|BC|DE|HL|I[XYZ]))$", o.name or ""):
                return False
            if o.kind == K.RETREG and not (isinstance(it, Quad) and it.op == "=" and k == 0):
                return False
    return True

def _imm(o, taille):
    if o.kind in _IMMS and o.index is not None and 0 <= o.index <= (127 if taille == 1 else 32767):
        return o.index
    return None

def _propager(corps, const, temps, T):
    const = dict(const)
    defs = {}
    for it in corps:
        w = _ecrit(it)
        if w is not None and w.kind == K.TEMP:
            defs[w.raw] = defs.get(w.raw, 0) + 1
    change = True
    while change:
        change = False
        out = []
        for it in corps:
            if isinstance(it, Branch) and it.cond is not None and it.cond.raw in const:
                vrai = const[it.cond.raw] != 0
                if vrai == (it.kind == "true"):
                    out.append(Branch("jmp", None, it.target))
                change = True
                continue
            if isinstance(it, (Call, CallArg)) and any(o.raw.lstrip("*") in const for o in _operandes(it)):
                raise Refus("constante passée à un appel")
            if isinstance(it, Quad):
                for o in _operandes(it):
                    b = o
                    while b.kind == K.DEREF and b.base is not None:
                        b = b.base
                    if b is not o and b.raw in const:
                        raise Refus("constante déréférencée")
                r = lambda o: parse_operand("#%d" % const[o.raw]) if o is not None and o.raw in const else o
                if it.op == "=":
                    n = Quad("=", it.a1, r(it.a2), it.re, it.line)
                    dest, val = it.a1, n.a2
                    taille = T.scalaire(temps.get(dest.index)) if dest.kind == K.TEMP else None
                    v = _imm(val, taille) if taille else None
                elif it.op.endswith("=") and it.op not in _COMPARE:
                    n, dest, v = Quad(it.op, it.a1, r(it.a2), it.re, it.line), it.a1, None
                else:
                    n = Quad(it.op, r(it.a1), r(it.a2), it.re, it.line)
                    dest, v = it.re, None
                    if n.a1.kind in _IMMS and (n.a2 is None or n.a2.kind == K.EMPTY or n.a2.kind in _IMMS):
                        taille = T.scalaire(temps.get(dest.index)) if dest.kind == K.TEMP else None
                        a, b = _imm(n.a1, 2), _imm(n.a2, 2) if n.a2 is not None else None
                        if taille is None or a is None or b is None:
                            raise Refus("constantes non pliables")
                        if it.op in _COMPARE:
                            v = int(_COMPARE[it.op](a, b))
                        elif it.op in _CALCUL:
                            v = _CALCUL[it.op](a, b)
                            if not 0 <= v <= (127 if taille == 1 else 32767):
                                raise Refus("résultat hors plage")
                        else:
                            raise Refus("opération non pliable")
                if v is not None and dest.kind == K.TEMP and defs.get(dest.raw) == 1:
                    const[dest.raw] = v
                    change = True
                    continue
                if v is not None and it.op != "=":
                    n = Quad("=", dest, parse_operand("#%d" % v), dest, it.line)
                out.append(n)
                continue
            out.append(it)
        corps = _nettoyer(out)
    return corps

class _Appelant:
    def __init__(self, fn, T, label):
        self.f = copy.copy(fn)
        self.f.locals, self.f.temps = list(fn.locals), dict(fn.temps)
        self.T, self.label = T, label
        self.n_local = max([l.index for l in fn.locals] + [0])
        self.n_temp = max(list(fn.temps) + [0])
        self.ajoute = 0
        self.sites = []
        self.gros = False

    def temp(self, typ):
        self.n_temp += 1
        self.f.temps[self.n_temp] = typ
        return "T%d" % self.n_temp

    def locale(self, typ, size=1, nom="__il"):
        self.n_local += 1
        self.f.locals.append(LocalDecl(self.n_local, f"{nom}{self.n_local}", typ, size, 1))
        return "I%d" % self.n_local

def _adresse_simple(corps, arg, pos, fin, adresses, T, f):
    if arg.kind != K.TEMP or os.environ.get("V2_NO_ADRESSE_REFAITE"):
        return None
    d = None
    for i, it in enumerate(corps):
        w = _ecrit(it)
        if w is not None and w.raw == arg.raw:
            if d is not None:
                return None
            d = i
        elif i != pos and any(o.raw.lstrip("*") == arg.raw for o in _operandes(it)):
            return None
    if d is None or d >= pos or not isinstance(corps[d], Quad) or any(isinstance(corps[i], (Label, Branch)) for i in range(d, pos)):
        return None
    q = corps[d]
    if q.op == "ADDR":
        return d if q.a1.kind == K.SYMBOL else None
    if q.op != "+" or q.a1.kind not in (K.LOCAL, K.PARAM) or q.a2 is None or q.a2.kind not in _IMMS or q.a1.raw in adresses \
            or T.scalaire(T.de(f, q.a1)) != 4 or T.entier(T.de(f, q.a1)):
        return None
    if any((w := _ecrit(corps[i])) is not None and w.raw == q.a1.raw for i in range(d, fin)):
        return None
    return d

def _etranger(o):
    if o is None or not _VREG.match(o.raw):
        return copy.copy(o)
    c = copy.copy(o)
    c.raw = "@@" + o.raw
    return c

def _refaire_adresses(corps, refaire, g):
    out, n = [], [max(list(g.temps) + [0])]
    g.temps = dict(g.temps)

    def calcul(raw, dest):
        q = refaire[raw]
        return Quad(q.op, _etranger(q.a1), _etranger(q.a2), dest, q.line)
    for it in corps:
        touche = [o for o in _operandes(it) if o.raw.lstrip("*") in refaire]
        if not touche:
            out.append(it)
            continue
        if isinstance(it, Quad) and it.op == "=" and it.a1.kind == K.TEMP and it.a2.raw in refaire:
            out.append(calcul(it.a2.raw, copy.copy(it.a1)))
            continue
        neufs = {}
        for o in touche:
            raw = o.raw.lstrip("*")
            if raw not in neufs:
                n[0] += 1
                g.temps[n[0]] = g.params[int(raw[1:]) - 1].type_
                neufs[raw] = "T%d" % n[0]
                out.append(calcul(raw, parse_operand(neufs[raw])))
        rem = lambda o: o if o is None or o.raw.lstrip("*") not in neufs else \
            parse_operand("*" * (len(o.raw) - len(o.raw.lstrip("*"))) + neufs[o.raw.lstrip("*")])
        c = copy.copy(it)
        for champ in ("a1", "a2", "re", "cond", "arg", "result", "callee"):
            if getattr(c, champ, None) is not None:
                setattr(c, champ, rem(getattr(c, champ)))
        out.append(c)
    return out

def _greffer(A, corps_fn, deb, fin, args, g):
    T, call = A.T, corps_fn[fin]
    g = copy.copy(g)
    corps = _nettoyer(list(g.body))
    ecrits, adresses = set(), set()
    for it in corps:
        w = _ecrit(it)
        if w is not None:
            ecrits.add(w.raw)
        if isinstance(it, Quad) and it.op == "ADDR":
            adresses.add(it.a1.raw)
    adresses_app = {it.a1.raw for it in corps_fn if isinstance(it, Quad) and it.op == "ADDR"}
    const, subst, copies, refaire, otes = {}, {}, {}, {}, set()
    for k, pos in args.items():
        p, arg = g.params[k - 1], corps_fn[pos].arg
        raw, tp = "P%d" % k, T.scalaire(p.type_)
        ro = raw not in ecrits and raw not in adresses
        lu = any(raw == o.raw.lstrip("*") for it in corps for o in _operandes(it))
        if arg.kind in _IMMS:
            v = _imm(arg, tp)
            if ro and v is not None and T.entier(p.type_):
                const[raw] = v
                continue
        else:
            ta = T.scalaire(T.de(A.f, arg))
            if ta is None or ta < tp:
                raise Refus("argument plus étroit que le paramètre")
            if ro and tp == 4 and (d := _adresse_simple(corps_fn, arg, pos, fin, adresses_app, T, A.f)) is not None:
                refaire[raw] = corps_fn[d]
                otes.add(d)
                continue
            if ro and arg.kind in (K.LOCAL, K.PARAM) and arg.raw not in adresses_app \
                    and T.base(T.de(A.f, arg)) == T.base(p.type_) \
                    and not any((w := _ecrit(corps_fn[j])) is not None and w.raw == arg.raw
                                for j in range(pos, fin)):
                subst[raw] = arg.raw
                continue
        if lu or raw in ecrits:
            copies[raw] = (pos, p.type_, arg)
        elif arg.kind == K.SYMBOL:
            raise Refus("lecture de globale à garder")
    if const:
        try:
            corps = _propager(corps, const, g.temps, T)
        except Refus:
            for raw in const:
                k = int(raw[1:])
                copies[raw] = (args[k], g.params[k - 1].type_, corps_fn[args[k]].arg)
            const = {}
    if refaire:
        corps = _refaire_adresses(corps, refaire, g)
    poids = sum(1 for it in corps if not isinstance(it, (Label, FuncEnd)))
    if poids > (GROS_MAX if A.gros else POIDS_MAX) or A.ajoute + poids > (GROS_TOTAL if A.gros else TOTAL_MAX):
        raise Refus("corps trop gros")
    if not corps or not isinstance(corps[-1], (FuncEnd, Branch)):
        raise Refus("fin de corps inattendue")
    noms = dict(subst)
    for raw, (_pos, typ, _a) in copies.items():
        noms[raw] = A.locale(typ)
    for l in g.locals:
        noms["I%d" % l.index] = A.locale(l.type_, l.size)

    def ren(o):
        if o is None:
            return None
        if o.raw.startswith("@@"):
            return parse_operand(o.raw[2:])
        m = _VREG.match(o.raw)
        if not m:
            return copy.copy(o)
        r = m.group(2) + m.group(3)
        if r not in noms:
            if m.group(2) != "T":
                raise Refus("opérande inconnue " + r)
            noms[r] = A.temp(g.temps.get(int(m.group(3))))
        return parse_operand(m.group(1) + noms[r])

    etiq = {}

    def lab(n):
        if n not in etiq:
            etiq[n] = A.label()
        return etiq[n]

    tr = call.result if call.result is not None and call.result.kind == K.TEMP else None
    tr_lu = tr is not None and any(tr.raw == o.raw.lstrip("*") for it in corps_fn if it is not call
                                   for o in _operandes(it))
    ligne = getattr(call, "ligne_c", 0) or 0
    droit = not any(isinstance(it, (Label, Branch)) for it in corps)
    if tr is not None and (T.scalaire(A.f.temps.get(tr.index)) or 0) < 4 \
            and any(isinstance(it, Quad) and it.op.rstrip("=") in ("*", "<<") for it in corps):
        droit = False
    res_loc, sortie, neuf = None, None, []
    for i, it in enumerate(corps):
        if isinstance(it, FuncEnd):
            if i != len(corps) - 1:
                sortie = sortie or A.label()
                neuf.append(Branch("jmp", None, sortie))
        elif isinstance(it, Label):
            neuf.append(Label(lab(it.target)))
        elif isinstance(it, Branch):
            neuf.append(Branch(it.kind, ren(it.cond) if it.cond is not None else None, lab(it.target)))
        elif isinstance(it, CallArg):
            c2 = copy.copy(it)
            c2.arg = ren(it.arg)
            neuf.append(c2)
        elif isinstance(it, Call):
            c2 = copy.copy(it)
            c2.result, c2.callee = ren(it.result), ren(it.callee)
            neuf.append(c2)
        elif it.op == "=" and it.a1.kind == K.RETREG:
            typ = g.temps.get(it.re.index) if it.re is not None and it.re.kind == K.TEMP else None
            if T.scalaire(typ) is None:
                raise Refus("type rendu")
            if not tr_lu:
                if it.a2.kind in (K.SYMBOL, K.DEREF):
                    neuf.append(Quad("=", parse_operand(A.locale(typ)), ren(it.a2), ren(it.re), ligne))
                continue
            if T.scalaire(typ) != T.scalaire(A.f.temps.get(tr.index)):
                raise Refus("largeur rendue")
            if droit:
                neuf.append(Quad("=", copy.copy(tr), ren(it.a2), copy.copy(tr), ligne))
                res_loc = True
            else:
                res_loc = res_loc or A.locale(typ, nom="__ir")
                neuf.append(Quad("=", parse_operand(res_loc), ren(it.a2), ren(it.re), ligne))
        else:
            neuf.append(Quad(it.op, ren(it.a1), ren(it.a2), ren(it.re), ligne))
    if tr_lu and res_loc is None:
        raise Refus("résultat lu, jamais rendu")
    if sortie is not None:
        neuf.append(Label(sortie))
    if tr_lu and not droit:
        neuf.append(Quad("=", copy.copy(tr), parse_operand(res_loc), copy.copy(tr), ligne))
    par_pos = {pos: (raw, typ, arg) for raw, (pos, typ, arg) in copies.items()}
    tete = []
    positions = set(args.values())
    for j in range(deb, fin):
        if j in otes:
            continue
        if j not in positions:
            tete.append(corps_fn[j])
        elif j in par_pos:
            raw, typ, arg = par_pos[j]
            tete.append(Quad("=", parse_operand(noms[raw]), copy.copy(arg), parse_operand(A.temp(typ)), ligne))
    A.ajoute += len(neuf) + len(copies)
    A.sites.append((g.name, poids, id(call) in A.boucles))
    return tete + neuf

def _test_direct(neuf, corps, fin, call, label, f, T):
    if os.environ.get("V2_NO_TEST_DIRECT") or call.result is None or call.result.kind != K.TEMP or fin + 2 >= len(corps):
        return neuf, 0
    tr, q, br = call.result.raw, corps[fin + 1], corps[fin + 2]
    if not (isinstance(q, Quad) and q.op in ("==", "!=") and q.a1.raw == tr and q.a2.kind in _IMMS and q.a2.index == 0
            and isinstance(br, Branch) and br.kind in ("true", "false") and br.cond.raw == q.re.raw and q.re.kind == K.TEMP):
        return neuf, 0
    if any(o.raw.lstrip("*") in (tr, q.re.raw) for j, it in enumerate(corps) if j not in (fin, fin + 1, fin + 2) for o in _operandes(it)):
        return neuf, 0
    if len(neuf) < 2 or not (isinstance(neuf[-1], Quad) and neuf[-1].op == "=" and neuf[-1].a1.raw == tr
                             and neuf[-1].a2.kind == K.LOCAL and isinstance(neuf[-2], Label)):
        return neuf, 0
    ires, sortie = neuf[-1].a2.raw, neuf[-2].target
    from descente import garde
    larg = T.scalaire(T.de(f, neuf[-1].a2))
    if larg is None:
        return neuf, 0
    masque = (1 << 8 * larg) - 1 if garde("test_direct.largeur") else -1
    pris = lambda v: ((v != 0) == (q.op == "!=")) == (br.kind == "true")
    out, suite, n = [], None, len(neuf) - 2
    k = 0
    while k < n:
        it = neuf[k]
        suivant = neuf[k + 1]
        va = isinstance(suivant, Label) and suivant.target == sortie or \
            isinstance(suivant, Branch) and suivant.kind == "jmp" and suivant.target == sortie
        if isinstance(it, Quad) and it.op == "=" and it.a1.raw == ires and it.a2.kind in _IMMS and va:
            if pris(it.a2.index & masque):
                out.append(Branch("jmp", None, br.target))
            else:
                suite = suite or label()
                out.append(Branch("jmp", None, suite))
            k += 1 if isinstance(suivant, Label) else 2
            continue
        out.append(it)
        k += 1
    if len(out) == n and suite is None and not any(isinstance(a, Branch) and a.target == br.target for a in out):
        return neuf, 0
    if any(isinstance(it, Branch) and it.target == sortie for it in out) or \
            not (out and isinstance(out[-1], (FuncEnd, Branch)) and getattr(out[-1], "kind", "jmp") == "jmp"):
        out += [neuf[-2], neuf[-1], q, br]
    if suite is not None:
        out.append(Label(suite))
    return _nettoyer_local(out, br.target), 2

def _nettoyer_local(items, dehors):
    out = []
    for k, it in enumerate(items):
        if isinstance(it, Branch) and it.kind == "jmp" and k + 1 < len(items) and isinstance(items[k + 1], Label) \
                and items[k + 1].target == it.target:
            continue
        out.append(it)
    return out

def _arguments(corps, fin, n):
    args, j, k = {}, fin - 1, 1
    while k <= n:
        if j < 0 or not isinstance(corps[j], (Quad, CallArg)):
            return None
        if isinstance(corps[j], CallArg):
            args[k] = j
            k += 1
        j -= 1
    return args

def _appels_en_boucle(corps):
    ou = {it.target: i for i, it in enumerate(corps) if isinstance(it, Label)}
    out = set()
    for j, it in enumerate(corps):
        if isinstance(it, Branch) and ou.get(it.target, j) < j:
            out |= {id(x) for x in corps[ou[it.target]:j] if isinstance(x, Call)}
    return out

def _integrer_fonction(fn, bonnes, T, label, leger=False, gros=False):
    A = _Appelant(fn, T, label)
    A.gros = gros
    A.boucles = _appels_en_boucle(fn.body)
    corps, i = list(fn.body), 0
    while i < len(corps):
        it = corps[i]
        g = bonnes.get(it.target.lstrip("@")) if isinstance(it, Call) and it.callee is None else None
        if g is None or g.name == fn.name:
            i += 1
            continue
        args = _arguments(corps, i, len(g.params))
        taille = sum(max(2, T.scalaire(p.type_)) for p in g.params)
        if args is None or taille != it.arg_bytes:
            i += 1
            continue
        deb = min(args.values()) if args else i
        garde = (list(A.f.locals), dict(A.f.temps), A.n_local, A.n_temp, A.ajoute)
        try:
            neuf = _greffer(A, corps, deb, i, args, g)
            if leger and A.sites[-1][1] > (12 if A.sites[-1][2] else 2 + len(g.params)):
                A.sites.pop()
                raise Refus("corps trop gros pour cet essai")
        except Refus:
            A.f.locals, A.f.temps, A.n_local, A.n_temp, A.ajoute = garde
            i += 1
            continue
        if gros:
            neuf, saut = _test_direct(neuf, corps, i, it, label, A.f, T)
        else:
            saut = 0
        corps[deb:i + 1 + saut] = neuf
        i = deb + len(neuf)
    if not A.sites:
        return None
    A.f.body = corps
    return A.f, A.sites

def integrer_module(mod):
    if _coupe("") or any(p.kind == "N" and p.args[:1] == ["0"] for p in mod.pragmas):
        return {}
    T = _Types(mod)
    bonnes = {}
    for fn in mod.functions:
        if _candidate(fn, T):
            bonnes["_" + fn.name] = fn
    if not bonnes:
        return {}
    haut = [max([it.target for fn in mod.functions for it in fn.body if isinstance(it, (Label, Branch))] + [0])]
    if haut[0] > 40000:
        return {}

    def label():
        haut[0] += 1
        return haut[0]
    out = {}
    for fn in mod.functions:
        if _coupe(fn.name) or fn.name not in os.environ.get("V2_INTEGRATION_SEULE", fn.name).split(","):
            continue
        essais = [r for r in (_integrer_fonction(fn, bonnes, T, label),) if r is not None]
        if essais:
            r = _integrer_fonction(fn, bonnes, T, label, leger=True)
            if r is not None and len(r[1]) < len(essais[0][1]):
                essais.append(r)
            out[fn.name] = [(f, s, sum(OCTETS_BOUCLE if b else OCTETS_APPEL for _n, _p, b in s)) for f, s in essais]
    if not os.environ.get("V2_NO_INTEGRATION_GROS"):
        _grosses(mod, T, bonnes, label, out)
    return out if haut[0] < 50000 else {}

def _statique(fn):
    from backend import _label_sclass
    return _label_sclass(fn.label_line) == 5

def _grosses(mod, T, petites, label, out):
    sites, noms = {}, {"_" + f.name: f for f in mod.functions}
    for f in mod.functions:
        for it in f.body:
            if isinstance(it, Call) and it.callee is None:
                sites.setdefault(it.target.lstrip("@"), []).append(f.name)
    choix = {}
    for n, s in sites.items():
        g = noms.get(n)
        if g is None or not _statique(g) or n[1:] in s or not _candidate(g, T, gros=True):
            continue
        items = sum(1 for it in g.body if not isinstance(it, (Label, FuncEnd)))
        if len(s) == 1 or (len(s) <= 3 and items <= GROS_COPIE):
            choix[n] = g
    fait, encours = {}, set()

    def version(f):
        if f.name in fait:
            return fait[f.name]
        if f.name in encours:
            raise Refus("récursion")
        encours.add(f.name)
        bonnes, dedans = dict(petites), {}
        for it in f.body:
            n = it.target.lstrip("@") if isinstance(it, Call) and it.callee is None else None
            if n in choix and n not in dedans:
                try:
                    v, d = version(choix[n])
                except Refus:
                    continue
                bonnes[n], dedans[n] = v, d + [n]
        r = _integrer_fonction(f, bonnes, T, label, gros=True) if dedans else None
        encours.discard(f.name)
        if r is None or not any("_" + s[0] in dedans for s in r[1]):
            fait[f.name] = (f, [])
        else:
            tous = [x for s in r[1] for x in dedans.get("_" + s[0], [])]
            fait[f.name] = (r[0], list(dict.fromkeys(tous)))
        return fait[f.name]
    for f in mod.functions:
        if f.is_interrupt or _coupe(f.name):
            continue
        try:
            v, d = version(f)
        except Refus:
            continue
        if d:
            out.setdefault(f.name, []).insert(0, (v, Gros(d), None))
    mod._grosses_noms = set(choix)
    rang = {f.name: i for i, f in enumerate(mod.functions)}

    def partielle(f, gardees):
        suite = [ETIQ_PARTIELLE + 4000 * rang[f.name]]

        def neuve():
            suite[0] += 1
            return suite[0]
        bonnes, dedans = {} if not petites else dict(petites), {}
        for n in gardees:
            v, d = fait.get(n.lstrip("_")) or (choix[n], [])
            bonnes[n], dedans[n] = v, d + [n]
        try:
            r = _integrer_fonction(f, bonnes, T, neuve, gros=True)
        except Refus:
            return None
        if r is None or {"_" + s[0] for s in r[1]} & set(dedans) != set(gardees):
            return None
        return r[0], Gros(dict.fromkeys(x for n in gardees for x in dedans[n]))
    mod._grosses_partielle = partielle
    mod._grosses_directes = lambda f: [n for n in dict.fromkeys(it.target.lstrip("@") for it in f.body
                                                                if isinstance(it, Call) and it.callee is None) if n in choix]

class Gros(list):
    pass
