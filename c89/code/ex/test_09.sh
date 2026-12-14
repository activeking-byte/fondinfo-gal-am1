#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test delle soluzioni della lezione 09: compilazione senza avvisi e casi "Prova con".
cd "$(dirname "$0")"
HTML=${ROOT}/site/ex/09_algarray.html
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

if comp 09_0_1.c; then
   caso 09_0_1.c $'0 9\n' $'4\n' $'<div><code>0 9</code> → <code>4</code></div>'
   caso 09_0_1.c $'5 5\n' $'5\n' $'<div><code>5 5</code> → <code>5</code></div>'
   caso 09_0_1.c $'3 4\n' $'3\n' $'<div><code>3 4</code> → <code>3</code></div>'
fi
if comp 09_0_2.c; then
   caso 09_0_2.c $'20\n' $'inf 4 sup 6\n' $'<div><code>20</code> → <code>inf 4 sup 6</code></div>'
   caso 09_0_2.c $'2\n' $'inf 0 sup 2\n' $'<div><code>2</code> → <code>inf 0 sup 2</code></div>'
   caso 09_0_2.c $'11\n' $'trovato in posizione 3\n' $'<div><code>11</code> → <code>trovato in posizione 3</code></div>'
fi
if comp 09_0_3.c; then
   caso 09_0_3.c $'1 2 3 4 5\n' $'1 1 1 1 1\n' $'<div><code>1 2 3 4 5</code> → <code>1 1 1 1 1</code></div>'
   caso 09_0_3.c $'7 0 0 0 0\n' $'7 7 7 7 7\n' $'<div><code>7 0 0 0 0</code> → <code>7 7 7 7 7</code></div>'
   caso 09_0_3.c $'5 4 3 2 1\n' $'5 5 5 5 5\n' $'<div><code>5 4 3 2 1</code> → <code>5 5 5 5 5</code></div>'
fi
if comp 09_0_4.c; then
   caso 09_0_4.c $'5 1 4 2 8\n' $'1 4 2 5 8\n' $'<div><code>5 1 4 2 8</code> → <code>1 4 2 5 8</code></div>'
   caso 09_0_4.c $'1 2 3 4 5\n' $'1 2 3 4 5\n' $'<div><code>1 2 3 4 5</code> → <code>1 2 3 4 5</code></div>'
   caso 09_0_4.c $'5 4 3 2 1\n' $'4 3 2 1 5\n' $'<div><code>5 4 3 2 1</code> → <code>4 3 2 1 5</code></div>'
fi
if comp 09_0_5.c; then
   caso 09_0_5.c $'1 5 2\n' $'picco\n' $'<div><code>1 5 2</code> → <code>picco</code></div>'
   caso 09_0_5.c $'1 5 5\n' $'no\n' $'<div><code>1 5 5</code> → <code>no</code></div>'
   caso 09_0_5.c $'3 2 1\n' $'no\n' $'<div><code>3 2 1</code> → <code>no</code></div>'
fi
if comp 09_0_6.c; then
   caso 09_0_6.c $'1 2 9 3 6 7\n' $'1 2\n' $'<div><code>1 2 9 3 6 7</code> → <code>1 2</code></div>'
   caso 09_0_6.c $'3 4 5 1 6 7\n' $'1 3\n' $'<div><code>3 4 5 1 6 7</code> → <code>1 3</code></div>'
   caso 09_0_6.c $'2 3 4 2 3 4\n' $'2 2\n' $'<div><code>2 3 4 2 3 4</code> → <code>2 2</code></div>'
fi
if comp 09_1_1.c; then
   caso 09_1_1.c $'6\n5 1 8 3 2 3\n2\n' $'4\n' $'<div><code>6↵5 1 8 3 2 3↵2</code> → <code>4</code></div>'
   caso 09_1_1.c $'6\n5 1 8 3 2 3\n0\n' $'1\n' $'<div><code>6↵5 1 8 3 2 3↵0</code> → <code>1</code></div>'
   caso 09_1_1.c $'3\n4 5 6\n2\n' $'2\n' $'<div><code>3↵4 5 6↵2</code> → <code>2</code></div>'
fi
if comp 09_1_2.c; then
   caso 09_1_2.c $'5\n1 2 3 4 5\n0 3\n' $'4 2 3 1 5\n' $'<div><code>5↵1 2 3 4 5↵0 3</code> → <code>4 2 3 1 5</code></div>'
   caso 09_1_2.c $'3\n7 8 9\n1 1\n' $'7 8 9\n' $'<div><code>3↵7 8 9↵1 1</code> → <code>7 8 9</code></div>'
   caso 09_1_2.c $'2\n1 2\n1 0\n' $'2 1\n' $'<div><code>2↵1 2↵1 0</code> → <code>2 1</code></div>'
