#!/usr/bin/env python3
"""Metadati degli esercizi: legge le scale (site/ex, o site/ch se la scala sta nella lezione) e la palestra.

Uso: python3 -I tools/novice/exmeta.py [--root RADICE]   (stampa il numero di esercizi per lezione)
API: load(root) -> list[Ex]; Ex = dict con id, g, usa, schemi, lez, carta, file, ordine, titolo, prova, codice, blocchi
(carta: l'esercizio ha `data-carta="1"`, cioe' si fa su carta o al terminale e le righe "Prova con" non sono
ingresso/uscita di un programma dello studente; il cancello non le esegue.)
(bin: `data-bin="1"`, l'esercizio parte da un file binario prodotto da un altro esercizio: i casi senza file dichiarati
non sono eseguibili e il cancello li salta.)
(casi: i casi completi con file e argv; blocchi: quali tra ind1, ind2, sol sono presenti, per la palestra).
"""
import argparse
import glob
import html
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dictionary import DEFAULT_ROOT

_START = re.compile(r'<div class="ex(?: [^"]*)?"([^>]*)>')
_END = re.compile(r'<div class="ex[ "]|<h[23][ >]|<div class="sum"')
_ATTR = re.compile(r'(data-[a-z]+)="([^"]*)"')


def _testo(s):
    return html.unescape(re.sub(r"<[^>]+>", "", s)).strip()


def _lista(v):
    return [x.strip() for x in (v or "").split(",") if x.strip()]


def _blocchi(testo):
    """Per ogni esercizio: (attributi, testo del blocco)."""
    for m in _START.finditer(testo):
        fine = _END.search(testo, m.end())
        yield dict(_ATTR.findall(m.group(1))), testo[m.end():fine.start() if fine else len(testo)]


def _prova(blocco):
    m = re.search(r'<div class="prova">(.*?)\n</div>', blocco, re.S)
    casi = []
    if m:
        for r in re.finditer(r"<div>(.*?)</div>", m.group(1), re.S):
            cs = re.findall(r"<code>(.*?)</code>", r.group(1), re.S)
            if len(cs) >= 2 and "→" in r.group(1):
                casi.append(tuple(html.unescape(re.sub("<[^>]+>", "", c)).replace("↵", "\n") for c in cs[:2]))
    return casi


_COPPIA = re.compile(r"<code>([^<]*)</code>: <code>([^<]*)</code>")
_LIBERA = re.compile(r"(?<![\w>])([\w]+\.[a-z]+): <code>([^<]*)</code>")
_CONTIENE = re.compile(r"([\w]+\.[a-z]+) contiene già <code>([^<]*)</code>")
_VUOTO = re.compile(r"(?<!\w)([\w]+\.[a-z]+) vuoto")
_ASSENTE = re.compile(r"(?<!\w)([\w]+\.[a-z]+) assente")
_INPUT = re.compile(r"input <code>([^<]*)</code>")
_UNO = re.compile(r"<code>([^<]*)</code>")
_NON_AUTOMATICI = ("stesso file", "eseguito di nuovo", "contiene l'int", "byte", "senza a capo", "./")


def _t(x):
    return html.unescape(x).replace("↵", "\n")


def _lato(s, destro):
    """Un lato di una riga "Prova con" -> (testo, file, assenti); file = nome -> contenuto.

    Forma di code/palestra/test.sh: `<code>testo</code> (<code>file</code>: <code>contenuto</code>, ...)`;
    il file `argv` contiene gli argomenti. Forma libera della lezione 20: `file: <code>c</code>`,
    `file vuoto`, `file assente`, `file contiene già <code>c</code>`, `input <code>x</code>`,
    `<code>file: c</code>` da solo (a destra: `uscita; file: c`)."""
    file, assenti, testo = {}, [], None
    for a, b in _COPPIA.findall(s):
        file[html.unescape(a)] = _t(b)
    s = _COPPIA.sub("", s)
    for rx in (_CONTIENE, _LIBERA):
        for a, b in rx.findall(s):
            file[a] = _t(b)
        s = rx.sub("", s)
    for a in _VUOTO.findall(s):
        file[a] = ""
    s = _VUOTO.sub("", s)
    for a in _ASSENTE.findall(s):
        assenti.append(a)
    s = _ASSENTE.sub("", s)
    m = _INPUT.search(s)
    if m:
        testo = _t(m.group(1))
        s = _INPUT.sub("", s)
    codes = _UNO.findall(s)
    if codes and testo is None:
        c = html.unescape(codes[0])
        if not destro and re.match(r"[\w]+\.[a-z]+: ", c):  # lezione 20: `file: contenuto` da solo a sinistra
            nome, cont = c.split(": ", 1)
            file[nome] = _t(cont)
        else:
            parti = re.split(r"; (?=[\w]+\.[a-z]+: )", c) if destro else [c]
            testo = _t(parti[0]) if parti[0] != "—" else ""
            for p in parti[1:]:
                nome, cont = p.split(": ", 1)
                file[nome] = _t(cont)
    return testo or "", file, assenti


