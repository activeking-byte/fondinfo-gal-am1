#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della scala di esercizi della lezione 07 (algoritmi).
# Uso: bash test_07.sh   (da qualunque cartella)
# In ingresso e in uscita il simbolo ↵ indica un a capo, come nei blocchi "Prova con".

DIR=$(cd "$(dirname "$0")" && pwd)
HTML=${ROOT}/site/ex/07_algoritmi.html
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

for f in 07_0_1 07_0_2 07_0_3 07_0_4 07_0_5 07_0_6 07_1_1 07_1_2 07_1_3 07_1_4 07_1_5 07_2_1 07_2_2 07_2_3 07_2_4 07_3_1 07_3_2 07_3_3 07_F_1  07_R_1 07_R_2 07_R_3; do compila $f; done

t 07_0_1 '472' '472↵47↵4'
t 07_0_1 '7' '7'
t 07_0_1 '100' '100↵10↵1'
t 07_0_2 '13 2' 'ultima cifra 1, restano 6'
t 07_0_2 '13 8' 'ultima cifra 5, restano 1'
t 07_0_2 '0 2' 'ultima cifra 0, restano 0'
t 07_0_3 '17 5' '2'
t 07_0_3 '15 5' '0'
t 07_0_3 '4 5' '4'
t 07_0_4 '20 2' '20↵10↵5↵2↵1'
t 07_0_4 '7 10' '7'
t 07_0_4 '1000 10' '1000↵100↵10↵1'
t 07_0_5 '18 12' '12 6'
t 07_0_5 '12 18' '18 12'
t 07_0_5 '10 5' '5 0'
t 07_0_6 '4 7 2' '472'
t 07_0_6 '0 0 5' '5'
t 07_0_6 '9 9 9' '999'
t 07_1_1 '472' '2↵7↵4'
t 07_1_1 '5' '5'
t 07_1_1 '0' '0'
t 07_1_1 '305' '5↵0↵3'                            # esempio del testo
t 07_1_2 '17 5' 'quoziente 3 resto 2'
t 07_1_2 '15 5' 'quoziente 3 resto 0'
t 07_1_2 '4 5' 'quoziente 0 resto 4'
t 07_1_3 '1000 10' 'log intero: 3'
t 07_1_3 '999 10' 'log intero: 2'
t 07_1_3 '1 2' 'log intero: 0'
t 07_1_4 '12 18' 'MCD = 6'
t 07_1_4 '9 1' 'MCD = 1'
t 07_1_4 '7 7' 'MCD = 7'
t 07_1_5 '4 7 2 -1' '472'
t 07_1_5 '0 0 5 -1' '5'
t 07_1_5 '-1' '0'
t 07_2_1 '472' 'cifre: 3'
t 07_2_1 '1000' 'cifre: 4'
t 07_2_1 '0' 'cifre: 1'
t 07_2_2 '6 2' '011'
t 07_2_2 '49 7' '001'
t 07_2_2 '0 2' '0'
t 07_2_3 '144 54' 'MCD = 18'
t 07_2_3 '54 144' 'MCD = 18'
t 07_2_3 '17 5' 'MCD = 1'
t 07_2_3 '7 7' 'MCD = 7'
t 07_2_4 '472' '274'
t 07_2_4 '1200' '21'
t 07_2_4 '0' '0'
t 07_3_1 '49 7' '100'
t 07_3_1 '6 2' '110'
t 07_3_1 '0 2' '0'
t 07_3_1 '255 10' '255'
t 07_3_2 '2 2 1 0 -3' 'p(2) = 1'
t 07_3_2 '10 2 4 7 2' 'p(10) = 472'
t 07_3_2 '-1 3 1 1 1 1' 'p(-1) = 0'
t 07_3_2 '3 0 5' 'p(3) = 5'
t 07_3_3 '1 1 0 0 0 1 2' '0↵2↵3↵1'
t 07_3_3 '0 0 1 5' '2↵1'
t 07_3_3 '2' '0'

t 07_F_1 'a3bc2.' 'aaabcc'
t 07_F_1 'x12.' 'xxxxxxxxxxxx'
t 07_F_1 'abc.' 'abc'
t 07_F_1 'a2↵b.' 'aab'
t 07_F_1 'z!' 'z'

t 07_R_1 '1234567' 'pari: 3, dispari: 4'
t 07_R_1 '5' 'pari: 0, dispari: 1'
t 07_R_1 '2000' 'pari: 4, dispari: 0'
t 07_R_2 '1 2 1 3' '5/6'
t 07_R_2 '1 6 1 3' '1/2'
t 07_R_2 '1 2 1 2' '1'
t 07_R_3 '4 5 2 7 -1' 'numero: 4527↵somma cifre: 18↵multiplo di 9'
t 07_R_3 '1 0 0 -1' 'numero: 100↵somma cifre: 1↵non multiplo di 9'
t 07_R_3 '-1' 'numero: 0↵somma cifre: 0↵multiplo di 9'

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
