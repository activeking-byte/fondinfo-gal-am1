"""Trasforma una traccia gdb grezza in dati compatti per lo stepper.

Valori non ancora assegnati: una variabile locale e' considerata "indeterminata"
finche' la funzione non esegue una riga che le assegna un valore (analisi del
testo della riga eseguita). Per gli array si guarda il singolo elemento.
"""
import json, sys, re

def assign_names(line):
    """nomi assegnati da una riga di codice (euristica sintattica)"""
    names = set()
    for m in re.finditer(r'\b([A-Za-z_]\w*)\s*(\[[^\]]*\]\s*)*(=(?!=)|\+\+|--|\+=|-=|\*=|/=|%=)', line):
        names.add(m.group(1))
    for m in re.finditer(r'(\+\+|--)\s*([A-Za-z_]\w*)', line):
        names.add(m.group(2))
    for m in re.finditer(r'&\s*([A-Za-z_]\w*)', line):
        names.add(m.group(1))
    return names

def heap_assigns(line):
    return [(m.group(1), m.group(2)) for m in re.finditer(r'\b(\w+)\s*->\s*(\w+)\s*=(?!=)', line)]

def compact(raw, inp, hide=()):
    src = raw['src'].split('\n')
    steps = raw['steps']
    heapids = {}
    def heaplabel(a):
        if a not in heapids: heapids[a] = 'N%d' % (len(heapids) + 1)
        return heapids[a]
    out = []
    prevchain = []
    nid = [0]
    assigned = {}     # inst -> set nomi
    arrinit = {}      # inst -> {nome: json elementi iniziali}
    lastline = {}     # inst -> ultima riga vista
    lastdisp = {}     # inst -> {nome: display} all'ultimo passo
    hass = {}         # label -> set campi assegnati
    freed = set()
    fullarr = {}
    for st in steps:
        amap = []
        for fi, fr in enumerate(st['stack']):
            for name, (a, es, n) in fr['addr'].items():
                amap.append((a, es, n, name, fi))
        def resolve(a):
            if a == 0: return 'NULL'
            for (b, es, n, name, fi) in amap:
                if b <= a < b + es * n:
                    k = (a - b) // es if es else 0
                    lab = name if n == 1 else '%s[%d]' % (name, k)
                    if fi > 0: lab += ' (%s)' % st['stack'][fi]['fn']
                    return lab
            return None
        heap = {}
        def disp(v):
            if isinstance(v, dict):
                if 'ptr' in v:
                    a = v['ptr']; r = resolve(a)
                    if r is None:
                        r = heaplabel(a)
                        if 'to' in v and r not in heap:
                            heap[r] = None
                            # il contenuto di un nodo liberato non vale piu': seguirlo farebbe nascere nodi mai creati
                            heap[r] = {} if r in freed else {k: disp(x) for k, x in v['to'].items()}
                    return {'p': r}
                if 'ch' in v: return {'c': v['ch']}
                if 'str' in v:
                    return {'s': [chr(c) if 32 <= c < 127 else ('\\0' if c == 0 else '?') for c in v['cells']]}
                return {'st': {k: disp(x) for k, x in v.items()}}
            if isinstance(v, list): return {'a': [disp(x) for x in v]}
            return v
        stack = list(reversed(st['stack']))
        chain = []
        for d, fr in enumerate(stack):
            if d < len(prevchain) and prevchain[d][0] == fr['fn'] and chain == prevchain[:d]:
                inst = prevchain[d][1]
            else:
                nid[0] += 1; inst = nid[0]
                assigned[inst] = set(fr['args'])
                arrinit[inst] = {k: json.dumps(v) for k, v in fr['vars'].items() if isinstance(v, list)}
                lastline[inst] = None; lastdisp[inst] = {}
            chain.append((fr['fn'], inst))
            # la riga precedente di questa istanza e' stata completata?
            ll = lastline[inst]
            if ll is not None and (ll != fr['line'] or d != len(stack) - 1 or True) and ll != fr['line']:
                text = src[ll - 1] if 0 < ll <= len(src) else ''
                assigned[inst] |= assign_names(text)
                for mm in re.finditer(r'\b(\w+)\s*(\[[^\]]*\]\s*)+=\s*[{"]', text):
                    fullarr.setdefault(inst, set()).add(mm.group(1))
                for var, field in heap_assigns(text):
                    dv = lastdisp[inst].get(var)
                    if isinstance(dv, dict) and 'p' in dv:
                        hass.setdefault(dv['p'], set()).add(field)
                m = re.search(r'free\((\w+)\)', text)
                if m:
                    dv = lastdisp[inst].get(m.group(1))
                    if isinstance(dv, dict) and 'p' in dv: freed.add(dv['p'])
            lastline[inst] = fr['line']
        prevchain = chain
        frames = []
        for d in range(len(stack) - 1, -1, -1):
            fr = stack[d]; inst = chain[d][1]
            vs = []
            ld = {}
            for name, v in fr['vars'].items():
                isarr = isinstance(v, list) and name not in fr['args']
                if name not in assigned[inst]:
                    if name not in hide: vs.append([name, None, 1])
                    continue
                dv = disp(v)
                ld[name] = dv
                if name in hide: continue
                if isarr and 'a' in dv and name not in fullarr.get(inst, ()):
                    init = json.loads(arrinit[inst].get(name, 'null')) or []
                    dv = {'a': [x if (i >= len(init) or json.dumps(v[i]) != json.dumps(init[i])) else None
                                for i, x in enumerate(dv['a'])]}
                vs.append([name, dv, 0])
            lastdisp[inst] = ld
            frames.append({'fn': fr['fn'], 'v': vs})
        hv = {}
        for lab, node in heap.items():
            if node is None: continue
            if lab in freed:
                hv[lab] = [['liberato', None]]
            else:
                hv[lab] = [[k, (x if k in hass.get(lab, ()) else None)] for k, x in node.items()]
        rec = {'l': st['line'], 'o': st['out'], 'f': frames, 'h': hv}
        if out and json.dumps(out[-1]) == json.dumps(rec):
            continue
        out.append(rec)
    return {'src': raw['src'], 'in': inp, 'steps': out}

def _declinit(src, name):
    return any(re.search(r'\b%s\s*(\[[^\]]*\]\s*)+=\s*[{"]' % re.escape(name), l) for l in src)

if __name__ == '__main__':
    name, inp = sys.argv[1], (sys.argv[2] if len(sys.argv) > 2 else '')
    raw = json.load(open('tr/%s.json' % name))
    hide = sys.argv[3].split(',') if len(sys.argv) > 3 else ()
    c = compact(raw, inp, hide)
    json.dump(c, open('tr/%s.c.json' % name, 'w'), separators=(',', ':'))
    print(name, len(c['steps']))