def _casi(blocco, binario=False):
    """Casi "Prova con" completi: lista di dict {inp, args, fin, out, fout, assenti} o {saltato}."""
    m = re.search(r'<div class="prova">(.*?)\n</div>', blocco, re.S)
    casi = []
    for r in re.finditer(r"<div>(.*?)</div>", m.group(1) if m else "", re.S):
        riga = r.group(1)
        if " → " not in riga:
            continue
        sx, dx = riga.split(" → ", 1)
        if any(k in riga for k in _NON_AUTOMATICI):
            casi.append({"saltato": re.sub("<[^>]+>", "", html.unescape(riga))})
            continue
        inp, fin, assenti = _lato(sx, False)
        out, fout, _ = _lato(dx, True)
        args = ""
        if "argv" in fin:
            args = fin.pop("argv").replace("\n", " ")
        if binario and not fin and not assenti:  # data-bin="1": il file binario viene da un altro esercizio
            casi.append({"saltato": re.sub("<[^>]+>", "", html.unescape(riga))})
            continue
        casi.append({"inp": inp, "args": args, "fin": fin, "out": out, "fout": fout, "assenti": assenti})
    return casi


def _esercizi(testo, file, lez_file, ordine):
    out = []
    for attr, blocco in _blocchi(testo):
        et = re.search(r'<div class="et">(.*?)</div>', blocco, re.S)
        titolo = et.group(1) if et else ""
        titolo = _testo(re.sub(r"^\s*<span>.*?</span>", "", titolo, flags=re.S))
        if "data-id" not in attr:
            raise ValueError("%s: esercizio senza data-id (%s)" % (file, titolo))
        codice = []
        for d in re.finditer(r"<details[^>]*>.*?</details>", blocco, re.S):
            codice += re.findall(r"<!--code:([\w./]+#\w+)(?:\|.*?)?-->", d.group(0))
        out.append({
            "id": attr["data-id"], "g": attr.get("data-g", ""),
            "usa": _lista(attr.get("data-usa")), "schemi": _lista(attr.get("data-schemi")),
            "lez": _lista(attr["data-lez"]) if "data-lez" in attr else lez_file,
            "carta": attr.get("data-carta") == "1",
            "file": file, "ordine": ordine + len(out), "titolo": titolo,
            "prova": _prova(blocco), "casi": _casi(blocco, attr.get("data-bin") == "1"), "codice": codice,
            "blocchi": [b for b in ("ind1", "ind2", "sol") if re.search(r'class="%s"' % b, blocco)],
        })
    return out


def _leggi(p):
    with open(p, encoding="utf-8") as f:
        return f.read()


def load(root=None):
    root = root or DEFAULT_ROOT
    site = os.path.join(root, "site")
    ex = []
    for ch in sorted(glob.glob(os.path.join(site, "ch", "*.html"))):
        nome = os.path.basename(ch)
        exf = os.path.join(site, "ex", nome)
        src = exf if os.path.exists(exf) else ch
        ex += _esercizi(_leggi(src), os.path.relpath(src, root), [nome.split("_")[0]], len(ex))
    for p in sorted(glob.glob(os.path.join(site, "palestra", "*.html"))):
        ex += _esercizi(_leggi(p), os.path.relpath(p, root), [], len(ex))
    return ex


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--root", default=DEFAULT_ROOT)
    a = ap.parse_args(argv)
    try:
        ex = load(a.root)
    except ValueError as e:
        print("ERRORE:", e)
        return 1
    senza = [e["id"] for e in ex if not e["codice"] and not e["carta"]]
    if senza:  # senza soluzione in C l'esercizio e' su carta: va dichiarato con data-carta="1"
        print("ERRORE: esercizi senza codice nella soluzione e senza data-carta=\"1\": " + ", ".join(senza))
        return 1
    conta = {}
    for e in ex:
        k = e["id"].split(".")[0]
        conta[k] = conta.get(k, 0) + 1
    for k, n in conta.items():
        print("%-4s %d" % (k, n))
    print("totale", len(ex))
    return 0


if __name__ == "__main__":
    sys.exit(main())
