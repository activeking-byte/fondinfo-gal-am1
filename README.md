# Fondamenti di Informatica, GAL, Analisi 1

Tre siti di studio in un solo repository. Ogni progetto ha la sua cartella con la struttura originale e la cronologia dei commit.

| Cartella | Materia |
|---|---|
| [`c89/`](c89/) | Fondamenti di Informatica (C89) |
| [`gal/`](gal/) | Geometria e Algebra Lineare |
| [`analisi1/`](analisi1/) | Analisi matematica 1 |

Il workflow in `.github/workflows/pages.yml` costruisce i tre progetti e pubblica un unico sito con le sezioni `/c89/`, `/gal/` e `/analisi1/`.
Per lavorare su un progetto, apri la sua cartella: `make` e le istruzioni di build sono dentro ciascuna.
