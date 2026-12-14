# C89 a piramide

Sito di studio per l'esame scritto (su carta) di Fondamenti di Informatica del Politecnico di Milano,
linguaggio ANSI C89. Le lezioni sono in ordine di prerequisiti: ogni lezione usa solo ciò che è stato
spiegato prima. Il programma si esegue passo per passo, gli esercizi hanno casi di prova verificati e
soluzioni con il ragionamento prima del codice.

Sito: https://activeking-byte.github.io/c89/

## Come si usa

- **Il percorso.** La pagina iniziale mostra le lezioni come una linea a tappe, dalla 1 in alto: verde = fatta, gialla = sei qui. "Continua da qui" apre la prossima lezione da fare.
- **Le tre tappe.** Ogni lezione è divisa in *Capire* (teoria), *Vedere* (esempio passo passo e verifica) e *Allenarsi* (la scala di esercizi). In fondo a ogni tappa c'è un solo pulsante "Avanti"; l'ultima segna la lezione come fatta.
- **I gradini.** Ogni lezione ha una scala di esercizi: 0 (si parte da zero, con la teoria appena letta),
  1 (mattoni, un concetto alla volta), 2 (combinare i mattoni), 3 (ragionare), F (problema finale in
  stile esame), R (ripasso).
- **Gli schemi.** Schede brevi dei modelli ricorrenti (contatore, massimo, scambio, ricerca, ...) con
  il codice e il motivo per cui funzionano.
- **La palestra.** Esercizi extra, filtrabili per lezione, schema, difficoltà e stato, ciascuno con indizi graduali e
  soluzione. Nessun esercizio è bloccato: scegli quello che vuoi.
- **La vista 3D.** Nelle lezioni 12-19 la memoria degli esempi passo passo si può vedere in due modi, *Classica* o *3D*, con
  gli stessi passi e gli stessi valori. La scelta resta salvata.
- **Il Laboratorio.** Scrivi un programma in C89, premi *Esegui* e guardi la memoria riga per riga. Gli errori tipici (indice fuori
  dall'array, puntatore mai inizializzato, memoria già liberata) sono spiegati con la riga. Gira nel browser, anche senza rete.
- **I progressi** si salvano nel browser (localStorage): restano sullo stesso dispositivo e browser.

## Uso offline

Il sito è un unico file. Scarica `dist/C89_piramide.html` (o l'`index.html` della pagina pubblicata) e
aprilo con il browser: non serve connessione.

## Compilare in locale

Servono python3, gcc e bash; valgrind per i test delle lezioni 18-19; gdb solo per rigenerare le tracce.

```
make build      # genera dist/C89_piramide.html
make test       # compila ed esegue tutte le soluzioni contro i casi "Prova con"
make audit      # controlla l'ordine dei concetti nelle lezioni
make check-syntax  # il codice mostrato non usa costrutti non ancora spiegati
make check-deps    # dipendenze tra esercizi, schemi e soluzioni
make all        # tutto quanto sopra
make test-ui    # prova la palestra nel browser (non è in "all")
```

`make test-ui` richiede node, il pacchetto `playwright` (`npm install playwright`) e Chromium
(`npx playwright install chromium`).

## Contribuire

Leggi `site/SPEC_esercizi.md`. In breve: C89 rigoroso (dichiarazioni in cima ai blocchi,
solo `/* */`, 3 spazi di indentazione), prosa italiana senza tono scherzoso, nessun concetto usato
prima di averlo spiegato, ogni esercizio con testo completo, esempio e blocco "Prova con". Le
soluzioni devono compilare con `gcc -std=c89 -pedantic -Wall -Wextra -Werror`. Non si modifica mai
`dist/` a mano: si cambiano le sorgenti e `make all` deve uscire con 0.

## Licenze

Codice, script e template: MIT (`LICENSE`). Testi di lezioni, esercizi e schemi: CC BY-SA 4.0
(`LICENSE-contenuti`). I testi d'esame citati restano di chi li ha prodotti. La vista 3D usa three.js, licenza
MIT (`site/tre_d/LICENSE-three`).

## Pubblicare il sito

1. Crea un repository pubblico su GitHub e carica il progetto con branch `main`.
2. Su GitHub: Settings → Pages → Source: **GitHub Actions**.
3. Ogni push su `main` esegue il workflow alla radice del repository (`.github/workflows/pages.yml`): lancia `make all` e pubblica
   `dist/C89_piramide.html` come `index.html`. Il workflow si può lanciare anche a mano (Actions →
   Pubblica il sito → Run workflow).
