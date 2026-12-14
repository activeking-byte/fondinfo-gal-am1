# eseguito dentro gdb: registra ogni passo
import gdb, json, os
SRC = os.environ['TR_SRC']; OUT = os.environ['TR_OUT']; INP = os.environ.get('TR_IN','/dev/null')
MAXS = int(os.environ.get('TR_MAX','400'))
gdb.execute('set pagination off'); gdb.execute('set confirm off')
gdb.execute('set print elements 40'); gdb.execute('set print repeats 0')
gdb.execute('break main')
gdb.execute('run < %s > /tmp/tr_out.txt' % INP)
steps = []
def val(v, depth=0):
    t = v.type.strip_typedefs()
    try:
        if t.code == gdb.TYPE_CODE_ARRAY:
            et = t.target().strip_typedefs()
            n = t.range()[1] + 1
            if et.code == gdb.TYPE_CODE_INT and et.sizeof == 1:
                s = ''
                for i in range(n):
                    c = int(v[i])
                    if c == 0: break
                    s += chr(c) if 32 <= c < 127 else '?'
                return {'str': s, 'cells': [int(v[i]) for i in range(n)]}
            return [val(v[i], depth) for i in range(n)]
        if t.code == gdb.TYPE_CODE_STRUCT:
            return {f.name: val(v[f.name], depth) for f in t.fields()}
        if t.code == gdb.TYPE_CODE_PTR:
            a = int(v)
            r = {'ptr': a}
            tt = t.target().strip_typedefs()
            if a and tt.code == gdb.TYPE_CODE_STRUCT and depth < 10:
                try:
                    r['to'] = val(v.dereference(), depth + 1)
                except Exception:
                    pass
            return r
        if t.code == gdb.TYPE_CODE_FLT:
            return round(float(v), 4)
        if t.code == gdb.TYPE_CODE_INT and t.sizeof == 1:
            c = int(v); return {'ch': chr(c) if 32 <= c < 127 else ('\\n' if c == 10 else ('\\0' if c == 0 else str(c)))}
        return int(v)
    except Exception as e:
        return '?'
def frames():
    out = []
    f = gdb.newest_frame()
    while f is not None:
        sal = f.find_sal()
        if sal.symtab is None or not sal.symtab.filename.endswith(os.path.basename(SRC)):
            f = f.older(); continue
        loc = {}
        try:
            b = f.block()
            while b and not b.is_global and not b.is_static:
                for s in b:
                    if (s.is_variable or s.is_argument) and s.name not in loc:
                        loc[s.name] = val(s.value(f))
                if b.function: break
                b = b.superblock
        except RuntimeError:
            pass
        addrs = {}
        try:
            b = f.block()
            while b and not b.is_global and not b.is_static:
                for s in b:
                    if s.is_variable or s.is_argument:
                        try:
                            vv = s.value(f); tt = vv.type.strip_typedefs()
                            if tt.code == gdb.TYPE_CODE_ARRAY:
                                es = tt.target().sizeof; n = tt.sizeof // es if es else 1
                            else:
                                es = tt.sizeof; n = 1
                            addrs[s.name] = [int(vv.address), es, n]
                        except Exception: pass
                if b.function: break
                b = b.superblock
        except RuntimeError: pass
        args = []
        try:
            for sy in f.block():
                if sy.is_argument: args.append(sy.name)
        except RuntimeError: pass
        out.append({'fn': f.name(), 'line': sal.line, 'vars': loc, 'addr': addrs, 'args': args})
        f = f.older()
    return out
prev_out = ''
while len(steps) < MAXS:
    try:
        fr = frames()
    except gdb.error:
        break
    if not fr: break
    o = open('/tmp/tr_out.txt').read()
    steps.append({'line': fr[0]['line'], 'stack': fr, 'out': o})
    try:
        gdb.execute('step', to_string=True)
    except gdb.error:
        break
    try:
        if gdb.selected_inferior().pid == 0: break
    except Exception: break
    # se siamo finiti in codice senza sorgente, esci con finish
    try:
        sal = gdb.selected_frame().find_sal()
        if sal.symtab is None or not sal.symtab.filename.endswith(os.path.basename(SRC)):
            gdb.execute('finish', to_string=True)
    except gdb.error:
        break
o = open('/tmp/tr_out.txt').read()
if steps and steps[-1]['out'] != o:
    steps.append(dict(steps[-1], out=o))
json.dump({'src': open(SRC).read(), 'steps': steps}, open(OUT, 'w'))
try:
    gdb.execute('kill')
except gdb.error:
    pass
