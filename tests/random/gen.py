import random

TYPES = {
    "u8": ("unsigned char", 1, False), "s8": ("signed char", 1, True),
    "u16": ("unsigned short", 2, False), "s16": ("short", 2, True),
    "u32": ("unsigned long", 4, False), "s32": ("long", 4, True),
}
NOMS = list(TYPES)
NON_SIGNE = {1: "u8", 2: "u16", 4: "u32"}
CONSTS = [0, 1, 2, 3, 5, 7, 0x7F, 0x80, 0xFF, 0x100, 0x1234, 0x7FFF, 0x8000, 0xFFFF,
          0x10000, 0x12345, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0xDEADBEEF]
PTR_MIN = 100000
NG = 4
NA = 4

def c(t):
    return TYPES[t][0]

def lit(v):
    return f"{v:#x}UL" if v > 0xFFFF else (f"{v:#x}U" if v > 0x7FFF else str(v))

class Gen:
    def __init__(self, graine, nfonc=8, prof=3, indice_octet=False):
        self.r = random.Random(graine)
        self.nfonc, self.prof = nfonc, prof
        self.ix = "(unsigned char)" if indice_octet else ""
        self.zone_grise = isinstance(graine, int) and graine >= 5540
        self.pointeurs = isinstance(graine, int) and graine >= PTR_MIN

    CHAMPS = [("a", "u8"), ("b", "u16"), ("c", "s8"), ("d", "s32"), ("e[{}]", "u8"), ("f", "s16")]

    def acces_ptr(self, ctx):
        n, t = self.r.choice(ctx["q"])
        if t == "S":
            ch, tc = self.r.choice(self.CHAMPS)
            return f"{n}->{ch.format(f'({self.expr(ctx, 1)}) & 1')}", tc
        k = self.r.random()
        if k < 0.35:
            return f"(*{n})", t
        return f"{n}[{'1' if k < 0.6 else f'({self.expr(ctx, 1)}) & 1'}]", t

    def valeur_ptr(self, ctx, t):
        def base():
            k = self.r.random()
            if t == "S":
                return ("s_t" if k < 0.3 else "&s_t[1]" if k < 0.5 else f"&s_t[({self.expr(ctx, 1)}) & 1]")
            lig = self.r.choice(["0", "1", "2", f"({self.expr(ctx, 1)}) & 1"])
            return (f"m_{t}[{lig}]" if k < 0.5 else f"&m_{t}[{lig}][{self.r.choice(['0', '1'])}]" if k < 0.75
                    else f"&m_{t}[{lig}][({self.expr(ctx, 1)}) & 1]")
        return f"({self.expr(ctx, 1)}) ? {base()} : {base()}" if self.r.random() < 0.4 else base()

    def instr_ptr(self, ctx, prof):
        n, t = self.r.choice(ctx["qlib"])
        if prof <= 0 or self.r.random() < 0.55:
            return ["=", f"{n} = {self.valeur_ptr(ctx, t)};"]
        dans = dict(ctx, boucle=True, qlib=[x for x in ctx["qlib"] if x[0] != n])
        corps = self.bloc(dans, prof - 1, 2)
        if t == "S":
            ch, tc = self.r.choice(self.CHAMPS)
            pas = [["=", f"{n}->{ch.format('1')} = ({c(tc)})({self.expr(dans, 2)});"], ["=", f"{n}++;"]]
        else:
            sans = dict(dans, q=[x for x in dans["q"] if x[0] != n])
            pas = self.r.choice([[["=", f"*{n}++ = ({c(t)})({self.expr(sans, 2)});"]],
                                 [["=", f"{n}[0] = ({c(t)})({self.expr(dans, 2)});"], ["=", f"{n}++;"]],
                                 [["=", f"{n}[1] = ({c(t)})({self.expr(dans, 2)});"], ["=", f"{n} += 1;"]]])
        fin = "s_t" if t == "S" else f"m_{t}[0]"
        return ["seq", ["=", f"{n} = {self.valeur_ptr(ctx, t)};"], ["for", self.r.randint(1, 2), corps + pas],
                ["=", f"{n} = {fin};"]]

    def feuille(self, ctx):
        if ctx.get("q") and self.r.random() < 0.28:
            return self.acces_ptr(ctx)[0]
        r = self.r.random()
        if r < 0.25 and ctx["vars"]:
            return self.r.choice(ctx["vars"])[0]
        if r < 0.45:
            t = self.r.choice(NOMS)
            return f"g_{t}[{self.r.randrange(NG)}]"
        if r < 0.65:
            t = self.r.choice(NOMS)
            return f"t_{t}[{self.ix}({self.expr(ctx, 1)}) & 3]"
        if r < 0.75 and ctx.get("ptr"):
            return f"(*p_{self.r.choice(['u8', 'u16', 'u32'])})"
        return lit(self.r.choice(CONSTS))

    def expr(self, ctx, prof=None):
        prof = self.prof if prof is None else prof
        if prof <= 0 or self.r.random() < 0.25:
            return self.feuille(ctx)
        e = lambda: self.expr(ctx, prof - 1)
        k = self.r.random()
        if k < 0.30:
            op = self.r.choice(["+", "-", "*", "&", "|", "^"])
            larg = self.r.choice([1, 2] if op == "*" else [1, 2, 4])
            if op == "*" and larg == 1 and self.zone_grise and ctx.get("boucle"):
                larg = 2
            u = c(NON_SIGNE[larg])
            return f"(({u})({e()}) {op} ({u})({e()}))"
        if k < 0.40:
            t = self.r.choice(["u8", "u16", "u32"])
            m = {"u8": 7, "u16": 15, "u32": 31}[t]
            op = self.r.choice(["<<", ">>"])
            return f"(({c(t)})({e()}) {op} (({e()}) & {m}))"
        if k < 0.46:
            t = self.r.choice(["s8", "s16", "s32"])
            m = {"s8": 7, "s16": 15, "s32": 31}[t]
            return f"(({c(t)})({e()}) >> (({e()}) & {m}))"
        if k < 0.53:
            t = self.r.choice(["u8", "u16"])
            op = self.r.choice(["/", "%"])
            return f"(({c(t)})({e()}) {op} (({c(t)})({e()}) | 1))"
        if k < 0.65:
            op = self.r.choice(["==", "!=", "<", "<=", ">", ">="])
            ta, tb = self.r.choice(NOMS), self.r.choice(NOMS)
            return f"(({c(ta)})({e()}) {op} ({c(tb)})({e()}))"
        if k < 0.70:
            return f"(({e()}) {self.r.choice(['&&', '||'])} ({e()}))"
        if k < 0.76:
            return f"(({e()}) ? ({e()}) : ({e()}))"
        if k < 0.88:
            return f"(({c(self.r.choice(NOMS))})({e()}))"
        if k < 0.93:
            u = c(NON_SIGNE[self.r.choice([1, 2, 4])])
            return f"({self.r.choice(['~', '-', '!'])}({u})({e()}))"
        if k < 1.0 and ctx["appelables"]:
            f = self.r.choice(ctx["appelables"])
            return f"{f}({e()}, {e()}, {e()})"
        return self.feuille(ctx)

    def lvalue(self, ctx):
        if ctx.get("q") and self.r.random() < 0.35:
            return self.acces_ptr(ctx)
        r = self.r.random()
        if r < 0.35 and ctx["vars"]:
            return self.r.choice(ctx["vars"])
        t = self.r.choice(NOMS)
        if r < 0.65:
            return f"g_{t}[{self.r.randrange(NG)}]", t
        if r < 0.85 or not ctx.get("ptr"):
            return f"t_{t}[{self.ix}({self.expr(ctx, 1)}) & 3]", t
        t = self.r.choice(["u8", "u16", "u32"])
        return f"(*p_{t})", t

    def instr(self, ctx, prof=2):
        if ctx.get("qlib") and self.r.random() < 0.25:
            return self.instr_ptr(ctx, prof)
        k = self.r.random()
        if k < 0.45 or prof <= 0:
            lv, t = self.lvalue(ctx)
            return ["=", f"{lv} = ({c(t)})({self.expr(ctx)});"]
        if k < 0.60:
            lv, t = self.lvalue(ctx)
            u = NON_SIGNE[TYPES[t][1]]
            if TYPES[t][2]:
                return ["=", f"{lv} = ({c(t)})(({c(u)}){lv} {self.r.choice(['+', '-', '^', '|', '&'])}"
                             f" ({c(u)})({self.expr(ctx, 2)}));"]
            return ["=", f"{lv} {self.r.choice(['+=', '-=', '^=', '|=', '&='])} ({c(t)})({self.expr(ctx, 2)});"]
        if k < 0.75:
            return ["if", self.expr(ctx, 2), self.bloc(ctx, prof - 1, 3), self.bloc(ctx, prof - 1, 2)]
        if k < 0.85:
            return ["for", self.r.randint(1, 5), self.bloc(dict(ctx, boucle=True), prof - 1, 3)]
        if k < 0.93:
            t = self.r.choice(["u8", "u16", "u32"])
            return ["=", f"p_{t} = &t_{t}[{self.ix}({self.expr(ctx, 1)}) & 3];"]
        if k < 1.0 and ctx["appelables"]:
            return ["=", f"(void){self.r.choice(ctx['appelables'])}({self.expr(ctx, 1)}, "
                         f"{self.expr(ctx, 1)}, {self.expr(ctx, 1)});"]
        lv, t = self.lvalue(ctx)
        return ["=", f"{lv} = ({c(t)})({self.expr(ctx)});"]

    def bloc(self, ctx, prof, n):
        out = []
        for _ in range(self.r.randint(1, n)):
            x = self.instr(ctx, prof)
            out += x[1:] if x[0] == "seq" else [x]
        return out

    def programme(self, njeux=4):
        fonctions = []
        for k in range(self.nfonc):
            tr = self.r.choice(NOMS)
            params = [(f"a{i}", self.r.choice(NOMS)) for i in range(3)]
            locs = [(f"v{i}", self.r.choice(NOMS)) for i in range(self.r.randint(1, 4))]
            ctx = {"vars": params + locs, "appelables": [f"f{j}" for j in range(k)], "ptr": True}
            ptrs = []
            if self.pointeurs:
                ptrs = [(f"q{i}", self.r.choice(["u8", "u16", "u32"])) for i in range(self.r.randint(1, 2))]
                if self.r.random() < 0.5:
                    ptrs.append(("r0", "S"))
                ctx["q"] = ctx["qlib"] = ptrs
            corps = self.bloc(ctx, 2, 7)
            ret = self.expr(ctx)
            fonctions.append({"nom": f"f{k}", "tr": tr, "params": params, "locs": locs, "ptrs": ptrs,
                              "init": [lit(self.r.choice(CONSTS)) for _ in locs],
                              "corps": corps, "ret": ret})
        entrees = [[self.r.choice(CONSTS) ^ self.r.getrandbits(16) for _ in range(3 * self.nfonc)]
                   for _ in range(njeux)]
        globs = [[self.r.getrandbits(32) for _ in range(len(NOMS) * (NG + NA))] for _ in range(njeux)]
        return {"fonctions": fonctions, "entrees": entrees, "globs": globs, "pointeurs": self.pointeurs}

