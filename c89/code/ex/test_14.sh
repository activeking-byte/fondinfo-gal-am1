#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test degli esercizi della lezione 14: compila ogni soluzione senza avvisi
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

compila 14_0_1 && {
   prova 14_0_1 '5 6 7' '0 6 7'
   prova 14_0_1 '0 0 0' '0 0 0'
   prova 14_0_1 '-1 -2 -3' '0 -2 -3'
}
compila 14_0_2 && {
   prova 14_0_2 '3 4 5 6' '6'
   prova 14_0_2 '1 9' '9'
   prova 14_0_2 '2 8 8' '8'
}
compila 14_0_3 && {
   prova 14_0_3 'Ciao' '1'
   prova 14_0_3 'ciao' '0'
   prova 14_0_3 'Z' '1'
   prova 14_0_3 '@' '0'
   prova 14_0_3 '[' '0'
}
compila 14_0_4 && {
   prova 14_0_4 '2 1 2 3 4 5 6' '6'
   prova 14_0_4 '1 7 8 9' '9'
   prova 14_0_4 '3 1 1 1 1 1 1 1 1 0' '0'
}
compila 14_0_5 && {
   prova 14_0_5 '5' '25'
   prova 14_0_5 '0' '0'
   prova 14_0_5 '-4' '16'
}
compila 14_0_6 && {
   prova 14_0_6 '3 8' '3 8'
   prova 14_0_6 '8 3' '3 8'
   prova 14_0_6 '4 4' '4 4'
}
compila 14_1_1 && {
   prova 14_1_1 '3 4 5 6' '4 5 6'
   prova 14_1_1 '1 9' '9'
   prova 14_1_1 '5 -1 0 -1 0 2' '-1 0 -1 0 2'
}
compila 14_1_2 && {
   prova 14_1_2 '4 1 2 3 4' '10'
   prova 14_1_2 '1 -5' '-5'
   prova 14_1_2 '0' '0'
}
compila 14_1_3 && {
   prova 14_1_3 'ciao' '4'
   prova 14_1_3 'a' '1'
   prova 14_1_3 'precipitevolissimevolmente' '26'
}
compila 14_1_4 && {
   prova 14_1_4 '2 1 2 3 4 5 6' '21'
   prova 14_1_4 '1 0 0 -1' '-1'
   prova 14_1_4 '3 1 1 1 1 1 1 1 1 1' '9'
}
compila 14_1_5 && {
   prova 14_1_5 '5 3 -1 0 7 -2' '2 2'
   prova 14_1_5 '3 0 0 0' '0 0'
   prova 14_1_5 '0' '0 0'
}
compila 14_2_1 && {
   prova 14_2_1 '4 1 2 3 4' '2.50 2'
   prova 14_2_1 '1 7' '7.00 0'
   prova 14_2_1 '3 5 5 5' '5.00 0'
}
compila 14_2_2 && {
   prova 14_2_2 'roma' 'amor'
   prova 14_2_2 'a' 'a'
   prova 14_2_2 'abc' 'cba'
}
compila 14_2_3 && {
   prova 14_2_3 '2 1 2 3 4 5 6' '6 15'
   prova 14_2_3 '1 0 0 0' '0'
   prova 14_2_3 '3 1 1 1 2 2 2 3 3 3' '3 6 9'
}
compila 14_2_4 && {
   prova 14_2_4 '6 4 7 1 7 3 7 7' '1 5'
   prova 14_2_4 '3 1 2 3 9' 'assente'
   prova 14_2_4 '1 5 5' '0 0'
}
compila 14_3_1 && {
   prova 14_3_1 '8 1 1 2 2 2 3 1 1' '1 2 3 1'
   prova 14_3_1 '1 5' '5'
   prova 14_3_1 '4 7 7 7 7' '7'
}
compila 14_3_2 && {
   prova 14_3_2 'roma amor' 'si'
   prova 14_3_2 'aab abb' 'no'
   prova 14_3_2 'a a' 'si'
}
compila 14_3_3 && {
   prova 14_3_3 '3 1 2 3 4 5 6 7 8 9' '2 0'
   prova 14_3_3 '2 1 5 3 4 2 6' 'nessuno'
   prova 14_3_3 '1 4 2 9' '0 1'
}
compila 14_F_1 && {
   prova 14_F_1 '4 casa cane gatto test\ncasa tasto cana .' 'casa: ok\ntasto: gatto\ncana: cane'
   prova 14_F_1 '3 mare sole vento\nmari venti sale .' 'mari: mare\nventi: vento\nsale: mare'
   prova 14_F_1 '2 ab ba\nbb .' 'bb: ab'
}

HTML=${ROOT}/site/ex/14_parametri.html
nellhtml() { grep -qF -- "$1" "$HTML" || { echo "CASO NON PRESENTE NELL'HTML: $1"; ok=0; }; }
compila 14_R_1 && {
   prova 14_R_1 '3\n1 4 6\n3\n4 5 6' '1 4 5 6'
   nellhtml '<div><code>3↵1 4 6↵3↵4 5 6</code> → <code>1 4 5 6</code></div>'
   prova 14_R_1 '0\n2\n3 7' '3 7'
   nellhtml '<div><code>0↵2↵3 7</code> → <code>3 7</code></div>'
   prova 14_R_1 '2\n1 2\n2\n1 2' '1 2'
   nellhtml '<div><code>2↵1 2↵2↵1 2</code> → <code>1 2</code></div>'
}
compila 14_R_2 && {
   prova 14_R_2 'aaabcc' 'a3b1c2\nrisparmio: 0'
   nellhtml '<div><code>aaabcc</code> → <code>a3b1c2↵risparmio: 0</code></div>'
   prova 14_R_2 'a' 'a1\nrisparmio: -1'
   nellhtml '<div><code>a</code> → <code>a1↵risparmio: -1</code></div>'
   prova 14_R_2 'zzzzzzzz' 'z8\nrisparmio: 6'
   nellhtml '<div><code>zzzzzzzz</code> → <code>z8↵risparmio: 6</code></div>'
}
compila 14_R_3 && {
   prova 14_R_3 '3 3\n1 2 3\n3 1 2\n2 2 2' 'righe 0 1\ncoppie: 1'
   nellhtml '<div><code>3 3↵1 2 3↵3 1 2↵2 2 2</code> → <code>righe 0 1↵coppie: 1</code></div>'
   prova 14_R_3 '2 2\n1 2\n1 3' 'coppie: 0'
   nellhtml '<div><code>2 2↵1 2↵1 3</code> → <code>coppie: 0</code></div>'
   prova 14_R_3 '3 1\n4\n4\n4' 'righe 0 1\nrighe 0 2\nrighe 1 2\ncoppie: 3'
   nellhtml '<div><code>3 1↵4↵4↵4</code> → <code>righe 0 1↵righe 0 2↵righe 1 2↵coppie: 3</code></div>'
}

# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra.
python3 -I "$ROOT/code/ex/copertura_html.py" "$HTML" "$TMP/fatti" || ok=0
rm -rf "$TMP"
if [ $ok -eq 1 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO TEST FALLITI"; exit 1; fi
