#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test degli esercizi della lezione 15: compila ogni soluzione senza avvisi
# e confronta l'output con ogni caso "Prova con" dell'HTML.
cd "$(dirname "$0")" || exit 1
CC="gcc -std=c89 -pedantic -Wall -Wextra -Werror"
TMP=$(mktemp -d)
ok=1
: > "$TMP/fatti"
compila() {
   if ! $CC -o "$TMP/$1" "$1.c"; then echo "ERRORE di compilazione: $1.c"; ok=0; return 1; fi
}
prova() {   # prova FILE INPUT ATTESO  (nelle stringhe \n separa le righe)
   local out exp
   printf '%s\t%s\t%s\n' "$1" "${2//$'\n'/\\n}" "${3//$'\n'/\\n}" >> "$TMP/fatti"
   [ -x "$TMP/$1" ] || return
   out=$(printf '%b' "$2" | "$TMP/$1")
   exp=$(printf '%b' "$3")
   if [ "$out" != "$exp" ]; then
      echo "FALLITO $1.c con input [$2]"; echo "   atteso:   [$exp]"; echo "   ottenuto: [$out]"; ok=0
   fi
}

compila 15_0_1 && {
   prova 15_0_1 '3 4' '(3, 4)'
   prova 15_0_1 '0 0' '(0, 0)'
   prova 15_0_1 '-1 5' '(-1, 5)'
}
compila 15_0_2 && {
   prova 15_0_2 '3 4' 'p=(3, 4) q=(0, 4)'
   prova 15_0_2 '0 0' 'p=(0, 0) q=(0, 0)'
   prova 15_0_2 '-1 5' 'p=(-1, 5) q=(0, 5)'
}
compila 15_0_3 && {
   prova 15_0_3 '2' 'via'
   prova 15_0_3 '0' 'stop'
   prova 15_0_3 '1' 'stop'
}
compila 15_0_4 && {
   prova 15_0_4 '3 4' '7'
   prova 15_0_4 '0 0' '0'
   prova 15_0_4 '-2 2' '0'
}
compila 15_0_5 && {
   prova 15_0_5 '3 4 5 6' '6'
   prova 15_0_5 '1 9' '9'
   prova 15_0_5 '2 8 8' '8'
}
compila 15_0_6 && {
   prova 15_0_6 '3 1 2 3' 'N=2'
   prova 15_0_6 '0' 'N=0'
   prova 15_0_6 '1 5' 'N=0'
}
compila 15_1_1 && {
   prova 15_1_1 '5 3 2024' '5/3/2024 5/3/2025'
   prova 15_1_1 '31 12 1999' '31/12/1999 31/12/2000'
   prova 15_1_1 '1 1 0' '1/1/0 1/1/1'
}
compila 15_1_2 && {
   prova 15_1_2 '5' 'fine settimana'
   prova 15_1_2 '0' 'feriale'
   prova 15_1_2 '6' 'fine settimana'
}
compila 15_1_3 && {
   prova 15_1_3 '1 2 3 -5' '4 -3'
   prova 15_1_3 '0 0 0 0' '0 0'
   prova 15_1_3 '-7 4 7 -4' '0 0'
}
compila 15_1_4 && {
   prova 15_1_4 '5 9 0' '5 9 (N=2)'
   prova 15_1_4 '-4 0' '-4 (N=1)'
   prova 15_1_4 '0' '(N=0)'
}
compila 15_1_5 && {
   prova 15_1_5 '1 2 3 0' '1 2 3 (N=3)'
   prova 15_1_5 '1 2 3 4 5 6 7 0' '1 2 3 4 5 (N=5)'
   prova 15_1_5 '0' '(N=0)'
}
compila 15_2_1 && {
   prova 15_2_1 '4 8 15 16 0 15' '2'
   prova 15_2_1 '4 8 0 5' '-1'
   prova 15_2_1 '0 3' '-1'
}
compila 15_2_2 && {
   prova 15_2_2 '5 2 9 1 0' '1 2 5 9 (N=4)'
   prova 15_2_2 '3 0' '3 (N=1)'
   prova 15_2_2 '4 4 1 0' '1 4 4 (N=3)'
}
compila 15_2_3 && {
   prova 15_2_3 '3 7 1 7 0 7' '3 1 7 (N=3)'
   prova 15_2_3 '3 7 0 5' '3 7 (N=2)'
   prova 15_2_3 '9 0 9' '(N=0)'
}
compila 15_2_4 && {
   prova 15_2_4 '1 2 3 0 2' '1 3 (N=2)'
   prova 15_2_4 '5 0 5' '(N=0)'
   prova 15_2_4 '1 2 0 9' '1 2 (N=2)'
}
compila 15_3_1 && {
   prova 15_3_1 '1 7 2 7 7 3 0 7' '1 2 3 (N=3)'
   prova 15_3_1 '7 7 0 7' '(N=0)'
   prova 15_3_1 '1 2 0 5' '1 2 (N=2)'
}
compila 15_3_2 && {
   prova 15_3_2 '1 2 3 4 0 4 2 9 0' '2 4 (N=2)'
   prova 15_3_2 '1 1 2 0 1 0' '1 (N=1)'
   prova 15_3_2 '5 0 6 0' '(N=0)'
}
compila 15_3_3 && {
   prova 15_3_3 '12 1 1 0 0 0 1 0 0 1 1 1 1' '0 2 3 1 2 4 (N=6)'
   prova 15_3_3 '3 0 0 0' '3 (N=1)'
   prova 15_3_3 '0' '0 (N=1)'
}
compila 15_F_1 && {
   prova 15_F_1 '  il gatto   dorme sul divano .' 'N=5\nil 2\ngatto 5\ndorme 5\nsul 3\ndivano 6'
   prova 15_F_1 'ciao.' 'N=1\nciao 4'
   prova 15_F_1 ' .' 'N=0'
}
compila 15_F_2 && {
   prova 15_F_2 '19 4 3 2 1 0 2 4 6 8 1 2 4 2 4 6 8 5 1 2' '4 3 2 1 0 2 4 6 8 1 2 4 -7 5 1 2 (N=16)'
   prova 15_F_2 '8 1 2 3 4 1 2 3 4' '1 2 3 4 -4 (N=5)'
   prova 15_F_2 '3 1 2 3' '1 2 3 (N=3)'
}

