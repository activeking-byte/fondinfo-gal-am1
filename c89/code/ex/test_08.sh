#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della lezione 08: compilazione senza avvisi e casi "Prova con".
cd "$(dirname "$0")"
HTML=${ROOT}/site/ex/08_array.html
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

if comp 08_0_1.c; then
   caso 08_0_1.c $'1 2 3\n' $'3 2 1\n' $'<div><code>1 2 3</code> → <code>3 2 1</code></div>'
   caso 08_0_1.c $'5 5 5\n' $'5 5 5\n' $'<div><code>5 5 5</code> → <code>5 5 5</code></div>'
   caso 08_0_1.c $'-1 0 7\n' $'7 0 -1\n' $'<div><code>-1 0 7</code> → <code>7 0 -1</code></div>'
fi
if comp 08_0_2.c; then
   caso 08_0_2.c $'' $'3 1 4 0 0\n' $'<div><code>(il programma non legge nulla)</code> → <code>3 1 4 0 0</code></div>'
fi
if comp 08_0_3.c; then
   caso 08_0_3.c $'3 1 4 1 5\n' $'0 3\n1 1\n2 4\n3 1\n4 5\n' $'<div><code>3 1 4 1 5</code> → <code>0 3↵1 1↵2 4↵3 1↵4 5</code></div>'
   caso 08_0_3.c $'0 0 0 0 0\n' $'0 0\n1 0\n2 0\n3 0\n4 0\n' $'<div><code>0 0 0 0 0</code> → <code>0 0↵1 0↵2 0↵3 0↵4 0</code></div>'
   caso 08_0_3.c $'9 8 7 6 5\n' $'0 9\n1 8\n2 7\n3 6\n4 5\n' $'<div><code>9 8 7 6 5</code> → <code>0 9↵1 8↵2 7↵3 6↵4 5</code></div>'
fi
if comp 08_0_4.c; then
   caso 08_0_4.c $'1 2 3 4 5\n' $'3\n5\n7\n9\n' $'<div><code>1 2 3 4 5</code> → <code>3↵5↵7↵9</code></div>'
   caso 08_0_4.c $'0 0 0 0 0\n' $'0\n0\n0\n0\n' $'<div><code>0 0 0 0 0</code> → <code>0↵0↵0↵0</code></div>'
   caso 08_0_4.c $'5 -5 5 -5 5\n' $'0\n0\n0\n0\n' $'<div><code>5 -5 5 -5 5</code> → <code>0↵0↵0↵0</code></div>'
fi
if comp 08_0_5.c; then
   caso 08_0_5.c $'3 -7 9 2 9\n' $'9\n' $'<div><code>3 -7 9 2 9</code> → <code>9</code></div>'
   caso 08_0_5.c $'-4 -2 -9 -8 -6\n' $'-2\n' $'<div><code>-4 -2 -9 -8 -6</code> → <code>-2</code></div>'
   caso 08_0_5.c $'5 5 5 5 5\n' $'5\n' $'<div><code>5 5 5 5 5</code> → <code>5</code></div>'
fi
if comp 08_0_6.c; then
   caso 08_0_6.c $'1 2 1 3 1\n1\n' $'3\n' $'<div><code>1 2 1 3 1↵1</code> → <code>3</code></div>'
   caso 08_0_6.c $'4 5 6 7 8\n9\n' $'0\n' $'<div><code>4 5 6 7 8↵9</code> → <code>0</code></div>'
   caso 08_0_6.c $'7 7 7 7 7\n7\n' $'5\n' $'<div><code>7 7 7 7 7↵7</code> → <code>5</code></div>'
fi
if comp 08_1_1.c; then
   caso 08_1_1.c $'4\n1 2 3 4\n' $'4 3 2 1\n' $'<div><code>4↵1 2 3 4</code> → <code>4 3 2 1</code></div>'
   caso 08_1_1.c $'1\n7\n' $'7\n' $'<div><code>1↵7</code> → <code>7</code></div>'
   caso 08_1_1.c $'3\n5 -2 8\n' $'8 -2 5\n' $'<div><code>3↵5 -2 8</code> → <code>8 -2 5</code></div>'
fi
if comp 08_1_2.c; then
   caso 08_1_2.c $'5\n10 3 20 7 1\n' $'31\n' $'<div><code>5↵10 3 20 7 1</code> → <code>31</code></div>'
   caso 08_1_2.c $'1\n-4\n' $'-4\n' $'<div><code>1↵-4</code> → <code>-4</code></div>'
   caso 08_1_2.c $'4\n1 100 1 100\n' $'2\n' $'<div><code>4↵1 100 1 100</code> → <code>2</code></div>'