fi
if comp 09_1_3.c; then
   caso 09_1_3.c $'4\n3 5 7 9\n1\n' $'1 3 5 7 9\n' $'<div><code>4↵3 5 7 9↵1</code> → <code>1 3 5 7 9</code></div>'
   caso 09_1_3.c $'0\n6\n' $'6\n' $'<div><code>0↵6</code> → <code>6</code></div>'
   caso 09_1_3.c $'1\n2\n2\n' $'2 2\n' $'<div><code>1↵2↵2</code> → <code>2 2</code></div>'
fi
if comp 09_1_4.c; then
   caso 09_1_4.c $'6\n4 9 1 7 3 8\n5\n' $'copiati 3: 9 7 8\n' $'<div><code>6↵4 9 1 7 3 8↵5</code> → <code>copiati 3: 9 7 8</code></div>'
   caso 09_1_4.c $'3\n1 2 3\n10\n' $'copiati 0:\n' $'<div><code>3↵1 2 3↵10</code> → <code>copiati 0:</code></div>'
   caso 09_1_4.c $'2\n6 7\n5\n' $'copiati 2: 6 7\n' $'<div><code>2↵6 7↵5</code> → <code>copiati 2: 6 7</code></div>'
fi
if comp 09_1_5.c; then
   caso 09_1_5.c $'7\n2 5 8 11 14 17 20\n11\n' $'trovato in posizione 3\n' $'<div><code>7↵2 5 8 11 14 17 20↵11</code> → <code>trovato in posizione 3</code></div>'
   caso 09_1_5.c $'7\n2 5 8 11 14 17 20\n21\n' $'assente\n' $'<div><code>7↵2 5 8 11 14 17 20↵21</code> → <code>assente</code></div>'
   caso 09_1_5.c $'1\n4\n4\n' $'trovato in posizione 0\n' $'<div><code>1↵4↵4</code> → <code>trovato in posizione 0</code></div>'
fi
if comp 09_2_1.c; then
   caso 09_2_1.c $'5\n5 -1 9 3 0\n' $'-1 0 3 5 9\n' $'<div><code>5↵5 -1 9 3 0</code> → <code>-1 0 3 5 9</code></div>'
   caso 09_2_1.c $'1\n4\n' $'4\n' $'<div><code>1↵4</code> → <code>4</code></div>'
   caso 09_2_1.c $'4\n2 2 1 1\n' $'1 1 2 2\n' $'<div><code>4↵2 2 1 1</code> → <code>1 1 2 2</code></div>'
fi
if comp 09_2_2.c; then
   caso 09_2_2.c $'5\n1 3 5 7 9\n6\n' $'1 3 5 6 7 9\n' $'<div><code>5↵1 3 5 7 9↵6</code> → <code>1 3 5 6 7 9</code></div>'
   caso 09_2_2.c $'3\n2 4 6\n1\n' $'1 2 4 6\n' $'<div><code>3↵2 4 6↵1</code> → <code>1 2 4 6</code></div>'
   caso 09_2_2.c $'3\n2 4 6\n8\n' $'2 4 6 8\n' $'<div><code>3↵2 4 6↵8</code> → <code>2 4 6 8</code></div>'
fi
if comp 09_2_3.c; then
   caso 09_2_3.c $'6\n4 7 2 9 10 3\n' $'pari: 4 2 10\ndispari: 7 9 3\n' $'<div><code>6↵4 7 2 9 10 3</code> → <code>pari: 4 2 10↵dispari: 7 9 3</code></div>'
   caso 09_2_3.c $'3\n1 3 5\n' $'pari:\ndispari: 1 3 5\n' $'<div><code>3↵1 3 5</code> → <code>pari:↵dispari: 1 3 5</code></div>'
   caso 09_2_3.c $'1\n0\n' $'pari: 0\ndispari:\n' $'<div><code>1↵0</code> → <code>pari: 0↵dispari:</code></div>'
fi
if comp 09_2_4.c; then
   caso 09_2_4.c $'7\n3 1 3 3 5 1 3\n3\n' $'restano 3: 1 5 1\n' $'<div><code>7↵3 1 3 3 5 1 3↵3</code> → <code>restano 3: 1 5 1</code></div>'
   caso 09_2_4.c $'3\n2 2 2\n2\n' $'restano 0:\n' $'<div><code>3↵2 2 2↵2</code> → <code>restano 0:</code></div>'
   caso 09_2_4.c $'2\n4 5\n9\n' $'restano 2: 4 5\n' $'<div><code>2↵4 5↵9</code> → <code>restano 2: 4 5</code></div>'
