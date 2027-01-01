import copy
import os

from descente import garde
from integration import _Appelant, _ecrit, _operandes, _Types, _IMMS
from tac_parser import Branch, Call, CallArg, FuncEnd, Label, OperandKind as K, Quad, parse_operand

COEF_MIN, PAR_BOUCLE = 3, 2

def objets(fn, mod, seuls=None):
    v = os.environ.get("V2_NO_OBJETS", "")
    if v == "1" or v and fn.name in v.split(",") or fn.is_interrupt:
        return None
    if not all(isinstance(it, (Quad, Branch, Label, Call, CallArg, FuncEnd)) for it in fn.body):
        return None
    T = getattr(mod, "_types_descente", None) or _Types(mod)
    mod._types_descente = T
    corps = list(fn.body)
    ou = {it.target: k for k, it in enumerate(corps) if isinstance(it, Label)}
    adresses = {it.a1.raw for it in corps if isinstance(it, Quad) and it.op == "ADDR"}
    defs, lus = {}, {}
    for k, it in enumerate(corps):
        w = _ecrit(it)
        if w is not None and w.kind == K.TEMP:
            defs.setdefault(w.raw, []).append(k)
        for o in _operandes(it):
            if not (o is w and o.kind != K.DEREF) and not (isinstance(it, Quad) and o is it.re):
                lus.setdefault(o.raw.lstrip("*"), []).append(k)
    sauts = [(k, it.target) for k, it in enumerate(corps) if isinstance(it, Branch)]
    poses, avant, remplace, ote, apres = [], {}, {}, set(), {}
    A = _Appelant(fn, T, None)
    for e, h_lab in sauts:
        h = ou.get(h_lab)
        if h is None or h >= e or corps[e].kind == "jmp" or sum(t == h_lab for _k, t in sauts) != 1:
            continue
        if any(h <= ou.get(t, -1) <= e and not h <= k <= e for k, t in sauts) and garde("objets.entree"):
            continue
        i = _compteur(corps, h, e, fn, T, adresses, defs)
        if i is None:
            continue
        nom, pas, val = i
        groupes = {}
        for k in range(h, e):
            m = _adresse(corps, k, nom, defs, lus, T, fn)
            if m is not None:
                groupes.setdefault(m[:2], []).append((k,) + m[2:])
        n = 0
        for (sym, c), acces in sorted(groupes.items(), key=lambda z: (-len(z[1]), z[0])):
            if n >= PAR_BOUCLE or seuls is not None and (h_lab, sym) not in seuls:
                continue
            n += 1
            typ = fn.temps[int(corps[acces[0][0]].re.raw[1:])]
            p, t0, t1, t2 = A.locale(typ), A.temp(typ), A.temp(typ), A.temp(typ)
            ligne = corps[h - 1].line if isinstance(corps[h - 1], Quad) else 0
            o = parse_operand
            tete = [Quad("ADDR", o(sym), o(""), o(t0), ligne)]
            if val:
                tete.append(Quad("+", o(t0), o("#LU%d" % (c * val)), o(t1), ligne))
            tete.append(Quad("=", o(p), o(t1 if val else t0), o(A.temp(typ)), ligne))
            avant.setdefault(h, []).extend(tete)
            apres.setdefault(pas, []).append(Quad("+=", o(p), o("#LU%d" % c), o(t2), corps[pas].line))
            for k, chaine in acces:
                ote |= set(chaine)
                td = corps[k].re.raw
                u = lus.get(td, [])
                if len(u) == 1 and isinstance(corps[u[0]], Quad) and corps[u[0]].a1.raw == td and corps[u[0]].op == "+":
                    q = copy.copy(remplace.get(u[0], corps[u[0]]))
                    q.a1 = o(p)
                    remplace[u[0]] = q
                    ote.add(k)
                else:
                    remplace[k] = Quad("=", o(td), o(p), o(td), corps[k].line)
            poses.append((h_lab, sym, len(acces)))
    if not poses:
        return None
    out = []
    for k, it in enumerate(corps):
        out += avant.get(k, [])
        if k not in ote:
            out.append(remplace.get(k, it))
        out += apres.get(k, [])
    A.f.body = out
    return A.f, poses

