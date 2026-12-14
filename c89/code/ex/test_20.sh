#!/bin/bash
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
# Test della lezione 20 (file e argomenti da riga di comando).
# Compila ogni programma e verifica i casi "Prova con" e gli esempi della teoria,
# creando i file di prova in cartelle temporanee.
SRC=$(cd "$(dirname "$0")" && pwd)
BIN=$(mktemp -d)
trap 'rm -rf "$BIN"' EXIT
FALLITI=0
: > "$BIN/fatti"

for f in "$SRC"/20_*.c; do
   n=$(basename "$f" .c)
   if ! gcc -std=c89 -pedantic -Wall -Wextra -Werror -o "$BIN/$n" "$f"; then
      echo "COMPILAZIONE FALLITA: $n"; FALLITI=1
   fi
done
[ $FALLITI -eq 0 ] || { echo "TEST FALLITI"; exit 1; }

CASO=""
nuovo() {            # nuovo "descrizione": cartella vuota per un caso
   CASO="$1"
   D=$(mktemp -d "$BIN/caso.XXXX")
   cd "$D" || exit 1
}
put() { printf '%b' "$2" > "$1"; }                  # put file contenuto
# esegui prog input [argomenti...]: lancia il programma copiato come ./nome
esegui() {
   local p=$1 in=$2; shift 2
   ULTIMO="$p"; ULTIMO_IN="$in"; ULTIMO_ARGS="$*"
   cp "$BIN/$p" "./$p"
   printf '%b' "$in" | "./$p" "$@" > out.txt 2>&1
}
# atteso testo: confronta lo stdout dell'ultima esecuzione
atteso() {
   printf '%s\t%s\t%s\t%s\n' "$ULTIMO" "$ULTIMO_IN" "$ULTIMO_ARGS" "$1" >> "$BIN/fatti"
   printf '%b' "$1" > exp.txt
   if ! diff exp.txt out.txt > /dev/null; then
      echo "FALLITO [$CASO] output"; echo "--- atteso"; cat exp.txt; echo "--- ottenuto"; cat out.txt
      FALLITI=1
   fi
}
# file nome contenuto: confronta il contenuto di un file prodotto
file() {
   printf '%b' "$2" > exp.txt
   if [ ! -f "$1" ] || ! diff exp.txt "$1" > /dev/null; then
      echo "FALLITO [$CASO] file $1"; FALLITI=1
   fi
}

TESTO='ciao\nmondo\n'

# ---------------- teoria ----------------
nuovo "apri senza file";   esegui 20_apri "";  atteso 'impossibile aprire dati.txt\n'
nuovo "apri con file";     put dati.txt 'qualunque cosa\n'; esegui 20_apri ""; atteso 'dati.txt aperto\n'
nuovo "scrivi/leggi/feof"
esegui 20_scrivi "";  atteso 'scritto quadrati.txt\n'
file quadrati.txt '1 1\n2 4\n3 9\n4 16\n5 25\n'
esegui 20_leggi "";   atteso 'righe lette: 5, somma dei quadrati: 55\n'
esegui 20_feof "";    atteso 'righe lette: 6, somma dei quadrati: 80\n'
nuovo "fgetc"; put testo.txt "$TESTO"; esegui 20_fgetc ""; atteso 'caratteri: 11, righe: 2\n'
nuovo "fgets"; put testo.txt "$TESTO"; esegui 20_fgets ""; atteso '1: ciao (4 caratteri)\n2: mondo (5 caratteri)\n'
nuovo "binint"; esegui 20_binint ""; atteso 'letto 3\nletto 1000000\nletto -7\nletto 42\n'
[ "$(wc -c < numeri.bin)" -eq 16 ] || { echo "FALLITO [binint] dimensione"; FALLITI=1; }
nuovo "binstruct/seek"
esegui 20_binstruct ""; atteso 'Anna 1001 27.50\nBruno 1002 24.00\nCarla 1003 29.25\n'
esegui 20_seek "1";     atteso 'record nel file: 3\nrecord 1: Bruno 1002 24.00\n'
esegui 20_seek "0";     atteso 'record nel file: 3\nrecord 0: Anna 1001 27.50\n'
esegui 20_seek "3";     atteso 'record nel file: 3\nil record 3 non esiste\n'
nuovo "args"
cp "$BIN/20_args" ./args
printf '' | ./args ciao 42 dati.txt > out.txt
atteso 'argc = 4\nargv[0] = "./args"\nargv[1] = "ciao"\nargv[2] = "42"\nargv[3] = "dati.txt"\n'
printf '' | ./args > out.txt
atteso 'argc = 1\nargv[0] = "./args"\n'
printf '' | ./args "due parole" uno > out.txt
atteso 'argc = 3\nargv[0] = "./args"\nargv[1] = "due parole"\nargv[2] = "uno"\n'
nuovo "contarighe"; put testo.txt "$TESTO"
cp "$BIN/20_contarighe" ./contarighe
printf '' | ./contarighe testo.txt > out.txt;  atteso 'testo.txt: 2 righe\n'
printf '' | ./contarighe > out.txt;            atteso 'uso: contarighe nomefile\n'
printf '' | ./contarighe manca.txt > out.txt;  atteso 'impossibile aprire manca.txt\n'

