"""Carica i dizionari explained_*.json, verifica le citazioni e costruisce l'insieme cumulativo.

explained(order) -> lista di (file_lezione, {feature: (strength, quote)}) nell'ordine delle lezioni,
solo con citazioni che compaiono davvero nella prosa della lezione.
"""
import glob, json, os, re

T = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(os.path.dirname(T))


def build_dir(root=None):
    """Cartella dei file generati: ROOT/tools/novice/build (default: due livelli sopra gli script)."""
    return os.path.join(root or DEFAULT_ROOT, "tools", "novice", "build")


def _norm(s):
    return re.sub(r"\s+", " ", s).strip()


def load(root=None):
    """Carica dizionari e prosa. La prosa sta in build/prose (generata da prose.py)."""
    build = build_dir(root)
    raw = {}
    for p in sorted(glob.glob(os.path.join(T, "explained_*.json"))):
        with open(p, encoding="utf-8") as f:
            raw.update(json.load(f))
    lessons = sorted(f[:-4] for f in os.listdir(os.path.join(build, "prose")))
    with open(os.path.join(T, "vocab.json")) as f:
        vocab = set(json.load(f))
    out, rejected = [], []
    for les in lessons:
        with open(os.path.join(build, "prose", les + ".txt"), encoding="utf-8") as f:
            txt = _norm(f.read())
        d = {}
        for e in raw.get(les, []):
            ok = e.get("f") in vocab and _norm(e.get("quote", "")) in txt and len(e.get("quote", "")) >= 15
            if ok:
                cur = d.get(e["f"])
                if cur is None or (cur[0] == "partial" and e["strength"] == "full"):
                    d[e["f"]] = (e["strength"], e["quote"])
            else:
                rejected.append((les, e.get("f"), e.get("quote", "")[:60]))
        out.append((les, d))
    # conoscenze che un principiante porta dalla matematica: non contano come lacune
    if out:
        for f in BASELINE:
            out[0][1].setdefault(f, ("full", "(conoscenza di base dalla matematica)"))
    return out, rejected, set(raw)


BASELINE = ["op:+", "op:-", "op:*mul", "op:-neg", "lit:float", "lit:string"]


def first_explained(order):
    """feature -> (lezione, strength) della prima spiegazione 'full' (o 'partial' se mai full)."""
    full, part = {}, {}
    for les, d in order:
        for f, (s, _) in d.items():
            (full if s == "full" else part).setdefault(f, les)
    return full, part


def allowed_up_to(order, lesson, partial_ok=True):
    s = set()
    for les, d in order:
        for f, (st, _) in d.items():
            if st == "full" or partial_ok:
                s.add(f)
        if les == lesson:
            break
    return s
