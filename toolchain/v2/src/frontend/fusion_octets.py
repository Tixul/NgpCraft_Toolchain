import dataclasses
import os
from .ast_nodes import (ArrayIndex, ArrayType, BinaryOp, Cast, Expr, Identifier, IntLiteral, IntType, MemberAccess, PtrType,
                        Sizeof, UnaryOp)

STAT = {"fusions": 0}

def _pur(e):
    if isinstance(e, IntLiteral):
        return True
    if isinstance(e, Identifier):
        s = getattr(e, "_sym", None)
        return s is not None and "volatile" not in getattr(s.type, "qualifiers", ())
    if isinstance(e, ArrayIndex):
        return _pur(e.array) and _pur(e.index)
    if isinstance(e, MemberAccess):
        return _pur(e.obj)
    if isinstance(e, Cast):
        return _pur(e.operand)
    if isinstance(e, BinaryOp):
        return e.op not in ("&&", "||") and _pur(e.left) and _pur(e.right)
    if isinstance(e, UnaryOp):
        return e.op in ("*", "&", "-", "~", "+") and _pur(e.operand)
    return False

def _meme_type(a, b):
    return type(a) is type(b) and (not isinstance(a, IntType) or (a.nbytes, a.signed) == (b.nbytes, b.signed)) \
        and (not isinstance(a, PtrType) or _meme_type(a.target, b.target)) and isinstance(a, (IntType, PtrType))

def _meme(a, b):
    if type(a) is not type(b):
        return False
    if isinstance(a, IntLiteral):
        return a.value == b.value
    if isinstance(a, Identifier):
        return a._sym is b._sym
    if isinstance(a, ArrayIndex):
        return _meme(a.array, b.array) and _meme(a.index, b.index)
    if isinstance(a, MemberAccess):
        return a.field == b.field and a.arrow == b.arrow and _meme(a.obj, b.obj)
    if isinstance(a, Cast):
        return _meme_type(a.target_type, b.target_type) and _meme(a.operand, b.operand)
    if isinstance(a, BinaryOp):
        return a.op == b.op and _meme(a.left, b.left) and _meme(a.right, b.right)
    if isinstance(a, UnaryOp):
        return a.op == b.op and _meme(a.operand, b.operand)
    return False

def _separe(i):
    if isinstance(i, IntLiteral):
        return None, i.value
    if isinstance(i, BinaryOp) and i.op in ("+", "-") and isinstance(i.right, IntLiteral):
        v, c = _separe(i.left)
        return v, c + (i.right.value if i.op == "+" else -i.right.value)
    if isinstance(i, BinaryOp) and i.op == "+" and isinstance(i.left, IntLiteral):
        v, c = _separe(i.right)
        return v, c + i.left.value
    return i, 0

def _octet(g, e):
    if isinstance(e, ArrayIndex):
        base, ind = e.array, e.index
    elif isinstance(e, UnaryOp) and e.op == "*":
        base, ind = e.operand, None
        if isinstance(base, BinaryOp) and base.op == "+" and isinstance(g._expr_type(base.left), (PtrType, ArrayType)):
            base, ind = base.left, base.right
    else:
        return None
    if not _pur(e):
        return None
    tb = g._expr_type(base)
    el = tb.target if isinstance(tb, PtrType) else tb.element if isinstance(tb, ArrayType) else None
    if type(el) is not IntType or el.nbytes != 1 or el.signed or "volatile" in el.qualifiers or "volatile" in tb.qualifiers:
        return None
    v, c = _separe(ind) if ind is not None else (None, 0)
    if v is not None:
        t = g._expr_type(ind)
        if not isinstance(t, IntType) or t.nbytes < 2 or getattr(g._expr_type(v), "nbytes", 1) < 2:
            return None
    return base, v, c, e

def _nu(e):
    while isinstance(e, Cast) and type(e.target_type) is IntType and (e.target_type.nbytes >= 2 or not e.target_type.signed):
        e = e.operand
    return e

def _essai(g, e):
    if e.op not in ("|", "+", "^"):
        return None
    for bas, haut in ((e.left, e.right), (e.right, e.left)):
        h = haut
        while isinstance(h, Cast) and type(h.target_type) is IntType and h.target_type.nbytes == 2:
            h = h.operand
        if not (isinstance(h, BinaryOp) and h.op == "<<" and isinstance(h.right, IntLiteral) and h.right.value == 8
                and isinstance(h.left, Cast) and type(h.left.target_type) is IntType and h.left.target_type.nbytes >= 2):
            continue
        H, B = _octet(g, _nu(h.left)), _octet(g, _nu(bas))
        if H is None or B is None or H[2] != B[2] + 1 or not _meme(H[0], B[0]):
            continue
        if (H[1] is None) != (B[1] is None) or H[1] is not None and not _meme(H[1], B[1]):
            continue
        te, th = g._expr_type(e), g._expr_type(haut)
        if type(te) is not IntType or type(th) is not IntType or te.nbytes < 2:
            continue
        if te.nbytes == 4 and th.nbytes == 2 and th.signed:
            continue
        pos = dict(line=e.line, col=e.col)
        if B[1] is None and B[2] == 0 and isinstance(g._expr_type(B[0]), PtrType):
            adr = B[0]
        elif isinstance(B[3], ArrayIndex):
            adr = UnaryOp(op="&", operand=B[3], **pos)
        else:
            adr = B[3].operand
        mot = IntType(nbytes=2, signed=False, kind="short", qualifiers=frozenset({"const"}))
        n = UnaryOp(op="*", operand=Cast(target_type=PtrType(target=mot), operand=adr, **pos), **pos)
        STAT["fusions"] += 1
        return Cast(target_type=IntType(nbytes=te.nbytes, signed=te.signed, kind=te.kind, typedef_alias=te.typedef_alias), operand=n, **pos)
    return None

def passer(g, noeud):
    if isinstance(noeud, list):
        for k, x in enumerate(noeud):
            r = passer(g, x)
            if r is not x:
                noeud[k] = r
        return noeud
    if isinstance(noeud, tuple) or not dataclasses.is_dataclass(noeud) or isinstance(noeud, Sizeof):
        return noeud
    for f in dataclasses.fields(noeud):
        if f.name in ("type", "target_type", "line", "col"):
            continue
        x = getattr(noeud, f.name)
        if isinstance(x, list) or dataclasses.is_dataclass(x):
            r = passer(g, x)
            if r is not x:
                setattr(noeud, f.name, r)
    if type(noeud) is BinaryOp:
        r = _essai(g, noeud)
        if r is not None:
            return r
    return noeud

def fusionner(g, fn):
    if os.environ.get("V2_NO_FUSION_OCTETS") or getattr(fn, "body", None) is None:
        return
    passer(g, fn.body)