# ---------------- gradino 0 ----------------
nuovo "0.1 a"; esegui 20_0_1 '42\n';  atteso 'scritto numero.txt\n'; file numero.txt '42\n'
nuovo "0.1 b"; esegui 20_0_1 '0\n';   atteso 'scritto numero.txt\n'; file numero.txt '0\n'
nuovo "0.1 c"; esegui 20_0_1 '-7\n';  atteso 'scritto numero.txt\n'; file numero.txt '-7\n'
nuovo "0.1 d"; put numero.txt '123456\n'; esegui 20_0_1 '7\n'; atteso 'scritto numero.txt\n'; file numero.txt '7\n'

nuovo "0.2 a"; put numero.txt '42\n'; esegui 20_0_2 ''; atteso '84\n'
nuovo "0.2 b"; put numero.txt '0\n';  esegui 20_0_2 ''; atteso '0\n'
nuovo "0.2 c"; put numero.txt '-5\n'; esegui 20_0_2 ''; atteso '-10\n'
nuovo "0.2 d";                         esegui 20_0_2 ''; atteso 'impossibile aprire numero.txt\n'

nuovo "0.3 a"; put numeri.txt '4\n7\n2\n'; esegui 20_0_3 ''; atteso '3\n'
nuovo "0.3 b"; put numeri.txt '';          esegui 20_0_3 ''; atteso '0\n'
nuovo "0.3 c";                             esegui 20_0_3 ''; atteso 'impossibile aprire numeri.txt\n'

nuovo "0.4 a"; put testo.txt 'Ciao\n'; esegui 20_0_4 ''; atteso 'C\n'
nuovo "0.4 b"; put testo.txt '';       esegui 20_0_4 ''; atteso 'file vuoto\n'
nuovo "0.4 c";                         esegui 20_0_4 ''; atteso 'impossibile aprire testo.txt\n'

nuovo "0.5 a"; put testo.txt 'ciao\nmondo\n'; esegui 20_0_5 ''; atteso '[ciao\n]\n'
nuovo "0.5 b"; put testo.txt 'x';            esegui 20_0_5 ''; atteso '[x]\n'
nuovo "0.5 c"; put testo.txt '';             esegui 20_0_5 ''; atteso 'file vuoto\n'

nuovo "0.6 a"; esegui 20_0_6 '42\n'; atteso 'scritto valore.bin\n'; [ "$(wc -c < valore.bin)" -eq 4 ] || { echo "FALLITO [0.6 a] dimensione"; FALLITI=1; }
nuovo "0.6 b"; esegui 20_0_6 '0\n';  atteso 'scritto valore.bin\n'; [ "$(wc -c < valore.bin)" -eq 4 ] || { echo "FALLITO [0.6 b] dimensione"; FALLITI=1; }
nuovo "0.6 c"; esegui 20_0_6 '-7\n'; atteso 'scritto valore.bin\n'; [ "$(wc -c < valore.bin)" -eq 4 ] || { echo "FALLITO [0.6 c] dimensione"; FALLITI=1; }

nuovo "0.7 a"; esegui 20_0_6 '42\n'; esegui 20_0_7 ''; atteso '42\n'
nuovo "0.7 b"; esegui 20_0_6 '0\n';  esegui 20_0_7 ''; atteso '0\n'
nuovo "0.7 c"; esegui 20_0_6 '-7\n'; esegui 20_0_7 ''; atteso '-7\n'
nuovo "0.7 d";                        esegui 20_0_7 ''; atteso 'impossibile aprire valore.bin\n'

# ---------------- gradino 1 ----------------
nuovo "1.1 a"; esegui 20_1_1 '4 7 2 0\n'; atteso 'scritti 3\n'; file numeri.txt '4\n7\n2\n'
nuovo "1.1 b"; esegui 20_1_1 '0\n';       atteso 'scritti 0\n'; file numeri.txt ''
nuovo "1.1 c"; esegui 20_1_1 '-5 0\n';    atteso 'scritti 1\n'; file numeri.txt '-5\n'

nuovo "1.2 a"; put numeri.txt '4\n7\n2\n'; esegui 20_1_2 ''; atteso '3 numeri, somma 13\n'
nuovo "1.2 b"; put numeri.txt '';          esegui 20_1_2 ''; atteso '0 numeri, somma 0\n'
nuovo "1.2 c";                             esegui 20_1_2 ''; atteso 'impossibile aprire numeri.txt\n'

