#!/bin/bash
# Test del codice delle schede degli schemi: compilazione senza avvisi e uscita attesa.
cd "$(dirname "$0")"
T=$(mktemp -d)
fail=0
comp() {
   if ! gcc -std=c89 -pedantic -Wall -Wextra -Werror "$1" -o "$T/${1%.c}" 2> "$T/err"; then
      echo "COMPILAZIONE FALLITA: $1"; cat "$T/err"; fail=1; return 1
   fi
}
caso() {   # file, input, output atteso
   (cd "$T" && printf '%s' "$2" | "./${1%.c}") > "$T/out" 2>&1
   printf '%s' "$3" > "$T/exp"
   if ! cmp -s "$T/out" "$T/exp"; then
      echo "FALLITO: $1 con input:"; printf '%s\n' "$2"; echo "atteso:"; cat "$T/exp"; echo "ottenuto:"; cat "$T/out"; fail=1
   fi
}
memoria() {   # file: nessuna perdita sotto valgrind, se c'e'
   command -v valgrind > /dev/null || return 0
   if ! (cd "$T" && valgrind -q --leak-check=full --error-exitcode=9 "./${1%.c}" > /dev/null 2>&1); then
      echo "VALGRIND: $1"; fail=1
   fi
}

comp scambio.c && caso scambio.c '' $'3 8\n'
comp contatore.c && { caso contatore.c $'4\n4 7 2 10\n' $'pari: 3\n'; caso contatore.c $'0\n' $'pari: 0\n'; }
comp accumulatore.c && { caso accumulatore.c $'3\n2 3 4\n' $'somma 9 prodotto 24\n'; caso accumulatore.c $'0\n' $'somma 0 prodotto 1\n'; }
comp massimo.c && { caso massimo.c $'-3 -7 -1 -9 0\n' $'max -1 min -9\n'; caso massimo.c $'0\n' $'nessun dato\n'; caso massimo.c $'5 0\n' $'max 5 min 5\n'; }
comp terminatore.c && { caso terminatore.c $'4 7 2 -1\n' $'somma: 13\n'; caso terminatore.c $'-5\n' $'somma: 0\n'; }
comp precedente.c && { caso precedente.c $'3 5 2 4 6 0\n' $'salite: 3\n'; caso precedente.c $'0\n' $'salite: 0\n'; caso precedente.c $'7 0\n' $'salite: 0\n'; }
comp cifre.c && { caso cifre.c $'472\n' $'cifre 3 somma 13\n'; caso cifre.c $'0\n' $'cifre 1 somma 0\n'; }
comp ricerca.c && { caso ricerca.c $'5\n4 8 1 8 3\n8\n' $'trovato in posizione 1\n'; caso ricerca.c $'3\n1 2 3\n9\n' $'assente\n'; caso ricerca.c $'0\n5\n' $'assente\n'; }
comp flag.c && { caso flag.c $'3\n1 2 3\n1 2 3\n' $'uguali\n'; caso flag.c $'3\n1 2 3\n1 5 3\n' $'diversi\n'; }
comp dueindici.c && { caso dueindici.c $'6\n4 9 1 7 3 8\n5\n' $'9 7 8 \n'; caso dueindici.c $'2\n1 2\n5\n' $'\n'; }
comp binaria.c && { caso binaria.c $'6\n2 5 8 12 16 23\n16\n' $'trovato in posizione 4\n'; caso binaria.c $'6\n2 5 8 12 16 23\n7\n' $'assente\n'; caso binaria.c $'0\n7\n' $'assente\n'; }
comp selezione.c && { caso selezione.c $'5\n5 2 9 1 5\n' $'1 2 5 5 9 \n'; caso selezione.c $'1\n4\n' $'4 \n'; }
comp inserimento.c && { caso inserimento.c $'4\n1 3 7 9\n5\n' $'1 3 5 7 9 \n'; caso inserimento.c $'2\n4 6\n1\n' $'1 4 6 \n'; caso inserimento.c $'0\n3\n' $'3 \n'; }
comp fusione.c && { caso fusione.c $'3\n1 4 9\n4\n2 4 5 10\n' $'1 2 4 4 5 9 10 \n'; caso fusione.c $'0\n2\n3 4\n' $'3 4 \n'; }
comp matrice.c && caso matrice.c $'2\n1 2\n3 4\n' $'riga 0: 3\nriga 1: 7\ncolonna 0: 4\ncolonna 1: 6\ndiagonale: 5\n'
comp ricorsione.c && caso ricorsione.c '' $'14 0\n'
comp accumulo.c && caso accumulo.c '' $'4\n'
comp scorrilista.c && { caso scorrilista.c '' $'0\n12\n'; memoria scorrilista.c; }
comp modlista.c && { caso modlista.c '' $'2 5 6 8 \n5 8 \n\n'; memoria modlista.c; }
if comp eof.c; then
   printf '3 4\n5\n' > "$T/numeri.txt"; caso eof.c '' $'somma: 12\n'
   printf '' > "$T/numeri.txt"; caso eof.c '' $'somma: 0\n'
fi
rm -rf "$T"
if [ $fail = 0 ]; then echo "TUTTI I TEST PASSATI"; else exit 1; fi
