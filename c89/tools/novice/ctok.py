"""Tokenizer di C89 che riduce un sorgente a un insieme di "caratteristiche" (feature).

Una feature è una stringa con prefisso di categoria:
  kw:while  op:++  lib:printf  hdr:stdio.h  pp:#define  fmt:%ld  esc:\\n
  lit:float  lit:exp  lit:fsuffix  lit:char  lit:string  lit:hex  lit:octal
  op:&addr  op:&bit  op:*deref  op:*mul  op:*decl  op:-neg
"""
import re

KEYWORDS = set("""auto break case char const continue default do double else enum extern float
for goto if int long register return short signed sizeof static struct switch typedef union
unsigned void volatile while""".split())
TYPE_KW = set("char double float int long short signed unsigned void struct enum union const".split())

LIBFUNCS = set("""printf scanf fprintf fscanf sprintf sscanf getchar putchar gets fgets puts fputs
getc fgetc putc fputc fopen fclose feof ferror fread fwrite fseek ftell rewind fflush ungetc perror remove rename
malloc calloc realloc free exit abs labs atoi atol atof rand srand qsort bsearch system
strlen strcpy strncpy strcat strncat strcmp strncmp strchr strrchr strstr strtok memcpy memset memcmp
sqrt pow fabs floor ceil log log10 exp sin cos tan atan atan2 fmod
isalpha isdigit isspace isupper islower isalnum ispunct toupper tolower
time clock""".split())
LIBCONST = set("NULL EOF FILE stdin stdout stderr RAND_MAX EXIT_SUCCESS EXIT_FAILURE INT_MAX INT_MIN SEEK_SET SEEK_END SEEK_CUR".split())

OPS = sorted("""<<= >>= ... -> ++ -- << >> <= >= == != && || += -= *= /= %= &= ^= |=
+ - * / % < > = ! ~ & | ^ ? : ; , . ( ) [ ] { }""".split(), key=len, reverse=True)
PUNCT_IGNORE = set("; , ( ) { } ]".split())

TOKRE = re.compile(r"""
 (?P<com>/\*.*?\*/)
|(?P<pp>^[ \t]*\#[^\n]*)
|(?P<str>"(?:\\.|[^"\\\n])*")
|(?P<chr>'(?:\\.|[^'\\\n])+')
|(?P<num>(?:0[xX][0-9a-fA-F]+|\d+\.\d*(?:[eE][-+]?\d+)?|\.\d+(?:[eE][-+]?\d+)?|\d+[eE][-+]?\d+|\d+)[uUlLfF]*)
|(?P<id>[A-Za-z_]\w*)
|(?P<op>""" + "|".join(re.escape(o) for o in OPS) + r""")
|(?P<ws>\s+)
|(?P<bad>.)
""", re.S | re.M | re.X)

FMTRE = re.compile(r"%[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?([hlL]?)([diouxXfeEgGcsp%\[])")
ESCRE = re.compile(r"\\(.)")


def tokens(src):
    out = []
    for m in TOKRE.finditer(src):
        k = m.lastgroup
        if k in ("ws", "com"):
            continue
        out.append((k, m.group(), src.count("\n", 0, m.start()) + 1))
    return out