nuovo "1.3 a"; put testo.txt 'banana\nananas\n'; esegui 20_1_3 'a'; atteso '6\n'
nuovo "1.3 b"; put testo.txt 'banana\nananas\n'; esegui 20_1_3 'n'; atteso '4\n'
nuovo "1.3 c"; put testo.txt '';                 esegui 20_1_3 'a'; atteso '0\n'

nuovo "1.4 a"; put testo.txt '# titolo\ncorpo\n#fine\n'; esegui 20_1_4 '#'; atteso '# titolo\n#fine\n'
nuovo "1.4 b"; put testo.txt '# titolo\ncorpo\n#fine\n'; esegui 20_1_4 'c'; atteso 'corpo\n'
nuovo "1.4 c"; put testo.txt '# titolo\ncorpo\n#fine\n'; esegui 20_1_4 'x'; atteso ''

nuovo "1.5 a"; esegui 20_1_5 '4 7 2 0\n';         atteso 'letti: 4 7 2\n'
nuovo "1.5 b"; esegui 20_1_5 '0\n';               atteso 'letti:\n'
nuovo "1.5 c"; esegui 20_1_5 '1000000 -3 0\n';    atteso 'letti: 1000000 -3\n'

# ---------------- gradino 2 ----------------
nuovo "2.1 a"; put numeri.txt '4\n7\n2\n'; esegui 20_2_1 ''; atteso 'copiati 2 su 3\n'; file pari.txt '4\n2\n'
nuovo "2.1 b"; put numeri.txt '7\n';       esegui 20_2_1 ''; atteso 'copiati 0 su 1\n'; file pari.txt ''
nuovo "2.1 c"; put numeri.txt '-4\n0\n';   esegui 20_2_1 ''; atteso 'copiati 2 su 2\n'; file pari.txt '-4\n0\n'

nuovo "2.2"; put testo.txt 'banana\nananas\n'
cp "$BIN/20_2_2" ./conta
ULTIMO=20_2_2 ULTIMO_IN='' ULTIMO_ARGS='a testo.txt'; printf '' | ./conta a testo.txt > out.txt; atteso '6\n'
ULTIMO=20_2_2 ULTIMO_IN='' ULTIMO_ARGS='a'; printf '' | ./conta a > out.txt;           atteso 'uso: conta carattere file\n'
ULTIMO=20_2_2 ULTIMO_IN='' ULTIMO_ARGS='a manca.txt'; printf '' | ./conta a manca.txt > out.txt; atteso 'impossibile aprire manca.txt\n'

nuovo "2.3"; esegui 20_1_5 '4 7 2 0\n'
esegui 20_2_3 '0\n'; atteso 'elementi: 3\nposizione 0: 4\n'
esegui 20_2_3 '2\n'; atteso 'elementi: 3\nposizione 2: 2\n'
esegui 20_2_3 '3\n'; atteso 'elementi: 3\nposizione 3 inesistente\n'

nuovo "2.4 a"; put testo.txt 'ciao\narrivederci\nok\n'; esegui 20_2_4 ''; atteso 'righe: 3\npiu'"'"' lunga: arrivederci\n'
nuovo "2.4 b"; put testo.txt 'banana\nananas\n';         esegui 20_2_4 ''; atteso 'righe: 2\npiu'"'"' lunga: banana\n'
nuovo "2.4 c"; put testo.txt '';                         esegui 20_2_4 ''; atteso 'righe: 0\n'

# ---------------- gradino 3 ----------------
MAG='vite 120\ndado 75\nrondella 300\n'
nuovo "3.1 a"; put magazzino.txt "$MAG"; esegui 20_3_1 ''; atteso 'registrati 3\nvite 120\ndado 75\nrondella 300\n'
nuovo "3.1 b"; put magazzino.txt 'bullone 1\n'; esegui 20_3_1 ''; atteso 'registrati 1\nbullone 1\n'
nuovo "3.1 c"; put magazzino.txt '';   esegui 20_3_1 ''; atteso 'registrati 0\n'

nuovo "3.2 a"; put magazzino.txt "$MAG"; esegui 20_3_1 ''
esegui 20_3_2 'dado -5\n';  atteso 'dado: 70\nvite 120\ndado 70\nrondella 300\n'
esegui 20_3_2 'dado -5\n';  atteso 'dado: 65\nvite 120\ndado 65\nrondella 300\n'
nuovo "3.2 b"; put magazzino.txt "$MAG"; esegui 20_3_1 ''
esegui 20_3_2 'rondella 10\n'; atteso 'rondella: 310\nvite 120\ndado 75\nrondella 310\n'
nuovo "3.2 c"; put magazzino.txt "$MAG"; esegui 20_3_1 ''
esegui 20_3_2 'chiodo 4\n'; atteso 'chiodo non trovato\nvite 120\ndado 75\nrondella 300\n'