fi
if comp 09_3_1.c; then
   caso 09_3_1.c $'6\n5 2 4 6 1 3\n' $'1 2 3 4 5 6\n' $'<div><code>6↵5 2 4 6 1 3</code> → <code>1 2 3 4 5 6</code></div>'
   caso 09_3_1.c $'1\n7\n' $'7\n' $'<div><code>1↵7</code> → <code>7</code></div>'
   caso 09_3_1.c $'4\n4 3 2 1\n' $'1 2 3 4\n' $'<div><code>4↵4 3 2 1</code> → <code>1 2 3 4</code></div>'
fi
if comp 09_3_2.c; then
   caso 09_3_2.c $'4\n2 4 5 8\n3\n1 6 8\n' $'1 2 4 5 6 8 8\n' $'<div><code>4↵2 4 5 8↵3↵1 6 8</code> → <code>1 2 4 5 6 8 8</code></div>'
   caso 09_3_2.c $'0\n2\n3 7\n' $'3 7\n' $'<div><code>0↵2↵3 7</code> → <code>3 7</code></div>'
   caso 09_3_2.c $'2\n1 2\n2\n3 4\n' $'1 2 3 4\n' $'<div><code>2↵1 2↵2↵3 4</code> → <code>1 2 3 4</code></div>'
fi
if comp 09_3_3.c; then
   caso 09_3_3.c $'7\n1 5 2 2 8 3 9\n' $'0 5 0 0 8 0 9\n' $'<div><code>7↵1 5 2 2 8 3 9</code> → <code>0 5 0 0 8 0 9</code></div>'
   caso 09_3_3.c $'1\n4\n' $'4\n' $'<div><code>1↵4</code> → <code>4</code></div>'
   caso 09_3_3.c $'3\n3 3 1\n' $'0 0 0\n' $'<div><code>3↵3 3 1</code> → <code>0 0 0</code></div>'
fi
if comp 09_F_1.c; then
   caso 09_F_1.c $'5\n7 3 7 1 5\n4\n5 3 9 3\n' $'3 5\n' $'<div><code>5↵7 3 7 1 5↵4↵5 3 9 3</code> → <code>3 5</code></div>'
   caso 09_F_1.c $'2\n1 2\n2\n3 4\n' $'nessuno\n' $'<div><code>2↵1 2↵2↵3 4</code> → <code>nessuno</code></div>'
   caso 09_F_1.c $'3\n4 4 4\n1\n4\n' $'4\n' $'<div><code>3↵4 4 4↵1↵4</code> → <code>4</code></div>'
fi
if comp 09_R_1.c; then
   caso 09_R_1.c $'5\n9 1 5 3 7\n' $'mediana: 5\n' $'<div><code>5↵9 1 5 3 7</code> → <code>mediana: 5</code></div>'
   caso 09_R_1.c $'4\n4 1 3 2\n' $'mediana: 2.50\n' $'<div><code>4↵4 1 3 2</code> → <code>mediana: 2.50</code></div>'
   caso 09_R_1.c $'2\n2 4\n' $'mediana: 3.00\n' $'<div><code>2↵2 4</code> → <code>mediana: 3.00</code></div>'
   caso 09_R_1.c $'1\n-6\n' $'mediana: -6\n' $'<div><code>1↵-6</code> → <code>mediana: -6</code></div>'
fi
if comp 09_R_2.c; then
   caso 09_R_2.c $'7\n4 2 4 5 2 4 9\n' $'2: 2\n4: 3\n' $'<div><code>7↵4 2 4 5 2 4 9</code> → <code>2: 2↵4: 3</code></div>'
   caso 09_R_2.c $'1\n5\n' $'nessun duplicato\n' $'<div><code>1↵5</code> → <code>nessun duplicato</code></div>'
   caso 09_R_2.c $'4\n3 3 3 3\n' $'3: 4\n' $'<div><code>4↵3 3 3 3</code> → <code>3: 4</code></div>'
fi
# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra.
python3 -I "$ROOT/code/ex/copertura_html.py" "$HTML" "$T/fatti" || fail=1
rm -rf "$T"
if [ $fail -eq 0 ]; then echo "TUTTI I TEST PASSATI"; else echo "CI SONO ERRORI"; exit 1; fi