HTML=${ROOT}/site/ex/15_struct.html
nellhtml() { grep -qF -- "$1" "$HTML" || { echo "CASO NON PRESENTE NELL'HTML: $1"; ok=0; }; }
compila 15_R_1 && {
   prova 15_R_1 '5 2 8 1 0 8 3 1 0' '8: posizione 3\n3: assente\n1: posizione 0'
   nellhtml '<div><code>5 2 8 1 0 8 3 1 0</code> → <code>8: posizione 3↵3: assente↵1: posizione 0</code></div>'
   prova 15_R_1 '0 7 0' '7: assente'
   nellhtml '<div><code>0 7 0</code> → <code>7: assente</code></div>'
   prova 15_R_1 '4 0 4 0' '4: posizione 0'
   nellhtml '<div><code>4 0 4 0</code> → <code>4: posizione 0</code></div>'
}
compila 15_R_2 && {
   prova 15_R_2 '3\n1 2\n1 3\n1 6' '1/1'
   nellhtml '<div><code>3↵1 2↵1 3↵1 6</code> → <code>1/1</code></div>'
   prova 15_R_2 '0' '0/1'
   nellhtml '<div><code>0</code> → <code>0/1</code></div>'
   prova 15_R_2 '2\n1 4\n1 4' '1/2'
   nellhtml '<div><code>2↵1 4↵1 4</code> → <code>1/2</code></div>'
}

# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra.
python3 -I "$ROOT/code/ex/copertura_html.py" "$HTML" "$TMP/fatti" || ok=0
rm -rf "$TMP"
if [ $ok -eq 1 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO TEST FALLITI"; exit 1; fi
