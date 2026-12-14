#!/usr/bin/env python3
import re, os, glob, json, html, sys, gzip, base64
R = os.path.dirname(os.path.abspath(__file__))
CODE = os.path.join(R, '..', 'code')

KW = set("""auto break case char const continue default do double else enum extern float for goto
if int long register return short signed sizeof static struct switch typedef union unsigned void
volatile while""".split())
LIB = set("""printf scanf fprintf fscanf fopen fclose fread fwrite fgetc fputc fgets fputs fseek ftell
rewind feof ferror malloc free strlen strcpy strcmp strcat strstr sprintf sscanf NULL EOF FILE SEEK_SET
SEEK_END SEEK_CUR stdin stdout stderr getchar putchar""".split())
TOK = re.compile(r'(?P<com>/\*.*?\*/)|(?P<pre>^[ \t]*#[^\n]*)|(?P<str>"(?:\\.|[^"\\])*")|'
                 r"(?P<chr>'(?:\\.|[^'\\])')|(?P<num>\b\d+(?:\.\d+)?[fF]?\b)|(?P<id>[A-Za-z_]\w*)", re.S | re.M)

def hl(src):
    out, pos = [], 0
    for m in TOK.finditer(src):
        out.append(html.escape(src[pos:m.start()]))
        t, k = m.group(0), m.lastgroup
        e = html.escape(t)
        if k == 'id':
            if t in KW: e = '<span class="k_">%s</span>' % e
            elif t in LIB: e = '<span class="l_">%s</span>' % e
            elif re.match(r'[A-Z][A-Z0-9_]+$', t): e = '<span class="m_">%s</span>' % e
        else:
            e = '<span class="%s_">%s</span>' % ({'com': 'c', 'pre': 'p', 'str': 's', 'chr': 's', 'num': 'n'}[k], e)
        out.append(e)
        pos = m.end()
    out.append(html.escape(src[pos:]))
    return ''.join(out)

_cache = {}
def snippet(fname, name):
    if fname not in _cache:
        with open(os.path.join(CODE, fname), encoding='utf-8') as fh: _cache[fname] = fh.read()
    m = re.search(r'/\*@snip %s\*/\n(.*?)/\*@end\*/' % re.escape(name), _cache[fname], re.S)
    if not m: sys.exit('snippet mancante %s#%s' % (fname, name))
    return re.sub(r'[ \t]*/\*@(snip \w+|end)\*/\n?', '', m.group(1)).rstrip()

def code_block(m):
    fname, name = m.group(1).split('#')
    cap = m.group(2) or ''
    return ('<figure class="code"><figcaption><span>%s</span><span>%s</span></figcaption><pre><code>%s</code></pre></figure>'
            % (html.escape(cap), html.escape(fname), hl(snippet(fname, name))))

def inline_c(m):
    return '<figure class="code"><pre><code>%s</code></pre></figure>' % hl(html.unescape(m.group(1)).strip('\n'))

used = set()
def trace_block(m):
    name, title, notes = m.group(1), m.group(2) or '', m.group(3) or '{}'
    json.loads(notes)
    used.add(name)
    return '<div class="trace" data-t="%s" data-title="%s"><script type="application/json">%s</script></div>' % (
        name, html.escape(title), notes)

EX_ID = re.compile(r'(<div class="ex(?: [^"]*)?")[^>]*data-id="([^"]+)"')
SCHEMI, EXS = [], {}

def moduli_3d():
    """La scena 3D e l'interprete del Laboratorio (site/tre_d/*.js) compressi in un testo solo: la pagina lo apre solo quando serve."""
    m = {}
    for f in ('three.core', 'three.module', 'OrbitControls', 'disposizione', 'scena', 'c89'):
        with open(os.path.join(R, 'tre_d', f + '.js'), encoding='utf-8') as fh: m[f] = fh.read()
    return base64.b64encode(gzip.compress(json.dumps(m, ensure_ascii=False).encode('utf-8'), 9, mtime=0)).decode('ascii')

def prefissi(metas):
    """Prefisso numerico del file della lezione (`08`, `02b`) -> (nome del file senza estensione, id della lezione)."""
    pref = {}
    for f in sorted(glob.glob(os.path.join(R, 'ch', '*.html'))):
        stem = os.path.basename(f)[:-5]
        pref[stem.split('_')[0]] = (stem, metas[len(pref)]['id'])
    return pref

