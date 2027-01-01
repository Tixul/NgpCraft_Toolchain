import copy
import os

from descente import garde
from integration import _Types, _IMMS
from tac_parser import Branch, Label, OperandKind as K, Quad, parse_operand

ETIQ = 2000000
_SIGNES, _NON_SIGNES = (4, 6), (3, 5, 7)

def divisions(fn, mod):
    v = os.environ.get("V2_NO_DIVISIONS", "")
    if v == "1" or v and fn.name in v.split(","):
        return None
    if not any(isinstance(it, Quad) and it.op in ("/", "%") for it in fn.body):
        return None
    T = getattr(mod, "_types_descente", None) or _Types(mod)
    mod._types_descente = T
    f, out = None, []
    deja = [it.target for it in fn.body if isinstance(it, Label) and it.target >= ETIQ]
    rang = mod.__dict__.setdefault("_rang_fn", {g.name: i for i, g in enumerate(mod.functions)})
    suite = max(deja, default=ETIQ + 1000 * rang[fn.name])

    def typ(o):
        t = T.de(fn, o) if o is not None and o.kind in (K.TEMP, K.LOCAL, K.PARAM) else None
        return None if t is None or T.scalaire(t) is None else T.base(t)
    for it in fn.body:
        n = it.a2.index if isinstance(it, Quad) and it.op in ("/", "%") and it.a2 is not None and it.a2.kind in _IMMS else None
        k = n.bit_length() - 1 if n is not None and n > 1 and not n & (n - 1) else 0
        ta, tr = (typ(it.a1), typ(it.re)) if k else (None, None)
        if k and ta in _NON_SIGNES and tr in _NON_SIGNES and T.scalaire(ta) == T.scalaire(tr) and k < 8 * T.scalaire(ta):
            f = f or _copie(fn)
            out.append(Quad(">>", it.a1, parse_operand("#U%d" % k), it.re, it.line) if it.op == "/"
                       else Quad("&", it.a1, parse_operand("#U%d" % (n - 1)), it.re, it.line))
        elif k and it.op == "/" and k <= 8 and ta in _SIGNES and tr in _SIGNES and it.re.kind == K.TEMP and it.re.raw != it.a1.raw:
            f = f or _copie(fn)
            suite += 1
            from integration import _Appelant
            tp = T.de(fn, it.a1)
            A = _Appelant(f, T, None)
            loc, t1, t2, t3, t4 = A.locale(tp), A.temp(tp), A.temp(16), A.temp(tp), A.temp(7)
            f = A.f
            o = parse_operand
            out += [Quad("=", o(loc), it.a1, o(t1), it.line), Quad("=", o(t4), o(loc), o(t4), it.line),
                    *([Quad("<", o(t4), o("#U32768"), o(t2), it.line), Branch("true", o(t2), suite)] if garde("divisions.signe") else
                      [Quad("<", o(loc), o("#0"), o(t2), it.line), Branch("false", o(t2), suite)]),
                    Quad("+=", o(loc), o("#%d" % (n - 1)), o(t3), it.line), Label(suite), Quad(">>", o(loc), o("#%d" % k), it.re, it.line)]
        else:
            out.append(it)
    if f is None:
        return None
    f.body = out
    return f

def _copie(fn):
    f = copy.copy(fn)
    f.locals, f.temps = list(fn.locals), dict(fn.temps)
    return f
