"""Scrive la prosa di ogni lezione (lezione + scala, soluzioni escluse) come testo semplice.

Uso: python3 -I prose.py [--root PROJECT_DIR] [--out OUTDIR]
Default: root = due livelli sopra lo script, out = tools/novice/build/prose
I blocchi di codice diventano [CODICE: sorgente] così chi annota sa che lì c'è codice, ma non lo legge
come spiegazione. Il testo è normalizzato (spazi singoli) per poter verificare le citazioni.
"""
import argparse, html, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dictionary import build_dir, DEFAULT_ROOT

ap = argparse.ArgumentParser()
ap.add_argument("--root", default=DEFAULT_ROOT)
ap.add_argument("--out", default=None)
ARGS = ap.parse_args()
ROOT = os.path.abspath(ARGS.root)
OUT = ARGS.out or os.path.join(build_dir(ROOT), "prose")
SITE = os.path.join(ROOT, "site")
os.makedirs(OUT, exist_ok=True)
for _f in os.listdir(OUT):
    if _f.endswith(".txt"):
        os.remove(os.path.join(OUT, _f))


def _splice(s, lad):
    a = s.find("<h2>Esercizi</h2>")
    b = s.find('<div class="sum">')
    if a < 0 or a > b:
        a = b
    return s[:a] + lad + "\n" + s[b:]


def norm(s):
    return re.sub(r"\s+", " ", s).strip()


def to_text(h):
    h = re.sub(r"<details>.*?</details>", " [SOLUZIONE OMESSA] ", h, flags=re.S)
    h = re.sub(r"<!--code:([\w./#]+)(?:\|.*?)?-->", r" [CODICE: \1] ", h)
    h = re.sub(r"<!--trace:(\w+).*?-->", r" [TRACCIA: \1] ", h, flags=re.S)
    h = re.sub(r"<!--.*?-->", " ", h, flags=re.S)
    h = re.sub(r'<pre class="c">.*?</pre>', " [CODICE INLINE] ", h, flags=re.S)
    h = re.sub(r"<code>(.*?)</code>", lambda m: "`" + m.group(1) + "`", h, flags=re.S)
    h = re.sub(r"</(p|div|h\d|tr|li|table)>", "\n", h)
    h = re.sub(r"<(td|th)[^>]*>", " | ", h)
    h = re.sub(r"<[^>]+>", "", h)
    h = html.unescape(h)
    return "\n".join(norm(l) for l in h.split("\n") if norm(l))


for chfile in sorted(os.listdir(os.path.join(SITE, "ch"))):
    s = open(os.path.join(SITE, "ch", chfile), encoding="utf-8").read()
    exf = os.path.join(SITE, "ex", chfile)
    if os.path.exists(exf):
        lad = open(exf, encoding="utf-8").read()
        s = _splice(s, lad)
    meta = json.loads(re.match(r"<!--meta (.*?)-->\n", s, re.S).group(1))
    txt = "LEZIONE %s — %s\n\n%s\n" % (meta["n"], meta["t"], to_text(s))
    open(os.path.join(OUT, chfile.replace(".html", ".txt")), "w", encoding="utf-8").write(txt)
print("ok")
