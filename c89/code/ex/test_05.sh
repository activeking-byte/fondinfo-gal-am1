#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della scala di esercizi della lezione 5 (cicli).
# Uso: bash test_05.sh   (da qualunque cartella)
# In ingresso e in uscita il simbolo ↵ indica un a capo, come nei blocchi "Prova con".

DIR=$(cd "$(dirname "$0")" && pwd)
HTML=${ROOT}/site/ex/05_cicli.html
TMP=$(mktemp -d)
FAIL=0
: > "$TMP/fatti"

compila() {
   gcc -std=c89 -pedantic -Wall -Wextra -Werror -o "$TMP/$1" "$DIR/$1.c" \
      || { echo "ERRORE di compilazione: $1.c"; FAIL=1; }
}

# t file ingresso atteso
t() {
   printf '%s\t%s\t%s\n' "$1" "$2" "$3" >> "$TMP/fatti"
   printf '%s\n' "$2" | sed 's/↵/\n/g' > "$TMP/in"
   if [ -z "$3" ]; then : > "$TMP/atteso"         # nessuna riga in uscita
   else printf '%s\n' "$3" | sed 's/↵/\n/g' > "$TMP/atteso"; fi
   if [ ! -x "$TMP/$1" ]; then echo "MANCA eseguibile $1"; FAIL=1; return; fi
   timeout 5 "$TMP/$1" < "$TMP/in" > "$TMP/out" 2>&1
   if ! cmp -s "$TMP/out" "$TMP/atteso"; then
      echo "FALLITO $1 con ingresso [$2]"
      diff "$TMP/atteso" "$TMP/out" | sed 's/^/   /'
      FAIL=1
   fi
}

for f in 05_0_1 05_0_2 05_0_3 05_0_4 05_0_5 05_0_6 05_1_1 05_1_2 05_1_3 05_1_4 05_1_5 05_2_1 05_2_2 05_2_3 05_2_4 \
         05_3_1 05_3_2 05_3_3 05_F_1 05_R_1 05_R_2; do compila $f; done

t 05_0_1 '(il programma non legge nulla)' '1↵2↵3↵4↵5'
t 05_0_2 '(il programma non legge nulla)' '2↵4↵6↵8↵10'
t 05_0_3 '3' '3↵2↵1'
t 05_0_3 '1' '1'
t 05_0_3 '5' '5↵4↵3↵2↵1'
t 05_0_4 '3' 'ciao↵ciao↵ciao'
t 05_0_4 '1' 'ciao'
t 05_0_4 '0' 'ciao'
t 05_0_5 '10' '3'
t 05_0_5 '2' '0'
t 05_0_5 '9' '3'
t 05_0_6 '4' '10'
t 05_0_6 '1' '1'
t 05_0_6 '100' '5050'
t 05_1_1 '4' '1↵2↵3↵4'
t 05_1_1 '1' '1'
t 05_1_2 '3' '3↵2↵1↵0↵via'
t 05_1_2 '0' '0↵via'
t 05_1_3 '3 20' '3'
t 05_1_3 '25 20' '0'
t 05_1_3 '5 5' '1'
t 05_1_4 '0↵15↵7' 'letto 7'
t 05_1_4 '5' 'letto 5'
t 05_1_4 '-3↵11↵10' 'letto 10'
t 05_1_5 '2' '1 1↵2 3↵fine 3 3'
t 05_1_5 '0' 'fine 1 0'
t 05_1_5 '4' '1 1↵2 3↵3 6↵4 10↵fine 5 10'          # risposta della traccia
t 05_2_1 '3' '3 6 9 12 15 18 21 24 27 30'
t 05_2_1 '0↵12↵7' '7 14 21 28 35 42 49 56 63 70'
t 05_2_1 '1' '1 2 3 4 5 6 7 8 9 10'
t 05_2_2 '12' '1↵2↵3↵4↵6↵12'
t 05_2_2 '7' '1↵7'
t 05_2_2 '1' '1'
t 05_2_3 '3 100' '81'
t 05_2_3 '10 1000' '1000'
t 05_2_3 '2 1' '1'
t 05_2_4 '5' '5↵3↵2↵1'
t 05_2_4 '6' '6↵4↵3↵2↵1'
t 05_2_4 '1' '1'
t 05_2_4 '12' '12↵10↵8↵7↵6↵4↵3↵2↵1'              # risposta della traccia
t 05_3_1 '13' 'primo'
t 05_3_1 '91' 'non primo: divisibile per 7'
t 05_3_1 '2' 'primo'
t 05_3_2 '6' '6↵3↵10↵5↵16↵8↵4↵2↵1↵passi: 8'
t 05_3_2 '1' '1↵passi: 0'
t 05_3_2 '3' '3↵10↵5↵16↵8↵4↵2↵1↵passi: 7'        # esempio del testo
t 05_3_3 '4' '3 3↵0 5↵2'
t 05_3_3 '1' '0 3↵1'
t 05_3_3 '0' '-1 3↵1'
t 05_3_3 '10' '9 3↵6 5↵1 7↵-6 9↵4'                # risposta della traccia
t 05_F_1 '19' 'radice 4 resto 3'
t 05_F_1 '-5↵16' 'radice 4 resto 0'
t 05_F_1 '0' 'radice 0 resto 0'

t 05_R_1 '-40 -30 5' '-40 -40.00↵-35 -31.00↵-30 -22.00'
t 05_R_1 '0 7 3' '0 32.00↵3 37.40↵6 42.80'
t 05_R_1 '5 5 3' '5 41.00'
t 05_R_2 '1000 400 10' 'mesi: 4↵ultima rata: 7.70'
t 05_R_2 '50 100 2' 'mesi: 1↵ultima rata: 51.00'
t 05_R_2 '100 5 5' 'non si estingue'

# Ogni caso "Prova con" dell'HTML deve comparire, identico, tra quelli provati qui sopra.
python3 - "$HTML" "$TMP/fatti" <<'PY' || FAIL=1
import re, sys, html
s = open(sys.argv[1], encoding='utf-8').read()
fatti = set(tuple(l.rstrip('\n').split('\t')) for l in open(sys.argv[2], encoding='utf-8'))
bad = 0; n = 0
for blk in re.findall(r'<div class="ex[^"]*"[^>]*>(.*?)</details>\s*</div>', s, re.S):
    m = re.search(r'<!--code:ex/(\w+)\.c#main-->', blk)
    for i, o in re.findall(r'<div><code>(.*?)</code> → <code>(.*?)</code></div>', blk):
        n += 1
        k = (m.group(1) if m else '?', html.unescape(i), html.unescape(o))
        if k not in fatti:
            print('CASO HTML NON PROVATO:', k); bad = 1
print('casi "Prova con" nell\'HTML:', n)
if n == 0:
    print('NESSUN CASO "Prova con" TROVATO NELL\'HTML'); bad = 1
sys.exit(bad)
PY

rm -rf "$TMP"
if [ $FAIL -eq 0 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO ERRORI"; exit 1; fi
