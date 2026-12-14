#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della lezione 11: compilazione senza avvisi e casi "Prova con".
cd "$(dirname "$0")"
HTML=${ROOT}/site/ex/11_matrici.html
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

if comp 11_0_1.c; then
   caso 11_0_1.c $'1 2\n' $'7\n' $'<div><code>1 2</code> → <code>7</code></div>'
   caso 11_0_1.c $'0 0\n' $'1\n' $'<div><code>0 0</code> → <code>1</code></div>'
   caso 11_0_1.c $'2 3\n' $'12\n' $'<div><code>2 3</code> → <code>12</code></div>'
fi
if comp 11_0_2.c; then
   caso 11_0_2.c $'1 2 3 4 5 6\n' $'4\n' $'<div><code>1 2 3 4 5 6</code> → <code>4</code></div>'
   caso 11_0_2.c $'9 8 7 6 5 4\n' $'6\n' $'<div><code>9 8 7 6 5 4</code> → <code>6</code></div>'
   caso 11_0_2.c $'-1 -2 -3 -4 -5 -6\n' $'-4\n' $'<div><code>-1 -2 -3 -4 -5 -6</code> → <code>-4</code></div>'
fi
if comp 11_0_3.c; then
   caso 11_0_3.c $'1 2 3 4 5 6\n' $'123\n456\n' $'<div><code>1 2 3 4 5 6</code> → <code>123↵456</code></div>'
   caso 11_0_3.c $'0 0 0 0 0 0\n' $'000\n000\n' $'<div><code>0 0 0 0 0 0</code> → <code>000↵000</code></div>'
   caso 11_0_3.c $'9 8 7 6 5 4\n' $'987\n654\n' $'<div><code>9 8 7 6 5 4</code> → <code>987↵654</code></div>'
fi
if comp 11_0_4.c; then
   caso 11_0_4.c $'1\n' $'15\n' $'<div><code>1</code> → <code>15</code></div>'
   caso 11_0_4.c $'0\n' $'6\n' $'<div><code>0</code> → <code>6</code></div>'
   caso 11_0_4.c $'2\n' $'24\n' $'<div><code>2</code> → <code>24</code></div>'
fi
if comp 11_0_5.c; then
   caso 11_0_5.c $'2\n' $'18\n' $'<div><code>2</code> → <code>18</code></div>'
   caso 11_0_5.c $'0\n' $'12\n' $'<div><code>0</code> → <code>12</code></div>'
   caso 11_0_5.c $'1\n' $'15\n' $'<div><code>1</code> → <code>15</code></div>'
fi
if comp 11_0_6.c; then
   caso 11_0_6.c $'1 2 3 4 5 6 7 8 9\n' $'15\n' $'<div><code>1 2 3 4 5 6 7 8 9</code> → <code>15</code></div>'
   caso 11_0_6.c $'1 0 0 0 1 0 0 0 1\n' $'3\n' $'<div><code>1 0 0 0 1 0 0 0 1</code> → <code>3</code></div>'
   caso 11_0_6.c $'-1 5 5 5 -1 5 5 5 -1\n' $'-3\n' $'<div><code>-1 5 5 5 -1 5 5 5 -1</code> → <code>-3</code></div>'
fi
if comp 11_1_1.c; then
   caso 11_1_1.c $'2 3\n1 2 3\n4 5 6\n' $'21\n' $'<div><code>2 3↵1 2 3↵4 5 6</code> → <code>21</code></div>'
   caso 11_1_1.c $'1 1\n-5\n' $'-5\n' $'<div><code>1 1↵-5</code> → <code>-5</code></div>'
   caso 11_1_1.c $'3 2\n1 1\n1 1\n1 1\n' $'6\n' $'<div><code>3 2↵1 1↵1 1↵1 1</code> → <code>6</code></div>'
