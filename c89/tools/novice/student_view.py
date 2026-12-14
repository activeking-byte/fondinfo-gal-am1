"""Vista dello studente: come prose.py ma con il codice mostrato nella pagina e le soluzioni omesse.

Uso: python3 -I student_view.py [--root PROJECT_DIR] [--out OUTDIR]
Default: root = due livelli sopra lo script, out = tools/novice/build/student
Serve a rileggere una lezione come la vedrebbe chi la studia, senza le soluzioni.
Ogni file NN_nome.txt contiene la lezione con la sua scala (gradino 0, 1-3, F, R), le schede degli schemi
introdotti dalla lezione e gli esercizi della palestra il cui massimo data-lez e' quella lezione
(testo, prove e indizi; la soluzione e' omessa). API: render(root, out) -> numero di file scritti.
"""
import argparse, glob, html, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dictionary import build_dir, DEFAULT_ROOT

ROOT = SITE = None


def _splice(s, lad):
    a = s.find("<h2>Esercizi</h2>")
    b = s.find('<div class="sum">')
    if a < 0 or a > b:
        a = b
    return s[:a] + lad + "\n" + s[b:]


def norm(s):
    return re.sub(r"\s+", " ", s).strip()


def code(m):
    src = open(os.path.join(ROOT, "code", m.group(1)), encoding="utf-8").read()
    mm = re.search(r"/\*@snip %s\*/\n(.*?)/\*@end\*/" % re.escape(m.group(2)), src, re.S)
    body = re.sub(r"[ \t]*/\*@(snip \w+|end)\*/\n?", "", mm.group(1)) if mm else ""
    return "\x00[codice: %s]\n%s\x00" % (m.group(3) or "", html.escape(body))


def trace(m):
    f = os.path.join(SITE, "tr", m.group(1) + ".c")
    body = re.sub(r'#include\s+"nobuf\.h"\n', "", open(f, encoding="utf-8").read()) if os.path.exists(f) else ""
    return "\x00[programma eseguibile passo passo nella pagina]\n%s\x00" % html.escape(body)


def to_text(h):
    h = re.sub(r"<details[^>]*>.*?</details>", " [SOLUZIONE OMESSA] ", h, flags=re.S)
    h = re.sub(r"<!--code:([\w./]+)#(\w+)(?:\|(.*?))?-->", code, h)
    h = re.sub(r"<!--trace:(\w+).*?-->", trace, h, flags=re.S)
    h = re.sub(r"<!--.*?-->", " ", h, flags=re.S)
    h = re.sub(r'<pre class="c">(.*?)</pre>', lambda m: "\x00" + html.escape(html.unescape(re.sub("<[^>]+>", "", m.group(1)))) + "\x00", h, flags=re.S)
    h = re.sub(r"<code>(.*?)</code>", lambda m: "`" + m.group(1) + "`", h, flags=re.S)
    h = re.sub(r"</(p|div|h\d|tr|li|table)>", "\n", h)
    h = re.sub(r"<(td|th)[^>]*>", " | ", h)
    h = re.sub(r"<[^>]+>", "", h)
    h = html.unescape(h)
    parts = h.split("\x00")
    res = []
    for i, part in enumerate(parts):
        if i % 2:
            res.append("```c\n" + part.strip("\n") + "\n```")
        else:
            res.append("\n".join(norm(l) for l in part.split("\n") if norm(l)))
    return "\n".join(r for r in res if r)


def _meta(s, tag):
    m = re.match(r"<!--%s (.*?)-->\n" % tag, s, re.S)
    return json.loads(m.group(1)) if m else {}


def _leggi(*p):
    with open(os.path.join(*p), encoding="utf-8") as f:
        return f.read()


def render(root, out):
    global ROOT, SITE
    ROOT, SITE = os.path.abspath(root), os.path.join(os.path.abspath(root), "site")
    os.makedirs(out, exist_ok=True)
    for f in os.listdir(out):
        if f.endswith(".txt"):
            os.remove(os.path.join(out, f))
    extra = {}  # nome file della lezione -> sezioni aggiuntive
    for f in sorted(glob.glob(os.path.join(SITE, "schemi", "*.html"))):
        s = _leggi(f)
        m = _meta(s, "schema")
        extra.setdefault(m["lez"] + ".html", []).append(
            "\nSCHEDA DELLO SCHEMA: %s\n%s" % (m["nome"], to_text(re.sub(r"^<!--schema .*?-->\n", "", s))))
    chs = sorted(os.listdir(os.path.join(SITE, "ch")))
    for f in sorted(glob.glob(os.path.join(SITE, "palestra", "*.html"))):
        s = _leggi(f)
        lez = max(re.search(r'data-lez="([^"]*)"', s).group(1).split(","))
        ch = next(c for c in chs if c.split("_")[0] == lez)
        extra.setdefault(ch, []).append("\nPALESTRA (esercizio fino alla lezione %s)\n%s" % (lez, to_text(s)))
    n = 0
    for chfile in chs:
        s = _leggi(SITE, "ch", chfile)
        exf = os.path.join(SITE, "ex", chfile)
        if os.path.exists(exf):
            s = _splice(s, _leggi(exf))
        meta = _meta(s, "meta")
        txt = "LEZIONE %s — %s\n\n%s\n%s" % (meta["n"], meta["t"], to_text(s), "\n".join(extra.get(chfile, [])))
        with open(os.path.join(out, chfile.replace(".html", ".txt")), "w", encoding="utf-8") as f:
            f.write(txt.rstrip("\n") + "\n")
        n += 1
    return n


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=DEFAULT_ROOT)
    ap.add_argument("--out", default=None)
    ARGS = ap.parse_args()
    render(ARGS.root, ARGS.out or os.path.join(build_dir(os.path.abspath(ARGS.root)), "student"))
    print("ok")
