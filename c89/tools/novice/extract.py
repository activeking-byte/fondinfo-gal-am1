"""Estrae, lezione per lezione, il codice C mostrato e le feature che usa.

Uso: python3 -I extract.py [--root PROJECT_DIR] [--out OUT.json]
Default: root = due livelli sopra lo script, out = tools/novice/build/used.json
Per ogni lezione (ordine dei file in site/ch) raccoglie:
  - frammenti <!--code:...--> (dalla lezione e dalla sua scala in site/ex)
  - <pre class="c"> inline
  - sorgenti delle tracce site/tr/NOME.c
  - <code> inline nella prosa
Ogni feature è registrata con la sorgente in cui compare per prima.
"""
import argparse, html, json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ctok import features
from dictionary import build_dir, DEFAULT_ROOT

ap = argparse.ArgumentParser()
ap.add_argument("--root", default=DEFAULT_ROOT)
ap.add_argument("--out", default=None)
ARGS = ap.parse_args()
ROOT = os.path.abspath(ARGS.root)
OUT = ARGS.out or os.path.join(build_dir(ROOT), "used.json")
SITE = os.path.join(ROOT, "site")


def _splice(s, lad):
    a = s.find("<h2>Esercizi</h2>")
    b = s.find('<div class="sum">')
    if a < 0 or a > b:
        a = b
    return s[:a] + lad + "\n" + s[b:]


def snippet(path, name):
    src = open(os.path.join(ROOT, "code", path), encoding="utf-8").read()
    m = re.search(r"/\*@snip %s\*/\n(.*?)/\*@end\*/" % re.escape(name), src, re.S)
    return re.sub(r"[ \t]*/\*@(snip \w+|end)\*/\n?", "", m.group(1)) if m else None


def full_source(path):
    return open(os.path.join(ROOT, "code", path), encoding="utf-8").read()


def lesson_body(chfile):
    s = open(os.path.join(SITE, "ch", chfile), encoding="utf-8").read()
    meta = json.loads(re.match(r"<!--meta (.*?)-->\n", s, re.S).group(1))
    exf = os.path.join(SITE, "ex", chfile)
    ladder = None
    if os.path.exists(exf):
        ladder = open(exf, encoding="utf-8").read()
        s = _splice(s, ladder)
    return meta, s


def split_regions(body):
    """Separa lezione e scala: tutto ciò che sta dopo <h2>Esercizi</h2> è 'esercizi'."""
    i = body.find("<h2>Esercizi")
    if i < 0:
        i = body.find("Gradino 1")
    return (body, "") if i < 0 else (body[:i], body[i:])


def collect(region_html, region):
    items = []  # (sorgente, codice, tipo)
    for m in re.finditer(r"<!--code:([\w./]+)#(\w+)(?:\|(.*?))?-->", region_html):
        code = snippet(m.group(1), m.group(2))
        if code is not None:
            in_sol = region == "esercizi" and "<details" in region_html[:m.start()] and \
                region_html.rfind("<details", 0, m.start()) > region_html.rfind("</details>", 0, m.start())
            items.append(("%s#%s" % (m.group(1), m.group(2)), code, "soluzione" if in_sol else region + ":codice"))
    for m in re.finditer(r'<pre class="c">(.*?)</pre>', region_html, re.S):
        items.append(("pre@%d" % region_html.count("\n", 0, m.start()), html.unescape(re.sub("<[^>]+>", "", m.group(1))), region + ":codice"))
    for m in re.finditer(r"<!--trace:(\w+)", region_html):
        p = os.path.join(SITE, "tr", m.group(1) + ".c")
        if os.path.exists(p):
            src = open(p, encoding="utf-8").read()
            src = re.sub(r'#include\s+"nobuf\.h"\n', "", src)
            items.append(("tr/" + m.group(1) + ".c", src, region + ":traccia"))
    prose = re.sub(r"<!--.*?-->", "", region_html, flags=re.S)
    prose = re.sub(r'<pre class="c">.*?</pre>', "", prose, flags=re.S)
    for m in re.finditer(r"<code>(.*?)</code>", prose, re.S):
        c = html.unescape(re.sub("<[^>]+>", "", m.group(1)))
        if re.search(r"[A-Za-z_%\\&*+\-<>=!|?\[]", c):
            items.append(("<code>", c, region + ":prosa"))
    return items


def main():
    out = []
    for chfile in sorted(os.listdir(os.path.join(SITE, "ch"))):
        if not chfile.endswith(".html"):
            continue
        meta, body = lesson_body(chfile)
        lez, ese = split_regions(body)
        items = collect(lez, "lezione") + collect(ese, "esercizi")
        # soluzioni complete dei file ex/NN_*.c (anche le parti non mostrate come snippet)
        used = {}
        for src_name, code, kind in items:
            try:
                fs = features(code)
            except Exception as e:  # noqa
                fs = {}
            for f, ln in fs.items():
                used.setdefault(f, []).append({"src": src_name, "kind": kind, "line": ln,
                                               "text": code.splitlines()[ln - 1].strip() if ln - 1 < len(code.splitlines()) else ""})
        out.append({"file": chfile, "id": meta["id"], "n": meta["n"], "t": meta["t"], "used": used})
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    json.dump(out, open(OUT, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    allf = sorted({f for L in out for f in L["used"]})
    print(len(out), "lezioni,", len(allf), "feature distinte")
    print(" ".join(allf))


main()
