#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della lezione 10: compilazione senza avvisi e casi "Prova con".
cd "$(dirname "$0")"
HTML=${ROOT}/site/ex/10_stringhe.html
T=$(mktemp -d)
fail=0
: > "$T/fatti"
comp() {
   if ! gcc -std=c89 -pedantic -Wall -Wextra -Werror "$1" -o "$T/${1%.c}" 2> "$T/err"; then
      echo "COMPILAZIONE FALLITA: $1"; cat "$T/err"; fail=1; return 1
   fi
}
caso() {   # file, input, output atteso, riga attesa nell'HTML
   printf '%s\t%s\t%s\n' "${1%.c}" "${2//$'\n'/\\n}" "${3//$'\n'/\\n}" >> "$T/fatti"
   printf '%s' "$2" | "$T/${1%.c}" > "$T/out" 2>&1
   printf '%s' "$3" > "$T/exp"
   if ! cmp -s "$T/out" "$T/exp"; then
      echo "FALLITO: $1 con input:"; printf '%s' "$2"; echo "atteso:"; cat "$T/exp"; echo "ottenuto:"; cat "$T/out"; fail=1
   fi
   if ! grep -qF -- "$4" "$HTML"; then echo "CASO NON PRESENTE NELL'HTML: $1: $4"; fail=1; fi
}

if comp 10_0_1.c; then
   caso 10_0_1.c $'1\n' $'i\n' $'<div><code>1</code> → <code>i</code></div>'
   caso 10_0_1.c $'4\n' $'fine\n' $'<div><code>4</code> → <code>fine</code></div>'
   caso 10_0_1.c $'7\n' $'fine\n' $'<div><code>7</code> → <code>fine</code></div>'
fi
if comp 10_0_2.c; then
   caso 10_0_2.c $'ciao\n' $'ciao\n' $'<div><code>ciao</code> → <code>ciao</code></div>'
   caso 10_0_2.c $'ciao mondo\n' $'ciao\n' $'<div><code>ciao mondo</code> → <code>ciao</code></div>'
   caso 10_0_2.c $'x\n' $'x\n' $'<div><code>x</code> → <code>x</code></div>'
fi
if comp 10_0_3.c; then
   caso 10_0_3.c $'ciao\n' $'4\n' $'<div><code>ciao</code> → <code>4</code></div>'
   caso 10_0_3.c $'x\n' $'1\n' $'<div><code>x</code> → <code>1</code></div>'
   caso 10_0_3.c $'precipitevolissimevolmente\n' $'26\n' $'<div><code>precipitevolissimevolmente</code> → <code>26</code></div>'
fi
if comp 10_0_4.c; then
   caso 10_0_4.c $'ciao 2\n' $'a\n' $'<div><code>ciao 2</code> → <code>a</code></div>'
   caso 10_0_4.c $'ciao 0\n' $'c\n' $'<div><code>ciao 0</code> → <code>c</code></div>'
   caso 10_0_4.c $'x 0\n' $'x\n' $'<div><code>x 0</code> → <code>x</code></div>'
fi
if comp 10_0_5.c; then
   caso 10_0_5.c $'ciao ciao\n' $'uguali\n' $'<div><code>ciao ciao</code> → <code>uguali</code></div>'
   caso 10_0_5.c $'ciao cia\n' $'diverse\n' $'<div><code>ciao cia</code> → <code>diverse</code></div>'
   caso 10_0_5.c $'a b\n' $'diverse\n' $'<div><code>a b</code> → <code>diverse</code></div>'
fi
if comp 10_0_6.c; then
   caso 10_0_6.c $'ciao\n' $'ciao *iao\n' $'<div><code>ciao</code> → <code>ciao *iao</code></div>'
   caso 10_0_6.c $'x\n' $'x *\n' $'<div><code>x</code> → <code>x *</code></div>'
   caso 10_0_6.c $'ab\n' $'ab *b\n' $'<div><code>ab</code> → <code>ab *b</code></div>'