fi
if comp 11_1_2.c; then
   caso 11_1_2.c $'2 3\n1 2 3\n4 5 6\n' $'riga 0: 6\nriga 1: 15\n' $'<div><code>2 3↵1 2 3↵4 5 6</code> → <code>riga 0: 6↵riga 1: 15</code></div>'
   caso 11_1_2.c $'1 1\n7\n' $'riga 0: 7\n' $'<div><code>1 1↵7</code> → <code>riga 0: 7</code></div>'
   caso 11_1_2.c $'3 1\n4\n-4\n0\n' $'riga 0: 4\nriga 1: -4\nriga 2: 0\n' $'<div><code>3 1↵4↵-4↵0</code> → <code>riga 0: 4↵riga 1: -4↵riga 2: 0</code></div>'
fi
if comp 11_1_3.c; then
   caso 11_1_3.c $'2 3\n1 2 3\n4 5 6\n' $'colonna 0: 5\ncolonna 1: 7\ncolonna 2: 9\n' $'<div><code>2 3↵1 2 3↵4 5 6</code> → <code>colonna 0: 5↵colonna 1: 7↵colonna 2: 9</code></div>'
   caso 11_1_3.c $'1 3\n1 2 3\n' $'colonna 0: 1\ncolonna 1: 2\ncolonna 2: 3\n' $'<div><code>1 3↵1 2 3</code> → <code>colonna 0: 1↵colonna 1: 2↵colonna 2: 3</code></div>'
   caso 11_1_3.c $'2 1\n5\n6\n' $'colonna 0: 11\n' $'<div><code>2 1↵5↵6</code> → <code>colonna 0: 11</code></div>'
fi
if comp 11_1_4.c; then
   caso 11_1_4.c $'3\n1 2 0\n4 5 6\n7 8 9\n' $'diagonale: 15\nantidiagonale: 12\n' $'<div><code>3↵1 2 0↵4 5 6↵7 8 9</code> → <code>diagonale: 15↵antidiagonale: 12</code></div>'
   caso 11_1_4.c $'1\n7\n' $'diagonale: 7\nantidiagonale: 7\n' $'<div><code>1↵7</code> → <code>diagonale: 7↵antidiagonale: 7</code></div>'
   caso 11_1_4.c $'2\n1 2\n3 4\n' $'diagonale: 5\nantidiagonale: 5\n' $'<div><code>2↵1 2↵3 4</code> → <code>diagonale: 5↵antidiagonale: 5</code></div>'
fi
if comp 11_1_5.c; then
   caso 11_1_5.c $'2 3\n1 2 3\n4 5 6\n' $'1 4\n2 5\n3 6\n' $'<div><code>2 3↵1 2 3↵4 5 6</code> → <code>1 4↵2 5↵3 6</code></div>'
   caso 11_1_5.c $'1 3\n7 8 9\n' $'7\n8\n9\n' $'<div><code>1 3↵7 8 9</code> → <code>7↵8↵9</code></div>'
   caso 11_1_5.c $'1 1\n5\n' $'5\n' $'<div><code>1 1↵5</code> → <code>5</code></div>'
fi
if comp 11_2_1.c; then
   caso 11_2_1.c $'3 3\n1 2 3\n9 0 0\n4 4 1\n' $'riga 1, somma 9\n' $'<div><code>3 3↵1 2 3↵9 0 0↵4 4 1</code> → <code>riga 1, somma 9</code></div>'
   caso 11_2_1.c $'1 2\n-1 -2\n' $'riga 0, somma -3\n' $'<div><code>1 2↵-1 -2</code> → <code>riga 0, somma -3</code></div>'
   caso 11_2_1.c $'2 2\n1 1\n2 0\n' $'riga 0, somma 2\n' $'<div><code>2 2↵1 1↵2 0</code> → <code>riga 0, somma 2</code></div>'
fi
if comp 11_2_2.c; then
   caso 11_2_2.c $'3\n1 7 3\n7 5 4\n3 9 6\n' $'non simmetrica in (2,1)\n' $'<div><code>3↵1 7 3↵7 5 4↵3 9 6</code> → <code>non simmetrica in (2,1)</code></div>'
   caso 11_2_2.c $'3\n1 7 3\n7 5 4\n3 4 6\n' $'simmetrica\n' $'<div><code>3↵1 7 3↵7 5 4↵3 4 6</code> → <code>simmetrica</code></div>'
   caso 11_2_2.c $'1\n5\n' $'simmetrica\n' $'<div><code>1↵5</code> → <code>simmetrica</code></div>'