def _compteur(corps, h, e, fn, T, adresses, defs):
    cond, br = corps[e - 1], corps[e]
    if not (isinstance(cond, Quad) and br.cond.raw == cond.re.raw and cond.a1.kind == K.LOCAL
            and (cond.op, br.kind) in (("<", "true"), (">=", "false"))):
        return None
    nom = cond.a1.raw
    t = T.de(fn, cond.a1)
    if nom in adresses or t is None or T.base(t) not in (3, 5, 7):
        return None
    b = cond.a2
    if b.kind in _IMMS:
        if not 0 < (b.index or 0) < (256 if T.scalaire(t) == 1 else 65536):
            return None
    elif b.kind in (K.TEMP, K.LOCAL, K.PARAM):
        tb = T.de(fn, b)
        if tb is None or T.scalaire(tb) != T.scalaire(t) or T.base(tb) not in (3, 5, 7):
            return None
    else:
        return None
    pas = None
    for k in range(h, e):
        w = _ecrit(corps[k])
        if w is not None and w.raw == nom:
            q = corps[k]
            if (pas is not None and garde("objets.un_pas")) or not (isinstance(q, Quad) and q.op == "+=" and q.a2.kind in _IMMS and q.a2.index == 1):
                return None
            if q.re is not None and q.re.kind == K.TEMP and any(q.re.raw == o.raw for z in corps for o in ([z.a1, z.a2] if isinstance(z, Quad) else _operandes(z)) if o is not None):
                return None
            pas = k
    if pas is None:
        return None
    for k in range(h - 1, -1, -1):
        it = corps[k]
        if isinstance(it, (Label, FuncEnd)) or isinstance(it, Branch) and it.kind == "jmp":
            return None
        w = _ecrit(it)
        if w is not None and w.raw == nom:
            if isinstance(it, Quad) and it.op == "=" and it.a2.kind in _IMMS and 0 <= (it.a2.index or 0) < 128:
                return nom, pas, it.a2.index or 0
            return None if garde("objets.depart") else (nom, pas, 0)
    return None

def _adresse(corps, k, nom, defs, lus, T, fn):
    q = corps[k]
    if not (isinstance(q, Quad) and q.op == "+" and q.re is not None and q.re.kind == K.TEMP and len(defs.get(q.re.raw, [])) == 1
            and T.scalaire(T.de(fn, q.re)) == 4 and not T.entier(T.de(fn, q.re))):
        return None

    def une(o):
        if o is None or o.kind != K.TEMP or len(defs.get(o.raw, [])) != 1 or lus.get(o.raw) is None or len(lus[o.raw]) != 1:
            return None
        d = defs[o.raw][0]
        if d >= k or any(isinstance(corps[z], (Label, Branch, FuncEnd)) for z in range(d, k)):
            return None
        return d if isinstance(corps[d], Quad) else None
    a, m = une(q.a1), une(q.a2)
    if a is None or m is None or corps[a].op != "ADDR" or corps[a].a1.kind != K.SYMBOL:
        return None
    qm = corps[m]
    if qm.op not in ("*", "<<") or qm.a2.kind not in _IMMS or T.scalaire(T.de(fn, qm.re)) < 2:
        return None
    c = (qm.a2.index or 0) if qm.op == "*" else 1 << (qm.a2.index or 0)
    if not COEF_MIN <= c < 256:
        return None
    chaine = [a, m]
    if qm.a1.raw != nom:
        s = une(qm.a1)
        if s is None or corps[s].op != "=" or corps[s].a2.raw != nom or T.scalaire(T.de(fn, corps[s].a1)) < 2:
            return None
        chaine.append(s)
    if any((w := _ecrit(corps[z])) is not None and w.raw == nom for z in range(min(chaine), k)):
        return None
    return corps[a].a1.raw, c, chaine
