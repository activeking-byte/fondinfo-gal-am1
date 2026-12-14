#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test degli esercizi della lezione 12: compila ogni soluzione senza avvisi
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

compila 12_0_1 && {
   prova 12_0_1 '5' '25'
   prova 12_0_1 '0' '0'
   prova 12_0_1 '-3' '9'
}
compila 12_0_2 && {
   prova 12_0_2 '7 3' '4'
   prova 12_0_2 '3 7' '-4'
   prova 12_0_2 '5 5' '0'
}
compila 12_0_3 && {
   prova 12_0_3 '5' 'positivo'
   prova 12_0_3 '-2' 'negativo'
   prova 12_0_3 '0' 'zero'
}
compila 12_0_4 && {
   prova 12_0_4 '5' '5'
   prova 12_0_4 '0' '0'
   prova 12_0_4 '-1' '-1'
}
compila 12_0_5 && {
   prova 12_0_5 '3 4' '25'
   prova 12_0_5 '0 0' '0'
   prova 12_0_5 '-3 4' '25'
}
compila 12_0_6 && {
   prova 12_0_6 '4' '4'
   prova 12_0_6 '1' '1'
   prova 12_0_6 '3' '3'
}
compila 12_1_1 && {
   prova 12_1_1 '3 8' '8'
   prova 12_1_1 '-2 -5' '-2'
   prova 12_1_1 '4 4' '4'
}
compila 12_1_2 && {
   prova 12_1_2 '5' '*****'
   prova 12_1_2 '1' '*'
   prova 12_1_2 '3' '***'
}
compila 12_1_3 && {
   prova 12_1_3 '2 10' '1024'
   prova 12_1_3 '7 0' '1'
   prova 12_1_3 '-3 3' '-27'
}
compila 12_1_4 && {
   prova 12_1_4 '7' 'primo'
   prova 12_1_4 '1' 'non primo'
   prova 12_1_4 '9' 'non primo'
}
compila 12_1_5 && {
   prova 12_1_5 '3' '1\n2\n3'
   prova 12_1_5 '1' '1'
   prova 12_1_5 '5' '1\n2\n3\n4\n5'
}
compila 12_2_1 && {
   prova 12_2_1 '4 9 2' '9'
   prova 12_2_1 '5 5 1' '5'
   prova 12_2_1 '-1 -7 -3' '-1'
}
compila 12_2_2 && {
   prova 12_2_2 '20' '2 3 5 7 11 13 17 19'
   prova 12_2_2 '2' '2'
   prova 12_2_2 '10' '2 3 5 7'
}
compila 12_2_3 && {
   prova 12_2_3 '3' '*\n**\n***'
   prova 12_2_3 '1' '*'
   prova 12_2_3 '4' '*\n**\n***\n****'
}
compila 12_2_4 && {
   prova 12_2_4 '2 3' '15'
   prova 12_2_4 '5 0' '1'
   prova 12_2_4 '10 2' '111'
}
compila 12_3_1 && {
   prova 12_3_1 '1 2 1 3' '5/6'
   prova 12_3_1 '1 4 1 4' '1/2'
   prova 12_3_1 '2 3 1 3' '1/1'
}
compila 12_3_2 && {
   prova 12_3_2 '10' '10 = 3 + 7'
   prova 12_3_2 '4' '4 = 2 + 2'
   prova 12_3_2 '28' '28 = 5 + 23'
}
compila 12_3_3 && {
   prova 12_3_3 '153' '3 153'
   prova 12_3_3 '10' '2 1'
   prova 12_3_3 '0' '1 0'
}
compila 12_F_1 && {
   prova 12_F_1 '100 500' '153 370 371 407'
   prova 12_F_1 '1 9' '1 2 3 4 5 6 7 8 9'
   prova 12_F_1 '10 99' 'nessuno'
}

HTML=${ROOT}/site/ex/12_funzioni.html
nellhtml() { grep -qF -- "$1" "$HTML" || { echo "CASO NON PRESENTE NELL'HTML: $1"; ok=0; }; }
compila 12_R_1 && {
   prova 12_R_1 '1 20' 'quanti: 10\nsomma: 56'
   nellhtml '<div><code>1 20</code> → <code>quanti: 10↵somma: 56</code></div>'
   prova 12_R_1 '100 110' 'quanti: 1\nsomma: 101'
   nellhtml '<div><code>100 110</code> → <code>quanti: 1↵somma: 101</code></div>'
   prova 12_R_1 '12 20' 'quanti: 0\nsomma: 0'
   nellhtml '<div><code>12 20</code> → <code>quanti: 0↵somma: 0</code></div>'
}
compila 12_R_2 && {
   prova 12_R_2 '7 10 13 4 0' 'primi: 2\nmassimo: 13'
   nellhtml '<div><code>7 10 13 4 0</code> → <code>primi: 2↵massimo: 13</code></div>'
   prova 12_R_2 '1 0' 'nessun primo'
   nellhtml '<div><code>1 0</code> → <code>nessun primo</code></div>'
   prova 12_R_2 '2 0' 'primi: 1\nmassimo: 2'
   nellhtml '<div><code>2 0</code> → <code>primi: 1↵massimo: 2</code></div>'
}

# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra.
python3 -I "$ROOT/code/ex/copertura_html.py" "$HTML" "$TMP/fatti" || ok=0
rm -rf "$TMP"
if [ $ok -eq 1 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO TEST FALLITI"; exit 1; fi
