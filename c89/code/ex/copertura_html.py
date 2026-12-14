#!/usr/bin/env python3
"""Controllo inverso dei test_NN.sh: ogni caso "Prova con" dell'HTML deve essere provato dallo script.

Uso: python3 -I copertura_html.py HTML FATTI
FATTI: una riga per caso provato dallo script, campi separati da tab, "\\n" letterale per l'a capo:
   programma  input  uscita                                  (lezioni 08-15)
   programma  input  argomenti  uscita                         (lezione 20, con --lez20 davanti ai due argomenti)
Stampa i casi dell'HTML non provati ed esce con 1 (anche se l'HTML non ha alcun caso).
"""
import html
import re
import sys

NESSUN_INPUT = ("—", "(il programma non legge nulla)")


def dec(t):
    return t.replace("\\n", "\n").rstrip("\n")


def casi_html(s):
    """(programma, input, uscita) per ogni riga dei blocchi `<div class="prova">` di ogni esercizio con codice."""
    out = []
    for blk in re.split(r'(?=<div class="ex[ "])', s)[1:]:
        m = re.search(r"<!--code:ex/(\w+)\.c#\w+", blk)
        for pv in re.findall(r'<div class="prova">(.*?)\n</div>', blk, re.S):
            for riga in re.findall(r"<div>(.*?)</div>", pv, re.S):
                if " → " not in riga:
                    continue
                cs = [html.unescape(c).replace("↵", "\n") for c in re.findall(r"<code>(.*?)</code>", riga, re.S)]
                if len(cs) < 2:
                    continue
                inp = "" if cs[0] in NESSUN_INPUT else cs[0]
                out.append((m.group(1) if m else "?", inp.rstrip("\n"), cs[-1].rstrip("\n"), riga))
    return out


def main_20(htmlfile, fatti_file):
    """Lezione 20: i casi vengono da exmeta; il programma e' il primo `code:ex/NN_G_K.c` della soluzione."""
    import os
    sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tools", "novice"))
    import exmeta
    root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
    rel = os.path.relpath(os.path.abspath(htmlfile), root)
    fatti = []
    with open(fatti_file, encoding="utf-8") as f:
        for r in f:
            c = r.rstrip("\n").split("\t")
            fatti.append((c[0], dec(c[1]), dec(c[2]), dec(c[3])))
    n = bad = 0
    for e in exmeta.load(root):
        if e["file"] != rel or not e["codice"]:
            continue
        prog = re.match(r"ex/(\w+)\.c", e["codice"][0]).group(1)
        for k in e["casi"]:
            n += 1
            if "saltato" in k:
                dx = k["saltato"].split(" → ", 1)[1]
                ok = any(p == prog and o.split("\n")[0] in dx for p, i, a, o in fatti)
            else:
                ok = (prog, k["inp"].rstrip("\n"), k["args"], k["out"].rstrip("\n")) in set((p, i, a, o) for p, i, a, o in fatti)
            if not ok:
                print("CASO HTML NON PROVATO:", e["id"], k.get("saltato") or (prog, k["inp"], k["args"], k["out"]))
                bad = 1
    print('casi "Prova con" nell\'HTML:', n)
    if not n:
        print('NESSUN CASO "Prova con" TROVATO NELL\'HTML')
        bad = 1
    return bad


def main(argv):
    if argv[0] == "--lez20":
        return main_20(argv[1], argv[2])
    with open(argv[0], encoding="utf-8") as f:
        s = f.read()
    fatti = set()
    with open(argv[1], encoding="utf-8") as f:
        for r in f:
            c = r.rstrip("\n").split("\t")
            fatti.add((c[0].replace(".c", ""), dec(c[1]), dec(c[2])))
    casi = casi_html(s)
    bad = 0
    for prog, inp, out, riga in casi:
        if (prog, inp, out) not in fatti:
            print("CASO HTML NON PROVATO:", (prog, inp, out))
            bad = 1
    print('casi "Prova con" nell\'HTML:', len(casi))
    if not casi:
        print('NESSUN CASO "Prova con" TROVATO NELL\'HTML')
        bad = 1
    return bad


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
