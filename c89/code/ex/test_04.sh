#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della lezione 04: compila ogni ex/04_*.c senza avvisi e
# verifica, per ogni caso "Prova con" scritto nell'HTML, che l'output coincida
# carattere per carattere con quello atteso.
N=04
HTML=${ROOT}/site/ex/04_decisioni.html
DIR=$(cd "$(dirname "$0")" && pwd)
TMP=/tmp/test_ex_04
mkdir -p /tmp/test_ex_04
rm -f /tmp/test_ex_04/*
fail=0
ncasi=0

# 1. compilazione: zero avvisi ammessi
for f in "$DIR"/${N}_*.c; do
   b=$(basename "$f" .c)
   if ! gcc -std=c89 -pedantic -Wall -Wextra -Werror -o "$TMP/$b" "$f" 2> "$TMP/$b.err"; then
      echo "ERRORE DI COMPILAZIONE: $b.c"; cat "$TMP/$b.err"; fail=1
   fi
done

# 2. estrazione dei casi dall'HTML: file<TAB>input<TAB>output (a capo scritto come \n)
python3 - "$HTML" > "$TMP/casi.tsv" <<'PY'
import re, sys, html
s = open(sys.argv[1], encoding='utf-8').read()
for b in re.split(r'(?=<div class="ex)', s)[1:]:
    m = re.search(r'<!--code:ex/(\w+)\.c#main-->', b)
    if not m:
        sys.exit('esercizio senza codice: ' + b[:80])
    casi = re.findall(r'<div><code>(.*?)</code> → <code>(.*?)</code></div>', b)
    if not casi:
        sys.exit('esercizio senza casi: ' + m.group(1))
    for i, o in casi:
        f = lambda t: html.unescape(t).replace('\\', '\\\\').replace('↵', '\\n')
        print('%s\t%s\t%s' % (m.group(1), f(i), f(o)))
PY
if [ $? -ne 0 ]; then echo "ERRORE NELL'ESTRAZIONE DEI CASI"; exit 1; fi

# ogni soluzione deve avere almeno un caso nell'HTML
for f in "$DIR"/${N}_*.c; do
   b=$(basename "$f" .c)
   grep -q "^$b	" "$TMP/casi.tsv" || { echo "NESSUN CASO PER $b"; fail=1; }
done

# 3. esecuzione dei casi
while IFS=$'\t' read -r prog inp out; do
   ncasi=$((ncasi + 1))
   if [ ! -x "$TMP/$prog" ]; then echo "MANCA IL PROGRAMMA $prog"; fail=1; continue; fi
   atteso=$(printf '%b' "$out")
   ottenuto=$(printf '%b\n' "$inp" | timeout 5 "$TMP/$prog")
   if [ "$ottenuto" != "$atteso" ]; then
      echo "FALLITO $prog: input [$inp]"
      echo "   atteso:   [$atteso]"
      echo "   ottenuto: [$ottenuto]"
      fail=1
   fi
done < "$TMP/casi.tsv"

echo "$ncasi casi eseguiti"
if [ $fail -eq 0 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO ERRORI"; exit 1; fi
