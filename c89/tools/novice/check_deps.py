#!/usr/bin/env python3
"""Controllo delle dipendenze tra esercizi.

Uso: python3 -I tools/novice/check_deps.py [--root RADICE]   (esce 1 se ci sono problemi)
API: problemi(root) -> list[str], una riga per problema, che inizia con l'id dell'esercizio.
Regole: (a) ogni id in `usa` esiste e ha `ordine` minore; (b) ogni schema esiste e la sua lezione di
introduzione e' <= la lezione dell'esercizio (palestra: la massima in `lez`); (c) il codice mostrato
come soluzione (il frammento, come lo vede lo studente) non ha rifiuti da gate.check_code; (d) id duplicati;
(e) il codice di ogni scheda degli schemi (site/schemi) non ha rifiuti fino alla lezione dello schema;
(f) palestra: id `P.NNN`, difficolta' in 0-3 o F, `data-lez` non vuoto con lezioni esistenti, e i blocchi
`ind1`, `ind2`, `details.sol`; il codice della soluzione e' gated contro la lezione piu' avanzata di `data-lez`.
Serve tools/novice/build (make novice-views) per la regola (c).
"""
import argparse
import glob
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exmeta
import gate
from dictionary import DEFAULT_ROOT


def _lezioni(root):
    """Prefisso numerico (es. '08', '02b') -> nome del file (es. '08_array'), in ordine di corso."""
    out = {}
    for p in sorted(glob.glob(os.path.join(root, "site", "ch", "*.html"))):
        stem = os.path.basename(p)[:-5]
        out[stem.split("_")[0]] = stem
    return out


def _catalogo(root, lez):
    """schema -> prefisso della lezione di introduzione (None se sconosciuta).
    schemi.load(root) -> {id: {"nome": str, "lez": "06_metodo"}}. Senza il modulo: catalogo vuoto."""
    try:
        import schemi
    except ImportError:
        return {}
    stem_a_prefisso = {v: k for k, v in lez.items()}
    return {nome: stem_a_prefisso.get(s.get("lez")) for nome, s in schemi.load(root).items()}


def _snippet(root, rif):
    """Testo del frammento `file#nome` di code/, come lo ricava site/build.py; None se manca."""
    fname, nome = rif.split("#")
    p = os.path.join(root, "code", fname)
    if not os.path.exists(p):
        return None
    with open(p, encoding="utf-8") as f:
        m = re.search(r"/\*@snip %s\*/\n(.*?)/\*@end\*/" % re.escape(nome), f.read(), re.S)
    if not m:
        return None
    return re.sub(r"[ \t]*/\*@(snip \w+|end)\*/\n?", "", m.group(1)).rstrip()


def problemi(root):
    root = os.path.abspath(root)
    lez = _lezioni(root)
    pos = {k: i for i, k in enumerate(lez)}
    catalogo = _catalogo(root, lez)
    esercizi = exmeta.load(root)
    out, per_id = [], {}
    for e in esercizi:
        if e["id"] in per_id:
            out.append("%s: id duplicato (anche in %s)" % (e["id"], per_id[e["id"]]["file"]))
        else:
            per_id[e["id"]] = e
    for e in esercizi:
        for u in e["usa"]:
            t = per_id.get(u)
            if t is None:
                out.append("%s: usa %s, che è inesistente" % (e["id"], u))
            elif t["ordine"] >= e["ordine"]:
                out.append("%s: usa %s, che è successivo" % (e["id"], u))
        if e["file"].replace(os.sep, "/").startswith("site/palestra/"):
            out += _palestra(e, pos)
        ultima = max((l for l in e["lez"] if l in pos), key=pos.get, default=None)
        for s in e["schemi"]:
            if s not in catalogo:
                out.append("%s: schema %s inesistente" % (e["id"], s))
            elif catalogo[s] is None:
                out.append("%s: schema %s ha una lezione di introduzione sconosciuta" % (e["id"], s))
            elif ultima and pos[catalogo[s]] > pos[ultima]:
                out.append("%s: schema %s introdotto alla lezione %s, che è successiva" % (e["id"], s, catalogo[s]))
        if ultima is None:
            continue
        for rif in e["codice"]:
            src = _snippet(root, rif)
            if src is None:
                out.append("%s: frammento %s inesistente" % (e["id"], rif))
                continue
            rifiutati, _ = gate.check_code(root, lez[ultima], src)
            for f in sorted(rifiutati, key=rifiutati.get):
                out.append("%s: %s usa %s non spiegato fino a %s" % (e["id"], rif, f, lez[ultima]))
    out += _codice_schemi(root, lez)
    return out


_P_ID = re.compile(r"P\.\d{3}$")


def _palestra(e, pos):
    """Regola (f): controlli di forma sugli esercizi della palestra."""
    out = []
    if not _P_ID.match(e["id"]):
        out.append("%s: id della palestra non nella forma P.NNN" % e["id"])
    if e["g"] not in ("0", "1", "2", "3", "F"):
        out.append("%s: difficoltà %r non valida (0, 1, 2, 3 o F)" % (e["id"], e["g"]))
    if not e["lez"]:
        out.append("%s: data-lez mancante o vuoto" % e["id"])
    for l in e["lez"]:
        if l not in pos:
            out.append("%s: data-lez cita la lezione %s, che è inesistente" % (e["id"], l))
    for b, nome in (("ind1", "Indizio 1"), ("ind2", "Indizio 2"), ("sol", "soluzione")):
        if b not in e["blocchi"]:
            out.append("%s: manca il blocco %s (%s)" % (e["id"], b, nome))
    if not e["prova"]:
        out.append("%s: manca il riquadro Prova con" % e["id"])
    return out


def _codice_schemi(root, lez):
    """Regola (e): righe 'schema ID: ...' per i frammenti delle schede."""
    try:
        import schemi
    except ImportError:
        return []
    if not hasattr(schemi, "codice"):
        return []
    cat, out = schemi.load(root), []
    for sid, rifs in sorted(schemi.codice(root).items()):
        stem = cat[sid]["lez"]
        for rif in rifs:
            src = _snippet(root, rif)
            if src is None:
                out.append("schema %s: frammento %s inesistente" % (sid, rif))
                continue
            rifiutati, _ = gate.check_code(root, stem, src)
            for f in sorted(rifiutati, key=rifiutati.get):
                out.append("schema %s: %s usa %s non spiegato fino a %s" % (sid, rif, f, stem))
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--root", default=DEFAULT_ROOT)
    a = ap.parse_args(argv)
    try:
        p = problemi(a.root)
    except ValueError as e:
        print("ERRORE:", e)
        return 1
    for r in p:
        print(r)
    print("check-deps: %s" % ("%d problemi" % len(p) if p else "ok"))
    return 1 if p else 0


if __name__ == "__main__":
    sys.exit(main())
