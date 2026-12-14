#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della scala di esercizi della lezione 06 (metodo).
# Uso: bash test_06.sh   (da qualunque cartella)
# In ingresso e in uscita il simbolo ↵ indica un a capo, come nei blocchi "Prova con".

DIR=$(cd "$(dirname "$0")" && pwd)
HTML=${ROOT}/site/ex/06_metodo.html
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

for f in 06_0_1 06_0_2 06_0_3 06_0_4 06_0_5 06_1_1 06_1_2 06_1_3 06_1_4 06_1_5 06_2_1 06_2_2 06_2_3 06_2_4 06_3_1 06_3_2 06_3_3 06_F_1  06_R_1 06_R_2; do compila $f; done

t 06_0_1 '3 5 -1' '6↵10↵fine'
t 06_0_1 '-1' 'fine'
t 06_0_1 '0 -4' '0↵fine'
t 06_0_2 '4 7 2 -1' 'dati: 3'
t 06_0_2 '-1' 'dati: 0'
t 06_0_2 '0 -5' 'dati: 1'
t 06_0_3 '4 7 2' '4↵11↵13'
t 06_0_3 '0 0 0' '0↵0↵0'
t 06_0_3 '-3 5 -2' '-3↵2↵0'
t 06_0_4 '3 -7 9' '9'
t 06_0_4 '-4 -2 -9' '-2'
t 06_0_4 '5 5 5' '5'
t 06_0_5 '3 8 1' 'su↵non su'
t 06_0_5 '4 4 4' 'non su↵non su'
t 06_0_5 '1 2 3' 'su↵su'
t 06_1_1 '4 7 2 -1' 'somma: 13'
t 06_1_1 '-1' 'somma: 0'
t 06_1_1 '0 -5' 'somma: 0'
t 06_1_2 '4 7 2 10 -1' 'pari: 3'
t 06_1_2 '7 -1' 'pari: 0'
t 06_1_2 '-1' 'pari: 0'
t 06_1_3 '2 3 4 0' 'prodotto: 24'
t 06_1_3 '-5 0' 'prodotto: -5'
t 06_1_3 '0' 'prodotto: 1'
t 06_1_4 '3 -7 9 2 0' 'massimo: 9'
t 06_1_4 '-4 -2 0' 'massimo: -2'
t 06_1_4 '0' 'nessun dato'
t 06_1_5 '3 7 4 9 0' 'salite: 2'
t 06_1_5 '5 0' 'salite: 0'
t 06_1_5 '0' 'salite: 0'
t 06_2_1 '4 7 2 -1' 'media: 4.33'
t 06_2_1 '5 -1' 'media: 5.00'
t 06_2_1 '-1' 'nessun dato'
t 06_2_2 '3 9 2 9 0' 'massimo 9 in posizione 2'
t 06_2_2 '8 1 0' 'massimo 8 in posizione 1'
t 06_2_2 '1 2 3 0' 'massimo 3 in posizione 3'
t 06_2_2 '0' 'nessun dato'
t 06_2_3 '3 3 5 5 5 2 5 0' 'corsa massima: 3'
t 06_2_3 '7 0' 'corsa massima: 1'
t 06_2_3 '0' 'corsa massima: 0'
t 06_2_4 '1 4 6 9 0' 'crescente'
t 06_2_4 '1 4 4 9 0' 'non crescente'
t 06_2_4 '7 0' 'crescente'
t 06_2_4 '0' 'crescente'
t 06_3_1 '3 5 1 8 6 -1' '8 6'
t 06_3_1 '4 4 -1' '4 4'
t 06_3_1 '9 -1' 'dati insufficienti'
t 06_3_1 '-1' 'dati insufficienti'
t 06_3_2 '3 9 2 9 1 0' 'massimo 9 occorrenze 2'
t 06_3_2 '9 3 5 7 0' 'massimo 9 occorrenze 1'
t 06_3_2 '-1 -1 -1 0' 'massimo -1 occorrenze 3'
t 06_3_2 '0' 'nessun dato'
t 06_3_3 '3 2 5 4 1 7 3 6 -2' 'picchi: 2'
t 06_3_3 '1 5 2 -1' 'picchi: 1'
t 06_3_3 '1 2 -1' 'picchi: 0'
t 06_3_3 '-1' 'picchi: 0'
t 06_F_1 '4 6 2 3 1 5 -1' 'posizione 1: 4↵posizione 3: 2↵posizione 5: 1↵minimi: 3, il minore in posizione 5'
t 06_F_1 '7 -1' 'posizione 1: 7↵minimi: 1, il minore in posizione 1'
t 06_F_1 '5 5 -1' 'minimi: 0'
t 06_F_1 '2 9 2 8 -1' 'posizione 1: 2↵posizione 3: 2↵minimi: 2, il minore in posizione 1'
t 06_F_1 '-3' 'nessun dato'

t 06_R_1 '28 17 30 12 18 -1' 'promossi: 3↵rimandati: 1↵bocciati: 1↵media promossi: 25.33'
t 06_R_1 '-1' 'promossi: 0↵rimandati: 0↵bocciati: 0↵media promossi: nessuna'
t 06_R_1 '15 14 -1' 'promossi: 0↵rimandati: 1↵bocciati: 1↵media promossi: nessuna'
t 06_R_2 '3 8 2 2 5 999' 'media: 4.00↵sbalzo massimo: 6'
t 06_R_2 '5 5 999' 'media: 5.00↵sbalzo massimo: 0'
t 06_R_2 '7 999' 'media: 7.00↵sbalzo: nessuno'
t 06_R_2 '999' 'nessuna lettura'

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