def _instr_c(n, ind):
    p = "    " * ind
    if n[0] == "=":
        return [p + n[1]]
    if n[0] == "if":
        out = [p + f"if ({n[1]}) {{"] + [l for x in n[2] for l in _instr_c(x, ind + 1)]
        if n[3]:
            out += [p + "} else {"] + [l for x in n[3] for l in _instr_c(x, ind + 1)]
        return out + [p + "}"]
    if n[0] == "for":
        i = f"i{ind}"
        return ([p + f"for ({i} = 0; {i} < {n[1]}; {i}++) {{"]
                + [l for x in n[2] for l in _instr_c(x, ind + 1)] + [p + "}"])
    raise ValueError(n)

def rendre(prog):
    F = prog["fonctions"]
    nj, nf = len(prog["entrees"]), len(F)
    L = ["/* Genere par scripts/fuzz/gen.py, ne pas editer. */", '#include "game.h"', ""]
    for t in NOMS:
        L.append(f"{c(t)} g_{t}[{NG}];")
        L.append(f"{c(t)} t_{t}[{NA}];")
    for t in ("u8", "u16", "u32"):
        L.append(f"{c(t)} *p_{t};")
    if prog.get("pointeurs"):
        L += [f"{c(t)} m_{t}[3][4];" for t in ("u8", "u16", "u32")]
        L += ["typedef struct { unsigned char a; unsigned short b; signed char c; long d; unsigned char e[2];"
              " short f; } S;", "S s_t[4];"]
    L += [f"unsigned long fz_res[{nj * nf}];", f"unsigned long fz_emp[{nj * nf}];",
          "unsigned char fz_fait;", ""]
    L.append(f"static const unsigned long fz_in[{nj}][{3 * nf}] = {{")
    L += ["    {" + ", ".join(f"{v:#x}UL" for v in row) + "}," for row in prog["entrees"]]
    L.append("};")
    L.append(f"static const unsigned long fz_gl[{nj}][{len(NOMS) * (NG + NA)}] = {{")
    L += ["    {" + ", ".join(f"{v:#x}UL" for v in row) + "}," for row in prog["globs"]]
    L += ["};", ""]
    for f in F:
        sig = ", ".join(f"{c(t)} {n}" for n, t in f["params"])
        L.append(f"static {c(f['tr'])} {f['nom']}({sig});")
    L.append("")
    for f in F:
        sig = ", ".join(f"{c(t)} {n}" for n, t in f["params"])
        L.append(f"static {c(f['tr'])} {f['nom']}({sig})")
        L.append("{")
        for (n, t), v in zip(f["locs"], f["init"]):
            L.append(f"    {c(t)} {n} = ({c(t)}){v};")
        for n, t in f.get("ptrs", ()):
            L.append(f"    S *{n} = s_t;" if t == "S" else f"    {c(t)} *{n} = m_{t}[{int(n[1:]) + 1}];")
        L.append("    unsigned char i1, i2, i3, i4;")
        L += [l for x in f["corps"] for l in _instr_c(x, 1)]
        L.append(f"    return ({c(f['tr'])})({f['ret']});")
        L += ["}", ""]
    L += ["static unsigned long fz_empreinte(void)", "{", "    unsigned long h = 0UL;"]
    for i in range(NG):
        for t in NOMS:
            L.append(f"    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_{t}[{i}]"
                     f" + ((unsigned long)t_{t}[{i}] << 3);")
    if prog.get("pointeurs"):
        ptr = [f"m_{t}[{i}][{j}]" for t in ("u8", "u16", "u32") for i in range(3) for j in range(4)]
        ptr += [f"s_t[{i}].{x}" for i in range(4) for x in ("a", "b", "c", "d", "e[0]", "e[1]", "f")]
        L += [f"    h = ((h << 5) ^ (h >> 27)) + (unsigned long){x};" for x in ptr]
    for t in ("u8", "u16", "u32"):
        for i in range(NA):
            L.append(f"    if (p_{t} == &t_{t}[{i}]) h ^= {i + 1}UL << {('u8', 'u16', 'u32').index(t) * 4};")
    L += ["    return h;", "}", ""]
    L += ["static void fz_run(void)", "{", "    unsigned char j;"]
    L.append(f"    for (j = 0; j < {nj * nf}; j++) {{ fz_res[j] = 0UL; fz_emp[j] = 0UL; }}")
    L.append(f"    for (j = 0; j < {nj}; j++) {{")
    for k, t in enumerate(NOMS):
        for i in range(NG):
            L.append(f"        g_{t}[{i}] = ({c(t)})fz_gl[j][{k * 8 + i}];")
            L.append(f"        t_{t}[{i}] = ({c(t)})fz_gl[j][{k * 8 + 4 + i}];")
    if prog.get("pointeurs"):
        k = 0
        for t in ("u8", "u16", "u32"):
            for i in range(3):
                for j in range(4):
                    L.append(f"        m_{t}[{i}][{j}] = ({c(t)})(fz_gl[j][{k % 48}] ^ {k * 37 % 251});")
                    k += 1
        for i in range(4):
            for x, t in (("a", "u8"), ("b", "u16"), ("c", "s8"), ("d", "s32"), ("e[0]", "u8"), ("e[1]", "u8"), ("f", "s16")):
                L.append(f"        s_t[{i}].{x} = ({c(t)})(fz_gl[j][{k % 48}] ^ {k * 37 % 251});")
                k += 1
    L.append("        p_u8 = t_u8; p_u16 = t_u16; p_u32 = t_u32;")
    for k, f in enumerate(F):
        args = ", ".join(f"({c(t)})fz_in[j][{3 * k + i}]" for i, (_n, t) in enumerate(f["params"]))
        L.append(f"        fz_res[j * {nf} + {k}] = (unsigned long){f['nom']}({args});")
        L.append(f"        fz_emp[j * {nf} + {k}] = fz_empreinte();")
    L += ["    }", "    fz_fait = 0x5A;", "}", "",
          "void ngc_game_init(void)", "{", "    fz_fait = 0;", "    fz_run();", "}", "",
          "void ngc_game_tick(void)", "{", "}", ""]
    return "\n".join(L)