nuovo "3.3 a"; put a.txt '1\n4\n9\n'; put b.txt '2\n3\n10\n12\n'; esegui 20_3_3 ''
atteso 'scritti 7\n'; file fusione.txt '1\n2\n3\n4\n9\n10\n12\n'
nuovo "3.3 b"; put a.txt ''; put b.txt '5\n'; esegui 20_3_3 ''
atteso 'scritti 1\n'; file fusione.txt '5\n'
nuovo "3.3 c"; put a.txt '2\n'; put b.txt '2\n'; esegui 20_3_3 ''
atteso 'scritti 2\n'; file fusione.txt '2\n2\n'

# ---------------- problema finale ----------------
nuovo "F a"; put imballi.txt 'vaso 2.5\nlibri 12\ncuscino 0.8\n'; esegui 20_F_1 '2.5\n'
atteso 'letti 3\npesanti 1, leggeri 2\n'
file Rapporto.txt '[ vaso, 2.50 ]\n[ libri, 12.00 ]\n[ cuscino, 0.80 ]\n'
nuovo "F b"; put imballi.txt ''; esegui 20_F_1 '1\n'
atteso 'letti 0\npesanti 0, leggeri 0\n'; file Rapporto.txt ''
nuovo "F c"; esegui 20_F_1 '1\n'; atteso 'impossibile aprire imballi.txt\n'

# ---------------- ripasso ----------------
HTML=${ROOT}/site/ch/20_file.html
nellhtml() { grep -qF -- "$1" "$HTML" || { echo "CASO NON PRESENTE NELL'HTML: $1"; FALLITI=1; }; }
nuovo "R.1 a"; put voti.txt 'anna 27\nbruno 30\ncarla 24\n'; esegui 20_R_1 ''; atteso 'studenti: 3\nmedia: 27.00\nmigliore: bruno (30)\n'
nellhtml '<div>voti.txt: <code>anna 27↵bruno 30↵carla 24↵</code> → <code>studenti: 3↵media: 27.00↵migliore: bruno (30)</code></div>'
nuovo "R.1 b"; put voti.txt 'luca 25\ngina 25\n'; esegui 20_R_1 ''; atteso 'studenti: 2\nmedia: 25.00\nmigliore: luca (25)\n'
nellhtml '<div>voti.txt: <code>luca 25↵gina 25↵</code> → <code>studenti: 2↵media: 25.00↵migliore: luca (25)</code></div>'
nuovo "R.1 c"; put voti.txt ''; esegui 20_R_1 ''; atteso 'nessuno studente\n'
nellhtml '<div>voti.txt vuoto → <code>nessuno studente</code></div>'
nuovo "R.1 d"; esegui 20_R_1 ''; atteso 'impossibile aprire voti.txt\n'
nellhtml '<div>voti.txt assente → <code>impossibile aprire voti.txt</code></div>'

nuovo "R.2 a"; put testo.txt 'anna\nciao\nossesso\n'; esegui 20_R_2 ''; atteso 'palindrome 2 su 3\n'; file palindrome.txt 'anna\nossesso\n'
nellhtml '<div>testo.txt: <code>anna↵ciao↵ossesso↵</code> → <code>palindrome 2 su 3</code>; palindrome.txt: <code>anna↵ossesso↵</code></div>'
nuovo "R.2 b"; put testo.txt 'a b\n\nxy\n'; esegui 20_R_2 ''; atteso 'palindrome 1 su 3\n'; file palindrome.txt '\n'
nellhtml '<div>testo.txt: <code>a b↵↵xy↵</code> → <code>palindrome 1 su 3</code>; palindrome.txt: <code>↵</code></div>'
nuovo "R.2 c"; put testo.txt ''; esegui 20_R_2 ''; atteso 'palindrome 0 su 0\n'; file palindrome.txt ''
nellhtml '<div>testo.txt vuoto → <code>palindrome 0 su 0</code>; palindrome.txt vuoto</div>'
nuovo "R.2 d"; esegui 20_R_2 ''; atteso 'impossibile aprire testo.txt\n'
nellhtml '<div>testo.txt assente → <code>impossibile aprire testo.txt</code></div>'

# Ogni caso "Prova con" dell'HTML deve comparire tra quelli provati qui sopra (programma, input, argomenti, uscita).
python3 -I "$ROOT/code/ex/copertura_html.py" --lez20 "$HTML" "$BIN/fatti" || FALLITI=1
if [ $FALLITI -eq 0 ]; then echo "TUTTI I TEST PASSATI"; else echo "TEST FALLITI"; exit 1; fi