fi
if comp 08_1_3.c; then
   caso 08_1_3.c $'5\n3 1 9 2 9\n' $'max 9 in posizione 2\n' $'<div><code>5↵3 1 9 2 9</code> → <code>max 9 in posizione 2</code></div>'
   caso 08_1_3.c $'1\n-5\n' $'max -5 in posizione 0\n' $'<div><code>1↵-5</code> → <code>max -5 in posizione 0</code></div>'
   caso 08_1_3.c $'3\n-7 -2 -3\n' $'max -2 in posizione 1\n' $'<div><code>3↵-7 -2 -3</code> → <code>max -2 in posizione 1</code></div>'
fi
if comp 08_1_4.c; then
   caso 08_1_4.c $'5\n4 8 15 16 8\n8\n' $'trovato in posizione 1\n' $'<div><code>5↵4 8 15 16 8↵8</code> → <code>trovato in posizione 1</code></div>'
   caso 08_1_4.c $'3\n1 2 3\n3\n' $'trovato in posizione 2\n' $'<div><code>3↵1 2 3↵3</code> → <code>trovato in posizione 2</code></div>'
   caso 08_1_4.c $'0\n5\n' $'assente\n' $'<div><code>0↵5</code> → <code>assente</code></div>'
fi
if comp 08_1_5.c; then
   caso 08_1_5.c $'3\n1 2 3\n1 2 3\n' $'uguali\n' $'<div><code>3↵1 2 3↵1 2 3</code> → <code>uguali</code></div>'
   caso 08_1_5.c $'4\n1 2 3 4\n1 2 0 4\n' $'diversi in posizione 2\n' $'<div><code>4↵1 2 3 4↵1 2 0 4</code> → <code>diversi in posizione 2</code></div>'
   caso 08_1_5.c $'1\n5\n6\n' $'diversi in posizione 0\n' $'<div><code>1↵5↵6</code> → <code>diversi in posizione 0</code></div>'
fi
if comp 08_2_1.c; then
   caso 08_2_1.c $'6\n3 1 4 4 6 2\n' $'0 2 4\n' $'<div><code>6↵3 1 4 4 6 2</code> → <code>0 2 4</code></div>'
   caso 08_2_1.c $'1\n5\n' $'0\n' $'<div><code>1↵5</code> → <code>0</code></div>'
   caso 08_2_1.c $'4\n9 8 7 6\n' $'0\n' $'<div><code>4↵9 8 7 6</code> → <code>0</code></div>'
fi
if comp 08_2_2.c; then
   caso 08_2_2.c $'6\n3 1 4 4 6 2\n' $'alba: 3\ntramonto: 2\n' $'<div><code>6↵3 1 4 4 6 2</code> → <code>alba: 3↵tramonto: 2</code></div>'
   caso 08_2_2.c $'1\n5\n' $'alba: 1\ntramonto: 1\n' $'<div><code>1↵5</code> → <code>alba: 1↵tramonto: 1</code></div>'
   caso 08_2_2.c $'4\n1 2 3 4\n' $'alba: 4\ntramonto: 1\n' $'<div><code>4↵1 2 3 4</code> → <code>alba: 4↵tramonto: 1</code></div>'
fi
if comp 08_2_3.c; then
   caso 08_2_3.c $'5\n1 2 3 2 1\n' $'simmetrico\n' $'<div><code>5↵1 2 3 2 1</code> → <code>simmetrico</code></div>'
   caso 08_2_3.c $'4\n1 2 2 3\n' $'non simmetrico\n' $'<div><code>4↵1 2 2 3</code> → <code>non simmetrico</code></div>'
   caso 08_2_3.c $'1\n7\n' $'simmetrico\n' $'<div><code>1↵7</code> → <code>simmetrico</code></div>'
fi
if comp 08_2_4.c; then
   caso 08_2_4.c $'3\n4 7 1\n4\n1 2 7 7\n' $'3\n' $'<div><code>3↵4 7 1↵4↵1 2 7 7</code> → <code>3</code></div>'
   caso 08_2_4.c $'2\n5 6\n0\n' $'0\n' $'<div><code>2↵5 6↵0</code> → <code>0</code></div>'
   caso 08_2_4.c $'0\n3\n1 2 3\n' $'0\n' $'<div><code>0↵3↵1 2 3</code> → <code>0</code></div>'