def schemi_parts(pref):
    """Schede degli schemi: <template id="S-ID">, SCHEMI = [{id, nome, lez, usatoDa}], EXS = {id: [lezione, titolo]}."""
    sys.path.insert(0, os.path.join(R, '..', 'tools', 'novice'))
    import exmeta, schemi
    root = os.path.join(R, '..')
    try:
        cat = schemi.load(root)
    except ValueError as e:
        sys.exit(str(e))
    stem_id = dict(pref.values())
    usato = {k: [] for k in cat}
    for e in exmeta.load(root):
        if e['file'].replace(os.sep, '/').startswith('site/palestra/'):
            lezione = 'palestra'
        elif e['id'].split('.')[0] in pref:
            lezione = pref[e['id'].split('.')[0]][1]
        else:
            sys.exit('prefisso di lezione sconosciuto in %s (%s)' % (e['id'], e['file']))
        EXS[e['id']] = [lezione, e['titolo']]
        for sid in e['schemi']:
            if sid not in usato: sys.exit('schema sconosciuto %s in %s' % (sid, e['id']))
            usato[sid].append(e['id'])
    out = []
    for sid in sorted(cat, key=lambda k: (cat[k]['lez'], k)):
        s = open(os.path.join(R, 'schemi', sid + '.html'), encoding='utf-8').read()
        body = s[s.index('-->') + 3:]
        body = re.sub(r'<!--code:([\w./]+#\w+)(?:\|(.*?))?-->', code_block, body)
        body = re.sub(r'<pre class="c">(.*?)</pre>', inline_c, body, flags=re.S)
        if not cat[sid].get('cosa'): sys.exit('scheda %s: manca "cosa"' % sid)
        SCHEMI.append({'id': sid, 'nome': cat[sid]['nome'], 'cosa': cat[sid]['cosa'], 'lez': stem_id[cat[sid]['lez']], 'usatoDa': usato[sid]})
        out.append('<template id="S-%s">%s</template>' % (sid, body))
    for k in list(EXS):
        if not any(k in x['usatoDa'] for x in SCHEMI): del EXS[k]
    return out

PALESTRA = []

def palestra_parts(pref):
    """Esercizi della palestra: <template id="P-ID">, PALESTRA = [{id, titolo, g, lez: [id lezione], schemi}]."""
    sys.path.insert(0, os.path.join(R, '..', 'tools', 'novice'))
    import exmeta
    root = os.path.join(R, '..')
    out = []
    for e in exmeta.load(root):
        if not e['file'].replace(os.sep, '/').startswith('site/palestra/'):
            continue
        for l in e['lez']:
            if l not in pref: sys.exit('lezione sconosciuta %s in %s' % (l, e['id']))
        body = open(os.path.join(root, e['file']), encoding='utf-8').read()
        body = re.sub(r'<!--code:([\w./]+#\w+)(?:\|(.*?))?-->', code_block, body)
        body = re.sub(r'<pre class="c">(.*?)</pre>', inline_c, body, flags=re.S)
        PALESTRA.append({'id': e['id'], 'titolo': e['titolo'], 'g': e['g'],
                         'lez': [pref[l][1] for l in e['lez']], 'schemi': e['schemi']})
        out.append('<template id="P-%s">%s</template>' % (e['id'], body))
    return out

TAPPE = ('capire', 'vedere', 'allenarsi')

def _fine_div(h, a):
    """Indice subito dopo il </div> che chiude il <div> aperto in h[a:]."""
    depth = 0
    for m in re.finditer(r'<div\b|</div>', h[a:]):
        depth += 1 if m.group(0) != '</div>' else -1
        if depth == 0:
            return a + m.end()
    return len(h)

def split_tappe(h):
    """Divide il corpo di una lezione (scala compresa, segnaposto non ancora espansi) in tre tappe.

    allenarsi: dalla scala (<h2>Esercizi…, o il primo <h3 class="step">) fino alla sintesi;
    vedere: sezioni <h2> con una traccia o la sezione Verifica; capire: il resto.
    Il marcatore <!--tappa:N--> in una sezione prevale. La prima sintesi va in fondo a vedere
    (o a capire se vedere e' vuota). Ritorna {'capire','vedere','allenarsi'} (stringhe, anche vuote)."""
    sum_html = ''
    a = h.find('<div class="sum"')
    if a >= 0:
        b = _fine_div(h, a)
        sum_html = h[a:b] + h[b:]
        h = h[:a]
    m = re.search(r'<h2[^>]*>\s*Esercizi', h) or re.search(r'<h3 class="step"', h)
    scala = ''
    if m:
        h, scala = h[:m.start()], h[m.start():]
    out = {t: [] for t in TAPPE}
    for i, sec in enumerate(re.split(r'(?=<h2[\s>])', h)):
        if not sec.strip():
            continue
        mk = re.search(r'<!--tappa:([123])-->', sec)
        if mk:
            t = TAPPE[int(mk.group(1)) - 1]
        elif i > 0 and ('<!--trace:' in sec or re.match(r'<h2[^>]*>\s*Verifica', sec)):
            t = 'vedere'
        else:
            t = 'capire'
        out[t].append(sec)
    out['allenarsi'].append(scala)
    res = {t: ''.join(v).strip('\n') for t, v in out.items()}
    if sum_html:
        t = 'vedere' if res['vedere'] else 'capire'
        res[t] = (res[t] + '\n\n' + sum_html.strip('\n')).strip('\n')
    return res

