#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della palestra: compila ogni code/palestra/NNN.c senza avvisi e verifica, per ogni
# caso "Prova con" scritto in site/palestra/NNN_*.html, che l'output coincida carattere per carattere.
# Ogni soluzione deve avere almeno un caso (un .c senza casi fa fallire il test).
DIR=$(cd "$(dirname "$0")" && pwd)
TMP=$(mktemp -d)
fail=0
ncasi=0
nprog=0

# 1. compilazione: zero avvisi ammessi. Il frammento /*@snip main*/ e' il programma intero.
for f in "$DIR"/[0-9][0-9][0-9].c; do
   b=$(basename "$f" .c)
   nprog=$((nprog + 1))
   if ! gcc -std=c89 -pedantic -Wall -Wextra -Werror -o "$TMP/$b" "$f" 2> "$TMP/$b.err"; then
      echo "ERRORE DI COMPILAZIONE: $b.c"; cat "$TMP/$b.err"; fail=1
   fi
done

# 2. estrazione dei casi dall'HTML (via exmeta). Una riga di "Prova con" ha la forma
#    <div><code>input</code> (<code>file</code>: <code>contenuto</code>, ...) → <code>uscita</code> (<code>file</code>: <code>contenuto</code>)</div>
#    A sinistra di "→": l'input da tastiera (assente o "—" = nessun input) e i file da creare prima dell'esecuzione;
#    il file speciale "argv" contiene gli argomenti sulla riga di comando, separati da spazi.
#    A destra: l'uscita su schermo e il contenuto atteso dei file dopo l'esecuzione.
#    Campi separati da \x1f; coppie file=contenuto separate da \x1e; il \n e' scritto come \n, "↵" come a capo.
#    L'unico parser delle righe "Prova con" e' tools/novice/exmeta.py (lo usa anche gate.py): qui lo si importa.
python3 -I - "$ROOT" > "$TMP/casi.tsv" <<'PY'
import os, re, sys
root = sys.argv[1]
sys.path.insert(0, os.path.join(root, 'tools', 'novice'))
import exmeta
f = lambda t: t.replace('\\', '\\\\').replace('\n', '\\n')
n_es = 0
for e in exmeta.load(root):
    if not e['file'].startswith(os.path.join('site', 'palestra') + os.sep):
        continue
    n_es += 1
    m = re.fullmatch(r'palestra/(\d+)\.c#main', e['codice'][0]) if e['codice'] else None
    if not m:
        sys.exit('nessun codice palestra/NNN.c#main in ' + e['file'])
    if not e['casi']:
        sys.exit('esercizio senza casi: ' + e['file'])
    for c in e['casi']:
        if 'saltato' in c:
            sys.exit('caso non eseguibile in %s: %s' % (e['file'], c['saltato']))
        print('\x1f'.join([m.group(1), f(c['inp']), f(c['out']), c['args'],
                           '\x1e'.join('%s=%s' % (a, f(b)) for a, b in c['fin'].items()),
                           '\x1e'.join('%s=%s' % (a, f(b)) for a, b in c['fout'].items())]))
if n_es == 0:
    sys.exit('nessun esercizio in site/palestra')
PY
if [ $? -ne 0 ]; then echo "ERRORE NELL'ESTRAZIONE DEI CASI"; exit 1; fi

# ogni soluzione deve avere almeno un caso nell'HTML (guardia contro i test vuoti)
for f in "$DIR"/[0-9][0-9][0-9].c; do
   b=$(basename "$f" .c)
   grep -q "^$b"$'\x1f' "$TMP/casi.tsv" || { echo "NESSUN CASO PER $b"; fail=1; }
done
[ "$nprog" -gt 0 ] || { echo "NESSUN PROGRAMMA"; fail=1; }

# 3. esecuzione dei casi, ciascuno in una cartella vuota (i programmi che usano file la trovano pulita)
while IFS=$'\x1f' read -r prog inp out args fin fout; do
   ncasi=$((ncasi + 1))
   if [ ! -x "$TMP/$prog" ]; then echo "MANCA IL PROGRAMMA $prog"; fail=1; continue; fi
   d=$(mktemp -d "$TMP/caso.XXXXXX")
   IFS=$'\x1e' read -ra v <<< "$fin"
   for e in "${v[@]}"; do printf '%b' "${e#*=}" > "$d/${e%%=*}"; done
   atteso=$(printf '%b' "$out")
   # shellcheck disable=SC2086
   ottenuto=$(cd "$d" && printf '%b\n' "$inp" | timeout 10 "$TMP/$prog" $args)
   rc=$?
   if [ "$rc" -ge 124 ]; then
      echo "USCITA ANOMALA $prog (stato $rc: segnale o tempo scaduto): input [$inp]"; fail=1
   fi
   if [ "$ottenuto" != "$atteso" ]; then
      echo "FALLITO $prog: input [$inp] argomenti [$args]"
      echo "   atteso:   [$atteso]"
      echo "   ottenuto: [$ottenuto]"
      fail=1
   fi
   IFS=$'\x1e' read -ra v <<< "$fout"
   for e in "${v[@]}"; do
      printf '%b' "${e#*=}" > "$d/atteso.tmp"
      if ! cmp -s "$d/atteso.tmp" "$d/${e%%=*}"; then
         echo "FALLITO $prog: input [$inp] file ${e%%=*}"; fail=1
      fi
   done
done < "$TMP/casi.tsv"

rm -rf "$TMP"
echo "$nprog programmi, $ncasi casi eseguiti"
if [ $fail -eq 0 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO ERRORI"; exit 1; fi