fi
if comp 08_3_1.c; then
   caso 08_3_1.c $'5\n4 9 1 7 3\n' $'primo 9 secondo 7\n' $'<div><code>5↵4 9 1 7 3</code> → <code>primo 9 secondo 7</code></div>'
   caso 08_3_1.c $'3\n9 3 9\n' $'primo 9 secondo 9\n' $'<div><code>3↵9 3 9</code> → <code>primo 9 secondo 9</code></div>'
   caso 08_3_1.c $'2\n1 2\n' $'primo 2 secondo 1\n' $'<div><code>2↵1 2</code> → <code>primo 2 secondo 1</code></div>'
fi
if comp 08_3_2.c; then
   caso 08_3_2.c $'5\n3 8 1 8 3\n' $'ripetuto: 3\n' $'<div><code>5↵3 8 1 8 3</code> → <code>ripetuto: 3</code></div>'
   caso 08_3_2.c $'3\n2 5 5\n' $'ripetuto: 5\n' $'<div><code>3↵2 5 5</code> → <code>ripetuto: 5</code></div>'
   caso 08_3_2.c $'1\n5\n' $'tutti distinti\n' $'<div><code>1↵5</code> → <code>tutti distinti</code></div>'
fi
if comp 08_3_3.c; then
   caso 08_3_3.c $'7\n4 5 1 5 4 5 2\n' $'valore 5, occorrenze 3\n' $'<div><code>7↵4 5 1 5 4 5 2</code> → <code>valore 5, occorrenze 3</code></div>'
   caso 08_3_3.c $'4\n2 7 7 2\n' $'valore 2, occorrenze 2\n' $'<div><code>4↵2 7 7 2</code> → <code>valore 2, occorrenze 2</code></div>'
   caso 08_3_3.c $'1\n-3\n' $'valore -3, occorrenze 1\n' $'<div><code>1↵-3</code> → <code>valore -3, occorrenze 1</code></div>'
fi
if comp 08_F_1.c; then
   caso 08_F_1.c $'7\n4 2 4 5 2 4 9\n' $'5 9\ndistinti: 4\n' $'<div><code>7↵4 2 4 5 2 4 9</code> → <code>5 9↵distinti: 4</code></div>'
   caso 08_F_1.c $'4\n3 3 3 3\n' $'nessuno\ndistinti: 1\n' $'<div><code>4↵3 3 3 3</code> → <code>nessuno↵distinti: 1</code></div>'
   caso 08_F_1.c $'1\n8\n' $'8\ndistinti: 1\n' $'<div><code>1↵8</code> → <code>8↵distinti: 1</code></div>'
fi
if comp 08_R_1.c; then
   caso 08_R_1.c $'4\n10 20 30 40\n' $'media: 25.00\nsopra la media: 2\n' $'<div><code>4↵10 20 30 40</code> → <code>media: 25.00↵sopra la media: 2</code></div>'
   caso 08_R_1.c $'1\n5\n' $'media: 5.00\nsopra la media: 0\n' $'<div><code>1↵5</code> → <code>media: 5.00↵sopra la media: 0</code></div>'
   caso 08_R_1.c $'3\n-4 0 3\n' $'media: -0.33\nsopra la media: 2\n' $'<div><code>3↵-4 0 3</code> → <code>media: -0.33↵sopra la media: 2</code></div>'
fi
if comp 08_R_2.c; then
   caso 08_R_2.c $'8\n1 3 2 4 6 7 1 0\n' $'lunghezza 4, da posizione 2\n' $'<div><code>8↵1 3 2 4 6 7 1 0</code> → <code>lunghezza 4, da posizione 2</code></div>'
   caso 08_R_2.c $'1\n5\n' $'lunghezza 1, da posizione 0\n' $'<div><code>1↵5</code> → <code>lunghezza 1, da posizione 0</code></div>'
   caso 08_R_2.c $'5\n1 2 0 3 1\n' $'lunghezza 2, da posizione 0\n' $'<div><code>5↵1 2 0 3 1</code> → <code>lunghezza 2, da posizione 0</code></div>'
fi
# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra.
python3 -I "$ROOT/code/ex/copertura_html.py" "$HTML" "$T/fatti" || fail=1
rm -rf "$T"
if [ $fail -eq 0 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO ERRORI"; exit 1; fi
