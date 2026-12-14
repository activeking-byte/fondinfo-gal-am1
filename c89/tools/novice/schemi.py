#!/usr/bin/env python3
"""Catalogo degli schemi: legge le schede site/schemi/ID.html.

Ogni scheda inizia con <!--schema {"id":"massimo","nome":"Massimo e minimo","lez":"06_metodo","cosa":"..."}-->,
dove lez e' il nome del file (senza .html) della lezione che introduce lo schema.
API: load(root) -> {id: {"nome", "lez"}}; codice(root) -> {id: ["schemi/ID.c#nome", ...]}.
Errori di formato (meta mancante, id diverso dal nome del file, lezione inesistente): ValueError.
"""
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dictionary import DEFAULT_ROOT

_META = re.compile(r"<!--schema (\{.*?\})-->\n", re.S)
_CODE = re.compile(r"<!--code:([\w./]+#\w+)(?:\|.*?)?-->")


def _schede(root):
    for p in sorted(glob.glob(os.path.join(root, "site", "schemi", "*.html"))):
        with open(p, encoding="utf-8") as f:
            yield os.path.basename(p)[:-5], f.read()


def _meta(root, sid, testo):
    m = _META.match(testo)
    if not m:
        raise ValueError("scheda %s: manca la riga <!--schema {...}-->" % sid)
    meta = json.loads(m.group(1))
    if meta.get("id") != sid:
        raise ValueError("scheda %s: id %r diverso dal nome del file" % (sid, meta.get("id")))
    if not meta.get("nome"):
        raise ValueError("scheda %s: nome mancante" % sid)
    if not os.path.exists(os.path.join(root, "site", "ch", "%s.html" % meta.get("lez"))):
        raise ValueError("scheda %s: lezione %s inesistente" % (sid, meta.get("lez")))
    out = {"nome": meta["nome"], "lez": meta["lez"]}
    if meta.get("cosa"):
        out["cosa"] = meta["cosa"]
    return out


def load(root=None):
    root = root or DEFAULT_ROOT
    return {sid: _meta(root, sid, t) for sid, t in _schede(root)}


def codice(root=None):
    root = root or DEFAULT_ROOT
    return {sid: _CODE.findall(t) for sid, t in _schede(root)}


if __name__ == "__main__":
    for k, v in load().items():
        print("%-14s %-12s %s" % (k, v["lez"], v["nome"]))