fi
if comp 10_1_1.c; then
   caso 10_1_1.c $'ciao\n' $'4\n' $'<div><code>ciao</code> → <code>4</code></div>'
   caso 10_1_1.c $'x\n' $'1\n' $'<div><code>x</code> → <code>1</code></div>'
   caso 10_1_1.c $'precipitevolissimevolmente\n' $'26\n' $'<div><code>precipitevolissimevolmente</code> → <code>26</code></div>'
fi
if comp 10_1_2.c; then
   caso 10_1_2.c $'banana a\n' $'3\n' $'<div><code>banana a</code> → <code>3</code></div>'
   caso 10_1_2.c $'banana z\n' $'0\n' $'<div><code>banana z</code> → <code>0</code></div>'
   caso 10_1_2.c $'aaa a\n' $'3\n' $'<div><code>aaa a</code> → <code>3</code></div>'
fi
if comp 10_1_3.c; then
   caso 10_1_3.c $'ciao\n' $'CIAO\n' $'<div><code>ciao</code> → <code>CIAO</code></div>'
   caso 10_1_3.c $'C3po\n' $'C3PO\n' $'<div><code>C3po</code> → <code>C3PO</code></div>'
   caso 10_1_3.c $'x\n' $'X\n' $'<div><code>x</code> → <code>X</code></div>'
fi
if comp 10_1_4.c; then
   caso 10_1_4.c $'ciao\n' $'cciiaaoo\n' $'<div><code>ciao</code> → <code>cciiaaoo</code></div>'
   caso 10_1_4.c $'a\n' $'aa\n' $'<div><code>a</code> → <code>aa</code></div>'
   caso 10_1_4.c $'xyz\n' $'xxyyzz\n' $'<div><code>xyz</code> → <code>xxyyzz</code></div>'
fi
if comp 10_1_5.c; then
   caso 10_1_5.c $'pera mela\n' $'mela pera\n' $'<div><code>pera mela</code> → <code>mela pera</code></div>'
   caso 10_1_5.c $'casa casa\n' $'uguali\n' $'<div><code>casa casa</code> → <code>uguali</code></div>'
   caso 10_1_5.c $'Zeta alfa\n' $'Zeta alfa\n' $'<div><code>Zeta alfa</code> → <code>Zeta alfa</code></div>'
fi
if comp 10_2_1.c; then
   caso 10_2_1.c $'radar\n' $'palindroma\n' $'<div><code>radar</code> → <code>palindroma</code></div>'
   caso 10_2_1.c $'ab\n' $'non palindroma\n' $'<div><code>ab</code> → <code>non palindroma</code></div>'
   caso 10_2_1.c $'a\n' $'palindroma\n' $'<div><code>a</code> → <code>palindroma</code></div>'
fi
if comp 10_2_2.c; then
   caso 10_2_2.c $'rosa\n' $'asor\n' $'<div><code>rosa</code> → <code>asor</code></div>'
   caso 10_2_2.c $'abc\n' $'cba\n' $'<div><code>abc</code> → <code>cba</code></div>'
   caso 10_2_2.c $'x\n' $'x\n' $'<div><code>x</code> → <code>x</code></div>'
fi
if comp 10_2_3.c; then
   caso 10_2_3.c $'carta cartone\n' $'4\n' $'<div><code>carta cartone</code> → <code>4</code></div>'
   caso 10_2_3.c $'sole luna\n' $'0\n' $'<div><code>sole luna</code> → <code>0</code></div>'
   caso 10_2_3.c $'tre tre\n' $'3\n' $'<div><code>tre tre</code> → <code>3</code></div>'
fi
if comp 10_2_4.c; then
   caso 10_2_4.c $'Ada Lovelace\n' $'Lovelace, Ada\n13\n' $'<div><code>Ada Lovelace</code> → <code>Lovelace, Ada↵13</code></div>'
   caso 10_2_4.c $'Al Bo\n' $'Bo, Al\n6\n' $'<div><code>Al Bo</code> → <code>Bo, Al↵6</code></div>'
   caso 10_2_4.c $'X Y\n' $'Y, X\n4\n' $'<div><code>X Y</code> → <code>Y, X↵4</code></div>'
