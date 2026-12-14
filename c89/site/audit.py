#!/usr/bin/env python3
"""Controlla che ogni lezione usi solo concetti gia' spiegati, sul codice e sul testo dei frammenti."""
import re, os, glob, json, sys
R = os.path.dirname(os.path.abspath(__file__)); CODE = os.path.join(R, '..', 'code')
ORDER = ['macchina','programma','bit','lab','decisioni','cicli','metodo','algoritmi','array','algarray',
         'stringhe','matrici','funzioni','puntatori','parametri','struct','ricorsione','progric','dinamica','liste','file','esame']
# (regex sul codice, prima lezione in cui e' ammesso, descrizione)
RULES = [
  (r'\bif\s*\(|\bswitch\s*\(', 'decisioni', 'if/switch'),
  (r'\bwhile\s*\(|\bfor\s*\(|\bdo\b', 'cicli', 'cicli'),
  (r'\b\w+\s*\[\s*\w*\s*\]\s*(=|;|,)', 'array', 'array'),
  (r'#include\s*<string\.h>', 'stringhe', 'string.h'),
  (r'^\s*(int|void|float|double|char|long|Lista|\w+)\s+\*?(?!main\b)[A-Za-z_]\w*\s*\([^;]*\)\s*$', 'funzioni', 'funzioni diverse da main'),
  (r'\w\s*\*\s*\w+\s*[;,=)]|&\s*\w+\s*\)|\*\s*\(', 'puntatori', 'puntatori'),
  (r'->', 'struct', 'freccia ->'),
  (r'\bstruct\b|\btypedef\b', 'struct', 'struct/typedef'),
  (r'\bmalloc\b|\bfree\s*\(', 'dinamica', 'malloc/free'),
  (r'\bFILE\b|\bfopen\b|\bargv\b|\bargc\b', 'file', 'file/argv'),
]
def snippet_code(ref):
    fname, name = ref.split('#')
    s = open(os.path.join(CODE, fname), encoding='utf-8').read()
    m = re.search(r'/\*@snip %s\*/\n(.*?)/\*@end\*/' % re.escape(name), s, re.S)
    return m.group(1) if m else ''
bad = 0
for f in sorted(glob.glob(os.path.join(R, 'ch', '*.html'))):
    s = open(f, encoding='utf-8').read()
    meta = json.loads(re.match(r'<!--meta (.*?)-->', s, re.S).group(1))
    exf = os.path.join(R, 'ex', os.path.basename(f))
    if os.path.exists(exf):
        s = s + open(exf, encoding='utf-8').read()
    lv = ORDER.index(meta['id'])
    refs = re.findall(r'<!--code:([\w./]+#\w+)', s)
    for ref in refs:
        code = snippet_code(ref)
        # il terminatore scanf("%d", &n) usa & ma non e' "puntatori": escludi le scanf
        code_np = re.sub(r'scanf\s*\([^;]*\);', '', code)
        for rx, first, desc in RULES:
            target = code_np if desc == 'puntatori' else code
            if desc == 'puntatori':
                target = re.sub(r'/\*.*?\*/', '', target, flags=re.S)
                target = re.sub(r'\w+\s*\*\s*\w+\s*[+\-/]', '', target)  # moltiplicazioni
            if lv < ORDER.index(first) and re.search(rx, target, re.M):
                if desc in ('if/switch','cicli') and meta['id'] in ('macchina','bit'):
                    pass
                print('%-10s %-28s usa %s (ammesso da %s)' % (meta['id'], ref, desc, first)); bad += 1
print('problemi:', bad)