def features(src, user_types=()):
    """Restituisce dict feature -> prima riga in cui compare."""
    feats = {}

    def add(f, line):
        feats.setdefault(f, line)

    toks = tokens(src)
    # nomi definiti con typedef nel sorgente stesso (servono per riconoscere le dichiarazioni)
    types = set(user_types)
    for i, (k, t, ln) in enumerate(toks):
        if k == "id" and t == "typedef":
            # l'ultimo identificatore prima del ';' è il nome del tipo
            j = i
            depth = 0
            last = None
            while j < len(toks):
                kk, tt, _ = toks[j]
                if tt == "{": depth += 1
                elif tt == "}": depth -= 1
                elif tt == ";" and depth == 0: break
                elif kk == "id" and depth == 0: last = tt
                j += 1
            if last: types.add(last)
        if k == "id" and t == "struct" and i + 1 < len(toks) and toks[i + 1][0] == "id":
            types.add(toks[i + 1][1])

    def prev(i):
        return toks[i - 1] if i > 0 else ("op", ";", 0)

    for i, (k, t, ln) in enumerate(toks):
        if k == "pp":
            d = re.match(r"\s*#\s*(\w+)\s*(.*)", t)
            if d:
                add("pp:#" + d.group(1), ln)
                if d.group(1) == "include":
                    h = re.search(r"[<\"]([^>\"]+)[>\"]", d.group(2))
                    if h: add("hdr:" + h.group(1), ln)
            continue
        if k == "str":
            add("lit:string", ln)
            body = t[1:-1]
            for e in ESCRE.finditer(body):
                add("esc:\\" + e.group(1), ln)
            for f in FMTRE.finditer(body):
                width, prec, mod, conv = f.groups()
                if conv == "%":
                    add("fmt:%%", ln); continue
                add("fmt:%" + mod + conv, ln)
                if width: add("fmt:width", ln)
                if prec: add("fmt:precision", ln)
                if "-" in f.group(0)[1:2]: add("fmt:flag-", ln)
            continue
        if k == "chr":
            add("lit:char", ln)
            for e in ESCRE.finditer(t[1:-1]):
                add("esc:\\" + e.group(1), ln)
            continue
        if k == "num":
            low = t.lower()
            if low.startswith("0x"): add("lit:hex", ln)
            elif re.match(r"0\d", low): add("lit:octal", ln)
            if "." in low or ("e" in low and not low.startswith("0x")): add("lit:float", ln)
            if "e" in low and not low.startswith("0x"): add("lit:exp", ln)
            if low.endswith("f") and not low.startswith("0x"): add("lit:fsuffix", ln)
            if re.search(r"[ul]+$", low): add("lit:intsuffix", ln)
            continue
        if k == "id":
            if t in KEYWORDS:
                add("kw:" + t, ln)
            elif t in LIBCONST:
                add("lib:" + t, ln)
            elif t in LIBFUNCS and i + 1 < len(toks) and toks[i + 1][1] == "(":
                add("lib:" + t, ln)
            continue
        if k == "op":
            if t in PUNCT_IGNORE:
                continue
            pk, pt, _ = prev(i)
            unary_ctx = (pk == "op" and pt not in (")", "]")) or (pk == "id" and pt in KEYWORDS and pt not in TYPE_KW and pt != "sizeof")
            if t == "&":
                add("op:&addr" if unary_ctx else "op:&bit", ln)
            elif t == "*":
                if pk == "id" and (pt in TYPE_KW or pt in types):
                    add("op:*decl", ln)
                elif pk == "op" and pt == "*" and i >= 2 and toks[i - 2][0] == "id" and (toks[i - 2][1] in TYPE_KW or toks[i - 2][1] in types):
                    add("op:*decl", ln)
                elif unary_ctx:
                    add("op:*deref", ln)
                else:
                    add("op:*mul", ln)
            elif t == "-" and unary_ctx:
                add("op:-neg", ln)
            elif t == "(" :
                pass
            elif t == "[":
                add("op:[]", ln)
            elif t == "?":
                add("op:?:", ln)
            elif t == ":":
                pass  # case/label/ternario: coperto da kw:case e op:?:
            else:
                add("op:" + t, ln)
    # cast: ( tipo ) espressione
    for i in range(len(toks) - 2):
        if toks[i][1] == "(" and toks[i + 1][1] in TYPE_KW | types:
            j = i + 1
            while j < len(toks) and (toks[j][1] in TYPE_KW | types or toks[j][1] == "*"):
                j += 1
            if j < len(toks) and toks[j][1] == ")" and j + 1 < len(toks):
                nk, nt, _ = toks[j + 1]
                pk, pt, _ = prev(i)
                if (nk in ("id", "num", "chr") or nt in ("(", "-", "*", "&")) and not (pk == "id" and pt not in KEYWORDS) and pt != "sizeof":
                    add("op:cast", toks[i][2])
    return feats
