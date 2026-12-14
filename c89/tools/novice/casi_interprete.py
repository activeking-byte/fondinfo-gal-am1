#!/usr/bin/env python3
"""Stampa in JSON i casi "Prova con" di tutte le soluzioni in C, per tools/novice/test_interprete.mjs."""
import json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exmeta

NESSUNO = ('—', '(il programma non legge nulla)')
out = []
for e in exmeta.load():
    if e['carta'] or not e['codice'] or not e['codice'][0].startswith(('ex/', 'palestra/')): continue
    for c in e['casi']:
        if 'saltato' in c: continue
        out.append({'id': e['id'], 'programma': 'code/' + e['codice'][0].split('#')[0], 'inp': '' if c['inp'] in NESSUNO else c['inp'],
                    'args': c['args'], 'fin': c['fin'], 'out': c['out'], 'fout': c['fout']})
json.dump(out, sys.stdout, ensure_ascii=True)
