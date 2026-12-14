# Strumenti di verifica per lo studente principiante

Solo libreria standard di Python; si lanciano con `python3 -I`. Tutti accettano `--root PROJECT_DIR` e scrivono in `tools/novice/build/` (ignorata da git).

- `ctok.py`: tokenizza il C e restituisce le feature usate (`kw:for`, `op:*deref`, `fmt:%ld`, ...) con la riga.
- `extract.py`: per ogni lezione raccoglie il codice mostrato e le feature che usa, in `build/used.json`.
- `prose.py`: scrive la prosa di ogni lezione (senza soluzioni) in `build/prose/`.
- `student_view.py`: come `prose.py` ma con il codice mostrato, in `build/student/`.
- `dictionary.py`: carica `explained_*.json` (feature spiegate, con citazione) e `vocab.json`; scarta le citazioni non presenti nella prosa.
- `check.py`: confronta uso e spiegazione, scrive `build/report_check.md`, esce con 1 se nel codice c'è una voce `MAI` o `DOPO`.
- `gate.py`: `python3 -I gate.py [--root R] LEZIONE ESERCIZIO SOL.c` rifiuta soluzioni con costrutti non spiegati, compila in C89 e prova i casi "Prova con"; `check_code(root, lezione, src)` restituisce (rifiutati, imitati).
- `test_ctok.py`: test di `ctok.features` (`python3 -I -m unittest discover -s tools/novice`).
- `make novice-views` rigenera `build/`; `make check-syntax` lancia test e controllo.