fi
if comp 11_2_3.c; then
   caso 11_2_3.c $'3 3\n1 2 3\n4 5 6\n3 0 3\n3\n' $'righe: 0 2\n' $'<div><code>3 3↵1 2 3↵4 5 6↵3 0 3↵3</code> → <code>righe: 0 2</code></div>'
   caso 11_2_3.c $'3 3\n1 2 3\n4 5 6\n3 0 3\n7\n' $'nessuna riga\n' $'<div><code>3 3↵1 2 3↵4 5 6↵3 0 3↵7</code> → <code>nessuna riga</code></div>'
   caso 11_2_3.c $'1 1\n4\n4\n' $'righe: 0\n' $'<div><code>1 1↵4↵4</code> → <code>righe: 0</code></div>'
fi
if comp 11_2_4.c; then
   caso 11_2_4.c $'3\n2 7 6\n9 5 1\n4 3 8\n' $'magico\n' $'<div><code>3↵2 7 6↵9 5 1↵4 3 8</code> → <code>magico</code></div>'
   caso 11_2_4.c $'3\n1 2 3\n2 3 1\n3 1 2\n' $'non magico\n' $'<div><code>3↵1 2 3↵2 3 1↵3 1 2</code> → <code>non magico</code></div>'
   caso 11_2_4.c $'1\n5\n' $'magico\n' $'<div><code>1↵5</code> → <code>magico</code></div>'
fi
if comp 11_3_1.c; then
   caso 11_3_1.c $'3 3\n1 2 3\n3 0 0\n5 3 3\n3\n' $'in tutte le righe\n' $'<div><code>3 3↵1 2 3↵3 0 0↵5 3 3↵3</code> → <code>in tutte le righe</code></div>'
   caso 11_3_1.c $'3 3\n1 2 3\n4 5 6\n3 0 3\n3\n' $'manca nella riga 1\n' $'<div><code>3 3↵1 2 3↵4 5 6↵3 0 3↵3</code> → <code>manca nella riga 1</code></div>'
   caso 11_3_1.c $'1 1\n2\n2\n' $'in tutte le righe\n' $'<div><code>1 1↵2↵2</code> → <code>in tutte le righe</code></div>'
fi
if comp 11_3_2.c; then
   caso 11_3_2.c $'3 3\n3 1 2\n6 5 4\n9 8 7\n' $'sella in (2,2): 7\n' $'<div><code>3 3↵3 1 2↵6 5 4↵9 8 7</code> → <code>sella in (2,2): 7</code></div>'
   caso 11_3_2.c $'2 2\n1 4\n3 2\n' $'nessun punto di sella\n' $'<div><code>2 2↵1 4↵3 2</code> → <code>nessun punto di sella</code></div>'
   caso 11_3_2.c $'2 2\n1 2\n3 4\n' $'sella in (1,0): 3\n' $'<div><code>2 2↵1 2↵3 4</code> → <code>sella in (1,0): 3</code></div>'
fi
if comp 11_3_3.c; then
   caso 11_3_3.c $'3 4\n5 1 0 2\n3 9 1 0\n0 2 8 8\n' $'1\n' $'<div><code>3 4↵5 1 0 2↵3 9 1 0↵0 2 8 8</code> → <code>1</code></div>'
   caso 11_3_3.c $'2 3\n1 5 2\n7 1 1\n' $'0\n' $'<div><code>2 3↵1 5 2↵7 1 1</code> → <code>0</code></div>'
   caso 11_3_3.c $'1 3\n4 4 1\n' $'1\n' $'<div><code>1 3↵4 4 1</code> → <code>1</code></div>'
