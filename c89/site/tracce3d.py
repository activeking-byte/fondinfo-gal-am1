#!/usr/bin/env python3
"""Prepara i dati della vista 3D: site/tr/NOME.3d.json, un passo per ogni passo dello stepper.

  python3 site/tracce3d.py CARTELLA_DI_MEMORIA t18_insord t18_cancric

Serve solo per (ri)generare i dati: la build usa i file gia' pronti. I programmi girano in Memoria (il
visualizzatore 3D), poi ogni valore si confronta con la traccia classica: se uno solo differisce, si esce con errore.
"""
import json, os, re, sys

TR = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'tr')

def allinea(a, b):
    """Per ogni riga di a, la posizione in b: mai all'indietro, con meno differenze possibile."""
    n = len(b)
    costo = [abs(a[0] - y) for y in b]
    da = []
    for x in a[1:]:
        # c[j]: miglior passo precedente; restare sullo stesso passo costa qualcosa, saltarne uno costa meno
        nuovo, prov = [], []
        m, im = float('inf'), 0
        for j in range(n):
            resta = costo[j] + 0.5
            if resta < m: best, ib = resta, j
            else: best, ib = m, im
            nuovo.append(best + abs(x - b[j])); prov.append(ib)
            if costo[j] < m: m, im = costo[j], j
        costo = nuovo; da.append(prov)
    j = min(range(n), key=costo.__getitem__)
    out = [j]
    for prov in reversed(da):
        j = prov[j]; out.append(j)
    return out[::-1]

def foglie(v):
    """Valori semplici della scena, nell'ordine della traccia classica."""
    if v['k'] == 's': return [f for _, x in v['c'] for f in foglie(x)]
    if v['k'] == 'a': return [f for x in v['e'] for f in foglie(x)]
    return [v]

def foglie_classiche(d):
    if isinstance(d, dict) and 'a' in d: return [f for x in d['a'] for f in foglie_classiche(x)]
    if isinstance(d, dict) and 'st' in d: return [f for x in d['st'].values() for f in foglie_classiche(x)]
    return [d]

def indicata(v, ogg):
    """Nome della variabile a cui punta v, scritto come nella vista classica: x, oppure v[2]."""
    o = next(o for o in ogg if 'f' in o and v['c'] == ('g' if o['id'] == 'g' else 'f%s' % o['id']))
    for x in o['v']:
        for n, f in enumerate(foglie(x[2])):
            if f['i'] <= v['a'] < f['i'] + f['d']: return '%s[%d]' % (x[0], n) if x[2]['k'] == 'a' else x[0]

def uguale(c, v, nomi, ogg):
    if c is None: return True                       # la classica lo considera non ancora assegnato
    if isinstance(c, dict) and 'p' in c:
        if v['s'] == 'nullo': return c['p'] == 'NULL'
        if v['c'].startswith('b'): return nomi[int(v['c'][1:])] == c['p']
        return indicata(v, ogg) == re.sub(r' \(.*', '', c['p'])
    return not isinstance(c, (int, float)) or str(v.get('v')).split(' ')[0] == str(c) or float(v['v']) == c

def prepara(traccia, nome):
    with open(os.path.join(TR, nome + '.c.json'), encoding='utf-8') as fh: cl = json.load(fh)
    t = traccia.crea(cl['src'], cl['in'] + '\n', 2000)
    pos = allinea([s['l'] for s in cl['steps']], [p['r'] for p in t['passi']])
    ogg, confronti = t['oggetti'], 0
    nomi = {}
    for o in ogg:
        if 'f' not in o: nomi[o['id']] = o['nome'] = 'N%d' % (o['id'] + 1)      # come nella vista classica
    for k, (s, j) in enumerate(zip(cl['steps'], pos)):
        p = t['passi'][j]
        pila = [ogg[i] for i, _ in reversed(p['p'])]
        if [f['fn'] for f in s['f']] != [o['f'] for o in pila]: sys.exit('%s, passo %d: pila diversa' % (nome, k + 1))
        coppie = []
        for f, o in zip(s['f'], pila):
            v3 = {v[0]: v[2] for v in o['v']}
            coppie += [(f['fn'] + '.' + v[0], v[1], v3[v[0]]) for v in f['v'] if v[0] in v3]
        bl = {o['nome']: o for o in (ogg[i] for i in p['b'])}
        for n, campi in s['h'].items():
            if n not in bl and all(d is None for _, d in campi):
                print('avviso: %s, passo %d: la vista classica mostra %s, che il programma non ha mai creato' % (nome, k + 1, n))
                continue
            if campi[0][0] == 'liberato':
                if bl[n]['s'] == 1: sys.exit('%s, passo %d: %s non risulta liberato' % (nome, k + 1, n))
                continue
            v3 = dict(bl[n]['v']['c'])
            coppie += [(n + '.' + c, d, v3[c]) for c, d in campi]
        for dove, c, v in coppie:
            if c is None: continue
            a, b = foglie_classiche(c), foglie(v)
            if len(a) != len(b): continue           # stringhe: le due viste le scrivono in modo diverso
            for x, y in zip(a, b):
                confronti += 1
                if not uguale(x, y, nomi, pila + [ogg[p["g"]]] * (p["g"] >= 0)): sys.exit('%s, passo %d: %s vale %r qui e %r in 3D' % (nome, k + 1, dove, x, y))
    passi = [{'p': t['passi'][j]['p'], 'b': t['passi'][j]['b'], 'g': t['passi'][j]['g']} for j in pos]
    usati = sorted({i for p in passi for i in [x[0] for x in p['p']] + p['b'] + ([p['g']] if p['g'] >= 0 else [])})
    nuovo = {v: i for i, v in enumerate(usati)}
    for p in passi:
        p['p'] = [[nuovo[i], r] for i, r in p['p']]; p['b'] = [nuovo[i] for i in p['b']]
        if p['g'] >= 0: p['g'] = nuovo[p['g']]
    with open(os.path.join(TR, nome + '.3d.json'), 'w', encoding='utf-8', newline='\n') as fh:
        json.dump({'passi': passi, 'oggetti': [ogg[i] for i in usati], 'problemi': []}, fh, ensure_ascii=False, separators=(',', ':'))
    print('%s: %d passi, %d valori uguali alla vista classica' % (nome, len(passi), confronti))

if __name__ == '__main__':
    if len(sys.argv) < 3: sys.exit(__doc__)
    sys.path.insert(0, os.path.abspath(sys.argv[1]))
    import traccia
    for n in sys.argv[2:]: prepara(traccia, n)