fi
if comp 10_3_1.c; then
   caso 10_3_1.c $'abababa aba\n' $'0 2 4\n' $'<div><code>abababa aba</code> → <code>0 2 4</code></div>'
   caso 10_3_1.c $'ccccp cccp\n' $'1\n' $'<div><code>ccccp cccp</code> → <code>1</code></div>'
   caso 10_3_1.c $'ciao xyz\n' $'assente\n' $'<div><code>ciao xyz</code> → <code>assente</code></div>'
fi
if comp 10_3_2.c; then
   caso 10_3_2.c $'tratreorenonpartiresenonintreno treno\n' $'3\n' $'<div><code>tratreorenonpartiresenonintreno treno</code> → <code>3</code></div>'
   caso 10_3_2.c $'abab ab\n' $'2\n' $'<div><code>abab ab</code> → <code>2</code></div>'
   caso 10_3_2.c $'ba ab\n' $'0\n' $'<div><code>ba ab</code> → <code>0</code></div>'
fi
if comp 10_3_3.c; then
   caso 10_3_3.c $'radar casa anna x fine\n' $'3\n' $'<div><code>radar casa anna x fine</code> → <code>3</code></div>'
   caso 10_3_3.c $'fine\n' $'0\n' $'<div><code>fine</code> → <code>0</code></div>'
   caso 10_3_3.c $'oro fine\n' $'1\n' $'<div><code>oro fine</code> → <code>1</code></div>'
fi
if comp 10_F_1.c; then
   caso 10_F_1.c $'alternativamente eternita\n' $'[tern]\n' $'<div><code>alternativamente eternita</code> → <code>[tern]</code></div>'
   caso 10_F_1.c $'abc xyz\n' $'[]\n' $'<div><code>abc xyz</code> → <code>[]</code></div>'
   caso 10_F_1.c $'abxcd cdxab\n' $'[ab]\n' $'<div><code>abxcd cdxab</code> → <code>[ab]</code></div>'
fi
if comp 10_R_1.c; then
   caso 10_R_1.c $'ape casa cane dado dado fine\n' $'corsa: 3\n' $'<div><code>ape casa cane dado dado fine</code> → <code>corsa: 3</code></div>'
   caso 10_R_1.c $'zeta ape fine\n' $'corsa: 1\n' $'<div><code>zeta ape fine</code> → <code>corsa: 1</code></div>'
   caso 10_R_1.c $'fine\n' $'corsa: 0\n' $'<div><code>fine</code> → <code>corsa: 0</code></div>'
fi
if comp 10_R_2.c; then
   caso 10_R_2.c $'abcabcabc\n' $'periodo: 3\nripetizioni: 3\n' $'<div><code>abcabcabc</code> → <code>periodo: 3↵ripetizioni: 3</code></div>'
   caso 10_R_2.c $'abcab\n' $'periodo: 5\nripetizioni: 1\n' $'<div><code>abcab</code> → <code>periodo: 5↵ripetizioni: 1</code></div>'
   caso 10_R_2.c $'x\n' $'periodo: 1\nripetizioni: 1\n' $'<div><code>x</code> → <code>periodo: 1↵ripetizioni: 1</code></div>'
fi
if comp 10_R_3.c; then
   caso 10_R_3.c $'treno ora fine\n' $'o 2\n' $'<div><code>treno ora fine</code> → <code>o 2</code></div>'
   caso 10_R_3.c $'zzz a fine\n' $'z 3\n' $'<div><code>zzz a fine</code> → <code>z 3</code></div>'
   caso 10_R_3.c $'fine\n' $'nessuna lettera\n' $'<div><code>fine</code> → <code>nessuna lettera</code></div>'
fi
# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra.
python3 -I "$ROOT/code/ex/copertura_html.py" "$HTML" "$T/fatti" || fail=1
rm -rf "$T"
if [ $fail -eq 0 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO ERRORI"; exit 1; fi
