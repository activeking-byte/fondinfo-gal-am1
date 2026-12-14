#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test degli esercizi della lezione 13: compila ogni soluzione senza avvisi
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

compila 13_0_1 && {
   prova 13_0_1 '21' '22'
   prova 13_0_1 '0' '1'
   prova 13_0_1 '-1' '0'
}
compila 13_0_2 && {
   prova 13_0_2 '3 4' '4 4'
   prova 13_0_2 '5 5' '5 5'
   prova 13_0_2 '0 -1' '-1 -1'
}
compila 13_0_3 && {
   prova 13_0_3 '3 4' '3 0'
   prova 13_0_3 '0 5' '0 0'
   prova 13_0_3 '7 0' '7 0'
}
compila 13_0_4 && {
   prova 13_0_4 '5' '5'
   prova 13_0_4 '0' 'nessuno'
   prova 13_0_4 '-2' 'nessuno'
}
compila 13_0_5 && {
   prova 13_0_5 '5' '6'
   prova 13_0_5 '0' '1'
   prova 13_0_5 '-1' '0'
}
compila 13_0_6 && {
   prova 13_0_6 '10 20 30 40 50 3' '40'
   prova 13_0_6 '10 20 30 40 50 0' '10'
   prova 13_0_6 '10 20 30 40 50 4' '50'
}
compila 13_1_1 && {
   prova 13_1_1 '21' '42'
   prova 13_1_1 '0' '0'
   prova 13_1_1 '-5' '-10'
}
compila 13_1_2 && {
   prova 13_1_2 '3 4' '7 8'
   prova 13_1_2 '0 5' '5 10'
   prova 13_1_2 '-1 1' '0 2'
}
compila 13_1_3 && {
   prova 13_1_3 '3 9' '9\n3 0'
   prova 13_1_3 '7 2' '7\n0 2'
   prova 13_1_3 '4 4' 'uguali\n4 4'
}
compila 13_1_4 && {
   prova 13_1_4 '1 2' '2 1'
   prova 13_1_4 '5 5' '5 5'
   prova 13_1_4 '-3 8' '8 -3'
}
compila 13_1_5 && {
   prova 13_1_5 '1 2 3 4 5' '5 4 3 2 1'
   prova 13_1_5 '7 0 0 0 9' '9 0 0 0 7'
   prova 13_1_5 '-1 -2 -3 -4 -5' '-5 -4 -3 -2 -1'
}
compila 13_2_1 && {
   prova 13_2_1 '9 4' '4 9'
   prova 13_2_1 '1 3' '1 3'
   prova 13_2_1 '6 6' '6 6'
}
compila 13_2_2 && {
   prova 13_2_2 '3 1 2' '1 2 3'
   prova 13_2_2 '9 8 7' '7 8 9'
   prova 13_2_2 '5 5 1' '1 5 5'
}
compila 13_2_3 && {
   prova 13_2_3 '17 5' '3 2'
   prova 13_2_3 '4 7' '0 4'
   prova 13_2_3 '12 3' '4 0'
}
compila 13_2_4 && {
   prova 13_2_4 '3 8 1 8 2 5' '8 1\n3 0 1 8 2 5'
   prova 13_2_4 '9 1 1 1 1 1' '9 0\n0 1 1 1 1 1'
   prova 13_2_4 '1 2 3 4 5 6' '6 5\n1 2 3 4 5 0'
}
compila 13_3_1 && {
   prova 13_3_1 '10 30 0 12 15 30' '1 45 30'
   prova 13_3_1 '8 0 0 8 0 0' '0 0 0'
   prova 13_3_1 '0 0 59 23 59 59' '23 59 0'
}
compila 13_3_2 && {
   prova 13_3_2 '6 8' '3 4'
   prova 13_3_2 '4 -6' '-2 3'
   prova 13_3_2 '0 5' '0 1'
}
compila 13_3_3 && {
   prova 13_3_3 '5 1 2 3 4 5' '5 4 3 2 1'
   prova 13_3_3 '1 7' '7'
   prova 13_3_3 '4 1 2 3 4' '4 3 2 1'
}
compila 13_F_1 && {
   prova 13_F_1 '20' '28\n24'
   prova 13_F_1 '0' '8\n4'
   prova 13_F_1 '100' '108\n104'
}

HTML=${ROOT}/site/ex/13_puntatori.html
nellhtml() { grep -qF -- "$1" "$HTML" || { echo "CASO NON PRESENTE NELL'HTML: $1"; ok=0; }; }
compila 13_R_1 && {
   prova 13_R_1 '4\n3 1 4 2' '1 2 3 4\nscambi: 3'
   nellhtml '<div><code>4↵3 1 4 2</code> → <code>1 2 3 4↵scambi: 3</code></div>'
   prova 13_R_1 '1\n7' '7\nscambi: 0'
   nellhtml '<div><code>1↵7</code> → <code>7↵scambi: 0</code></div>'
   prova 13_R_1 '3\n1 2 3' '1 2 3\nscambi: 0'
   nellhtml '<div><code>3↵1 2 3</code> → <code>1 2 3↵scambi: 0</code></div>'
}
compila 13_R_2 && {
   prova 13_R_2 '2 8 1011' '13'
   nellhtml '<div><code>2 8 1011</code> → <code>13</code></div>'
   prova 13_R_2 '8 2 17' '1111'
   nellhtml '<div><code>8 2 17</code> → <code>1111</code></div>'
   prova 13_R_2 '9 3 0' '0'
   nellhtml '<div><code>9 3 0</code> → <code>0</code></div>'
}
compila 13_R_3 && {
   prova 13_R_3 '4 9 7 9 0' 'primo: 9 secondo: 9'
   nellhtml '<div><code>4 9 7 9 0</code> → <code>primo: 9 secondo: 9</code></div>'
   prova 13_R_3 '-5 -2 -9 0' 'primo: -2 secondo: -5'
   nellhtml '<div><code>-5 -2 -9 0</code> → <code>primo: -2 secondo: -5</code></div>'
   prova 13_R_3 '5 0' 'servono almeno due numeri'
   nellhtml '<div><code>5 0</code> → <code>servono almeno due numeri</code></div>'
}

# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra.
python3 -I "$ROOT/code/ex/copertura_html.py" "$HTML" "$TMP/fatti" || ok=0
rm -rf "$TMP"
if [ $ok -eq 1 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO TEST FALLITI"; exit 1; fi
