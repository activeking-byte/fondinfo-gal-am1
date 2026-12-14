# Specifica: scale di esercizi per il progetto "C89 a piramide"

Contesto: pagina di studio in italiano per uno studente del primo anno di Ingegneria Informatica
(Politecnico di Milano, corso Fondamenti di Informatica, linguaggio ANSI C89, esame scritto su carta).
Lo studente ha criticato gli esercizi attuali: salti di difficoltà, esercizi che usano concetti
mai spiegati, nessuna progressione. Il tuo compito è scrivere, per le lezioni assegnate, una
SCALA di esercizi che costruisca competenze solide.

## Struttura obbligatoria della scala (per ogni lezione)

1. **Gradino 1 – mattoni** (4-5 esercizi): applicazione diretta e minima di UN SOLO concetto nuovo
   della lezione alla volta. Devono essere risolvibili in pochi minuti da chi ha appena letto la lezione.
2. **Gradino 2 – combinare** (3-4 esercizi): ognuno riusa esplicitamente uno o più esercizi del
   gradino 1 ("parti dalla soluzione di 1.2 e …").
3. **Gradino 3 – ragionare** (2-3 esercizi): richiedono di progettare lo stato / l'algoritmo, sempre
   costruiti sui gradini precedenti, con riferimenti espliciti.
4. **Problema finale** (1, eventualmente 2): livello tema d'esame. Va dichiarato da quali esercizi si
   costruisce ("Si costruisce con: 1.3, 2.2, 3.1"), e la soluzione deve mostrare la scomposizione nei
   passi già fatti. Dove la lezione attuale contiene già un esercizio/tema d'esame adatto (vedi il file
   della lezione), riusalo come problema finale o come gradino 3, riscrivendone il testo in modo completo.

Ogni gradino aggiunge UNA difficoltà alla volta. Nessun salto.

## Regole sui contenuti

- Usa SOLO concetti spiegati nella lezione corrente e nelle precedenti (elenco sotto). È l'errore
  che lo studente ha segnalato più spesso: niente funzioni diverse da main prima della lezione 12,
  niente puntatori prima della 13, niente `->` prima della 15, niente string.h prima della 10,
  niente malloc prima della 18, niente file/argc/argv prima della 20.
- Ogni testo è completo e non ambiguo: dice cosa si legge (e in che formato), cosa si stampa,
  come si comportano i casi limite. Include SEMPRE almeno un esempio concreto.
- Ogni esercizio ha un blocco "Prova con" con 2-3 casi: input esatto → output atteso esatto,
  incluso almeno un caso limite (sequenza vuota, un solo elemento, valore in prima/ultima posizione…).
  Servono allo studente per verificare da solo il proprio programma.
- Soluzione: prima il ragionamento (2-6 frasi, in prosa semplice e precisa: stato, passaggio,
  inizio, fine; perché funziona), poi il codice. Niente frasi ad effetto, niente tono scherzoso,
  niente elenchi puntati nel testo.
- Italiano corretto, registro da buon libro di testo: chiaro, essenziale, rigoroso.
- Codice ANSI C89 rigoroso: dichiarazioni in cima ai blocchi, commenti solo /* */, niente
  `for (int i…)`, niente `bool`, `int main()` con `return 0;`. Indentazione 3 spazi, stile come i file
  esistenti in code. Commenti brevi solo dove spiegano il perché.
- Le lezioni 1 e 3 sono senza programmi da scrivere (lezione 1: tracciamento su carta; lezione 3:
  conversioni su carta). Lì gli esercizi sono su carta, con soluzione in prosa/tabella; nessun codice.

## Formato dei file da produrre

### 1. Frammento HTML: site/ex/NN_id.html
(NN e id come nel nome del file della lezione in site/ch/, es. 08_array.html → ex/08_array.html)

Contiene SOLO la sezione esercizi, che sostituirà la sezione "<h2>Esercizi</h2> … " della lezione.
Usa esattamente queste classi:

```html
<h2>Esercizi: la scala</h2>
<p class="ladder">Una frase su come è costruita la scala di questa lezione.</p>

<h3 class="step">Gradino 1 · mattoni</h3>
<div class="ex"><div class="et"><span>1.1</span>Titolo breve</div>
<p>Testo completo, con esempio.</p>
<div class="prova"><b>Prova con</b>
<div><code>4 7 2 -1</code> → <code>somma: 13</code></div>
<div><code>-1</code> → <code>somma: 0</code></div>
</div>
<details><summary>Suggerimento</summary><p>…</p></details>   <!-- facoltativo -->
<details><summary>Soluzione</summary><p>Ragionamento…</p><!--code:ex/08_1_1.c#main--></details>
</div>

<h3 class="step">Gradino 2 · combinare</h3>
<div class="ex"><div class="et"><span>2.1</span>Titolo</div>
<p class="uses">Parte da: 1.1, 1.3</p>
...
<h3 class="step">Gradino 3 · ragionare</h3>
...
<h3 class="step">Problema finale</h3>
<div class="ex final"><div class="et"><span>F</span>Titolo</div>
<p class="uses">Si costruisce con: 1.2, 2.1, 3.1</p>
...
```