fi
if comp 11_F_1.c; then
   caso 11_F_1.c $'3 3\n5 1 5\n1 2 3\n3 5 1\n' $'riga 0 contenuta nella riga 2\n' $'<div><code>3 3↵5 1 5↵1 2 3↵3 5 1</code> → <code>riga 0 contenuta nella riga 2</code></div>'
   caso 11_F_1.c $'2 2\n1 2\n3 4\n' $'nessuna riga contenuta in un\'altra\n' $'<div><code>2 2↵1 2↵3 4</code> → <code>nessuna riga contenuta in un\'altra</code></div>'
   caso 11_F_1.c $'1 3\n1 2 3\n' $'nessuna riga contenuta in un\'altra\n' $'<div><code>1 3↵1 2 3</code> → <code>nessuna riga contenuta in un\'altra</code></div>'
   caso 11_F_1.c $'2 3\n7 8 9\n9 9 7\n' $'riga 1 contenuta nella riga 0\n' $'<div><code>2 3↵7 8 9↵9 9 7</code> → <code>riga 1 contenuta nella riga 0</code></div>'
fi
if comp 11_R_1.c; then
   caso 11_R_1.c $'3 3\n5 5 5\n1 1 1\n2 3 4\n' $'1 1 1\n2 3 4\n5 5 5\n' $'<div><code>3 3↵5 5 5↵1 1 1↵2 3 4</code> → <code>1 1 1↵2 3 4↵5 5 5</code></div>'
   caso 11_R_1.c $'1 3\n7 8 9\n' $'7 8 9\n' $'<div><code>1 3↵7 8 9</code> → <code>7 8 9</code></div>'
   caso 11_R_1.c $'3 1\n9\n4\n6\n' $'4\n6\n9\n' $'<div><code>3 1↵9↵4↵6</code> → <code>4↵6↵9</code></div>'
fi
if comp 11_R_2.c; then
   caso 11_R_2.c $'2 3\n12 18 30\n7 14 21\n' $'riga 0: 6\nriga 1: 7\ncolonna 0: 1\ncolonna 1: 2\ncolonna 2: 3\n' $'<div><code>2 3↵12 18 30↵7 14 21</code> → <code>riga 0: 6↵riga 1: 7↵colonna 0: 1↵colonna 1: 2↵colonna 2: 3</code></div>'
   caso 11_R_2.c $'1 1\n9\n' $'riga 0: 9\ncolonna 0: 9\n' $'<div><code>1 1↵9</code> → <code>riga 0: 9↵colonna 0: 9</code></div>'
   caso 11_R_2.c $'2 2\n1 1\n5 5\n' $'riga 0: 1\nriga 1: 5\ncolonna 0: 1\ncolonna 1: 1\n' $'<div><code>2 2↵1 1↵5 5</code> → <code>riga 0: 1↵riga 1: 5↵colonna 0: 1↵colonna 1: 1</code></div>'
fi
if comp 11_R_3.c; then
   caso 11_R_3.c $'3 4\n1 3 5 7\n2 3 6 9\n4 8 10 12\n3\n' $'riga 0 colonna 1\nriga 1 colonna 1\n' $'<div><code>3 4↵1 3 5 7↵2 3 6 9↵4 8 10 12↵3</code> → <code>riga 0 colonna 1↵riga 1 colonna 1</code></div>'
   caso 11_R_3.c $'2 2\n1 2\n3 4\n5\n' $'assente\n' $'<div><code>2 2↵1 2↵3 4↵5</code> → <code>assente</code></div>'
   caso 11_R_3.c $'3 4\n1 3 5 7\n2 3 6 9\n4 8 10 12\n12\n' $'riga 2 colonna 3\n' $'<div><code>3 4↵1 3 5 7↵2 3 6 9↵4 8 10 12↵12</code> → <code>riga 2 colonna 3</code></div>'
fi
# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra.
python3 -I "$ROOT/code/ex/copertura_html.py" "$HTML" "$T/fatti" || fail=1
rm -rf "$T"
if [ $fail -eq 0 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO ERRORI"; exit 1; fi