def wrap_gradini(h):
    """Racchiude ogni gradino (<h3 class="step">…) in <details class="gr">, il primo aperto."""
    parts = re.split(r'(?=<h3 class="step")', h)
    out = [parts[0]]
    for i, p in enumerate(parts[1:]):
        m = re.match(r'<h3 class="step">(.*?)</h3>\n?', p, re.S)
        out.append('<details class="gr"%s><summary>%s</summary>\n%s</details>\n'
                   % (' open' if i == 0 else '', m.group(1), p[m.end():].rstrip('\n')))
    return ''.join(out)

def expand(body):
    body = re.sub(r'<!--code:([\w./]+#\w+)(?:\|(.*?))?-->', code_block, body)
    body = re.sub(r'<pre class="c">(.*?)</pre>', inline_c, body, flags=re.S)
    body = re.sub(r'<!--trace:(\w+)(?:\|(.*?))?(?:\|(\{.*?\}))?-->', trace_block, body, flags=re.S)
    return EX_ID.sub(lambda m: '%s id="ex-%s"%s' % (m.group(1), m.group(2), m.group(0)[len(m.group(1)):]), body)

def emit_tappe(t):
    """Tappe non vuote -> <section data-tappa=…>, con i segnaposto espansi."""
    out = []
    for k in TAPPE:
        if not t[k].strip():
            continue
        body = wrap_gradini(t[k]) if k == 'allenarsi' else t[k]
        out.append('<section data-tappa="%s">\n%s\n</section>' % (k, expand(body)))
    return '\n'.join(out)

def lesson_body(f):
    """(meta, corpo) di site/ch/NN_id.html con la scala di site/ex/ gia' inserita."""
    s = open(f, encoding='utf-8').read()
    mm = re.match(r'<!--meta (.*?)-->\n', s, re.S)
    meta = json.loads(mm.group(1)); body = s[mm.end():]
    exf = os.path.join(R, 'ex', os.path.basename(f))
    if os.path.exists(exf):
        fr = open(exf, encoding='utf-8').read()
        a = body.find('<h2>Esercizi</h2>')
        b = body.find('<div class="sum">')
        if b < 0:
            sys.exit('sintesi non trovata in ' + f)
        if a < 0 or a > b:
            a = b
        body = body[:a] + fr + '\n' + body[b:]
    return meta, body

def main():
    tpl = open(os.path.join(R, 'template.html'), encoding='utf-8').read()
    metas, parts = [], []
    for f in sorted(glob.glob(os.path.join(R, 'ch', '*.html'))):
        meta, body = lesson_body(f)
        body = emit_tappe(split_tappe(body))
        metas.append(meta)
        parts.append('<template id="L-%s">%s</template>' % (meta['id'], body))
    ids = {m['id'] for m in metas}
    for m in metas:
        for r in m['req']:
            if r not in ids: sys.exit('prerequisito sconosciuto %s in %s' % (r, m['id']))
    pref = prefissi(metas)
    parts += schemi_parts(pref)
    parts += palestra_parts(pref)
    traces = {}
    for name in sorted(used):
        d = json.load(open(os.path.join(R, 'tr', name + '.c.json')))
        lines = hl(d['src'].rstrip('\n')).split('\n')
        traces[name] = {'lines': lines, 'in': d['in'], 'steps': d['steps']}
        f3 = os.path.join(R, 'tr', name + '.3d.json')
        if os.path.exists(f3):
            with open(f3, encoding='utf-8') as fh: d3 = json.load(fh)
            if len(d3['passi']) != len(d['steps']): sys.exit('%s.3d.json non corrisponde alla traccia: rigenerarlo con tracce3d.py' % name)
            traces[name]['d3'] = d3
    out = (tpl.replace('{{LESSONS}}', '\n'.join(parts))
              .replace('{{META}}', json.dumps(metas, ensure_ascii=False))
              .replace('{{SCHEMI}}', json.dumps(SCHEMI, ensure_ascii=False).replace('</', '<\\/'))
              .replace('{{PALESTRA}}', json.dumps(PALESTRA, ensure_ascii=False).replace('</', '<\\/'))
              .replace('{{EX}}', json.dumps(EXS, ensure_ascii=False).replace('</', '<\\/'))
              .replace('{{TRACES}}', json.dumps(traces, separators=(',', ':')).replace('</', '<\\/')))
    out = out.replace('{{TRE_D}}', moduli_3d())
    open(os.path.join(R, '..', 'dist', 'C89_piramide.html'), 'w', encoding='utf-8', newline='\n').write(out)
    print('ok', len(out), 'byte,', len(metas), 'lezioni,', len(PALESTRA), 'esercizi di palestra,', len(traces), 'tracce')

if __name__ == '__main__':
    main()