Per esercizi su carta (lezioni 1, 3) la soluzione è solo testo/tabella, senza `<!--code:…-->`.
Per "Prova con" con input/output multiriga scrivi `\n` come ↵ dentro il <code>, es. `<code>3↵5↵-1</code>`.
In HTML scrivi `&lt;` `&gt;` `&amp;` dove serve.

### 2. Soluzioni in C: code/ex/NN_G_K.c
(es. 08_1_1.c, 08_2_3.c, 08_F_1.c). Il marcatore `/*@snip main*/` va sulla prima riga e
`/*@end*/` sull'ultima riga del codice da mostrare. Per le lezioni < 12 il frammento è il programma
intero (include compresi). Per le lezioni >= 12, se l'esercizio chiede una funzione, il frammento può
contenere solo le funzioni richieste (più i tipi necessari), e il main di prova sta FUORI dai marcatori
(dopo /*@end*/); se chiede un programma, il frammento è il programma intero.

### 3. Test: code/ex/test_NN.sh
Script bash che, per ogni soluzione, compila con
`gcc -std=c89 -pedantic -Wall -Wextra -Werror` (zero avvisi ammessi) e verifica che, per OGNI caso
"Prova con" dell'HTML, l'output del programma sia esattamente quello atteso (usa printf e diff/confronto
di stringhe; i casi devono coincidere carattere per carattere con quelli scritti nell'HTML).
Per le lezioni con malloc esegui anche `valgrind -q --leak-check=full --error-exitcode=9`.
Lo script deve terminare stampando `TUTTI I TEST PASSATI` solo se tutto passa. ESEGUILO e correggi
finché passa. Non modificare file che non sono tuoi.

Attenzione all'output: se un programma stampa un messaggio di richiesta (es. "voto: ") fa parte
dell'output atteso; preferisci programmi che NON stampano messaggi di richiesta, così i casi di prova
restano puliti.

## Metadati

Ogni `<div class="ex">` porta quattro attributi, letti da `tools/novice/exmeta.py` (`python3 -I tools/novice/exmeta.py --root .` stampa il numero di esercizi per lezione e fallisce se ne manca uno):

```html
<div class="ex" data-id="08.2.1" data-g="2" data-usa="08.1.1,08.1.3" data-schemi="">
<div class="ex final" data-id="17.F.2" data-g="F" data-usa="17.1.2,17.1.5,17.3.3" data-schemi="">
```

- `data-id`: `NN.G.K`, con NN il prefisso numerico del file della lezione (`08`, `02b`), G il gradino (0, 1, 2, 3, F, R) e K il numero dentro il gradino. Il problema finale è `NN.F.1`; se la lezione ne ha due, con `F1` e `F2` nel `<span>`, sono `NN.F.1` e `NN.F.2`. L'id è unico e il numero del `<span>` dell'intestazione resta quello letto dallo studente (`1.1`, `F`, `F1`).
- `data-g`: il gradino, cioè `0`, `1`, `2`, `3`, `F` o `R`.
- `data-usa`: id completi, separati da virgola, degli esercizi su cui l'esercizio si appoggia. Si ricavano dal testo ("Parte da: 1.2", "Si costruisce con: 1.3, 2.2", "riusa 2.1", "dell'esercizio 1.4 della lezione 13") e mai oltre: se il testo non cita un esercizio precedente il valore è vuoto (`data-usa=""`). I riferimenti a lezioni senza un id preciso ("la fusione della lezione 9") e quelli ai file degli appunti del corso non entrano. Ogni id citato esiste e viene prima nell'ordine di pagina.
- `data-schemi`: id degli schemi usati, separati da virgola; vuoto finché non esiste il catalogo degli schemi.
- `data-carta="1"`: l'esercizio si fa su carta o al terminale (lezioni 01, 03, 02b, tracciamenti e "prevedi che cosa stampa", esercizi di sola memoria come 18.0.1) e la sua soluzione non ha codice C da mostrare. Le righe "Prova con" servono allo studente per controllare il metodo e non sono ingresso/uscita di un programma suo: `gate.py` non le esegue e, dato un `.c`, lo compila soltanto, poi stampa "esercizio su carta: confronta con la soluzione" ed esce con 0. Regola controllata da `exmeta.py`: un esercizio senza `<!--code:…-->` nella soluzione deve avere `data-carta="1"`; uno con soluzione in C non lo ha.
- `data-bin="1"`: l'esercizio parte da un file binario prodotto da un altro esercizio (per esempio `numeri.bin` creato da 20.1.5). I suoi casi "Prova con" che non dichiarano i file con la forma `nome: contenuto` non sono eseguibili e `gate.py` li salta, segnalandoli come SALTATO. Senza l'attributo ogni caso leggibile viene eseguito, anche se l'esercizio nomina file `.bin` (per esempio uno che li scrive da solo).
- Solo palestra: `data-lez="05,08"`, le lezioni di cui servono i contenuti.

Nella scala di una lezione l'esercizio ha `lez` pari alla sola lezione corrente. Un esercizio senza `data-id` è un errore.

### Gradino 0 e Ripasso

- **Gradino 0 · base base** (`G` = 0, 4-6 esercizi) viene prima del gradino 1: ogni esercizio introduce un solo elemento della lezione in un programma di poche righe. Intestazione `<h3 class="step">Gradino 0 · base base</h3>`, numerazione `0.1`, `0.2`, …, soluzioni `code/ex/NN_0_K.c`.
- **Ripasso** (`G` = R, 2-3 esercizi) viene dopo il problema finale, dalla lezione 05 in poi: mescola la lezione corrente con almeno una lezione precedente non adiacente, e dichiara `data-usa` e `data-schemi`. Intestazione `<h3 class="step">Ripasso</h3>`, numerazione `R1`, `R2`, … nel `<span>`, id `NN.R.1`, `NN.R.2`, …, soluzioni `code/ex/NN_R_K.c`.
- Formato, "Prova con", soluzione con il ragionamento prima del codice e test `code/ex/test_NN.sh`: come per gli altri gradini.

## Cosa introduce ogni lezione (concetti disponibili)

1  macchina — variabili int, assegnamento, stato, scambio con variabile ausiliaria (solo carta)
2  programma — struttura del programma, int/float/double/char, printf/scanf (%d %f %lf %c %.2f, " %c"), #define, + - * / %, divisione intera, conversioni, cast. NIENTE if.
3  bit — binario, esadecimale, complemento a 2, overflow, frazioni binarie, float, ASCII (solo carta)
3b laboratorio — (lezione nuova, la scrivo io) compilare, eseguire, leggere gli errori, provare con casi, ridirezione dell'input
4  decisioni — confronti, && || !, De Morgan, cortocircuito, if/else, else if, switch
5  cicli — while, do-while, for, tracciamento, terminazione
6  metodo — progetto per differenza: stato, accumulatori, contatori, massimo/minimo, lettura fino a terminatore (lettura prima del ciclo + in fondo al corpo), stato con più variabili (primo e secondo massimo)
7  algoritmi — Euclide, divisione per sottrazioni, logaritmo intero, cifre di un numero, base b, Horner, Run-Length, compressione caratteri
8  array — dichiarazione, indici, inizializzazione, scansione, massimo parziale (grattacieli), ricerca lineare con cortocircuito, copia/confronto elemento per elemento
9  algarray — ricerca binaria, copia selettiva (due indici), fusione, inserimento con spostamento, selection/bubble/insertion sort, massimi locali, polinomi come array
10 stringhe — char[], '\0', scanf %s con limite, scansione fino al terminatore, palindromi, ricerca di parola, string.h (strlen strcpy strcat strcmp)
11 matrici — dichiarazione, row-major, cicli annidati, risultato per riga, proprietà su coppie (simmetria), "per ogni… esiste…"
12 funzioni — definizione, prototipo, return, void, parametri per valore, record di attivazione, visibilità, static
13 puntatori — &, *, NULL, p = q vs *p = *q, passaggio di indirizzi (Scambia), aritmetica dei puntatori, nome array = indirizzo
14 parametri — array/stringhe/matrici come parametri (int V[], int n; int M[][C]), struct per valore/indirizzo (cenno), più risultati con puntatori
15 struct — typedef, enum, struct, assegnamento tra struct, `->`, liste sequenziali (ricerca, stampa, svuota, inserimento in coda / in ordine, cancellazione; versione funzione e procedura)
16 ricorsione — casi base e passo, pila delle chiamate, fattoriale, MCD, potenza, ricerca binaria ricorsiva, Hanoi, Fibonacci con memoria
17 progric — progettare: ridurre, fidarsi della chiamata, completare; posizione della chiamata (Inverti); parti di array (V+1, n-1); parametro aggiuntivo (AlmenoN con k)
18 dinamica — malloc/free, heap vs pila, sizeof, spazzatura, riferimento fluttuante
19 liste — liste dinamiche: tipo ElemLista/ListaDiElem (info, prox), scansione, ricerca, inserimento in testa/fondo/ordine, cancellazione, deallocazione, inversione, versioni iterative e ricorsive, doppio puntatore
20 file — (lezione da riscrivere, vedi incarico specifico)

Leggi i file delle lezioni assegnate in site/ch/ per vedere il livello e gli esempi
già presenti, e il codice esistente in code/ (in particolare pre/, c01…c10)
per riusarne lo stile e, dove utile, gli algoritmi.

### Prova con per la palestra, con file

Una riga è `<div><code>input</code> (<code>nome</code>: <code>contenuto</code>, …) → <code>uscita</code> (<code>nome</code>: <code>contenuto</code>, …)</div>`: a sinistra l'input da tastiera (`—` = nessun input) e i file che esistono prima; a destra l'uscita su schermo e il contenuto atteso dei file dopo l'esecuzione.
Il nome speciale `argv` contiene gli argomenti della riga di comando separati da spazi; `↵` è l'a capo; un file non nominato a sinistra non esiste. `code/palestra/test.sh` esegue ogni caso in una cartella vuota e confronta i file byte per byte.
