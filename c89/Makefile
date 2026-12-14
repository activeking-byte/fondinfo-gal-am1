.PHONY: all build test test-interprete audit trace help check-syntax check-deps novice-views test-ui

help:
	@echo "make build   - genera dist/C89_piramide.html"
	@echo "make test    - esegue tutti i test delle soluzioni (code/ex/test_NN.sh), del codice degli schemi (code/schemi/test.sh) e della palestra (code/palestra/test.sh)"
	@echo "make audit   - controlla l'ordine dei concetti nelle lezioni"
	@echo "make trace NAME=t05_somma INPUT='4 7 2 -1' - rigenera una traccia (serve gdb)"
	@echo "make check-syntax - controlla che il codice mostrato non usi costrutti non ancora spiegati (usa novice-views)"
	@echo "make check-deps - controlla dipendenze tra esercizi (usa, schemi, codice delle soluzioni e delle schede degli schemi; usa novice-views)"
	@echo "make novice-views - rigenera tools/novice/build (used.json, prose/, student/)"
	@echo "make test-ui - prova la palestra nel browser con Playwright (serve node + playwright; NON fa parte di all)"
	@echo "make test-interprete - prova l'interprete C del Laboratorio su tutti i casi Prova con (serve node; senza, si salta)"
	@echo "make all     - test + test-interprete + check-syntax + check-deps + audit + build"

build:
	python3 site/build.py

test:
	@fail=0; for t in code/ex/test_*.sh; do printf '%s: ' $$(basename $$t); \
	  bash $$t 2>&1 | tail -1 | grep -q 'TUTTI I TEST PASSATI' && echo ok || { echo FALLITO; fail=1; }; done; \
	  printf 'schemi/test.sh: '; bash code/schemi/test.sh 2>&1 | tail -1 | grep -q 'TUTTI I TEST PASSATI' && echo ok || { echo FALLITO; fail=1; }; \
	  printf 'palestra/test.sh: '; bash code/palestra/test.sh 2>&1 | tail -1 | grep -q 'TUTTI I TEST PASSATI' && echo ok || { echo FALLITO; fail=1; }; exit $$fail

audit:
	python3 site/audit.py

trace:
	cd site && ./trace.sh $(NAME) "$(INPUT)" && python3 post.py $(NAME) "$(INPUT)"

novice-views:
	python3 -I tools/novice/extract.py --root .
	python3 -I tools/novice/prose.py --root .
	python3 -I tools/novice/student_view.py --root .

check-syntax: novice-views
	python3 -I -m unittest discover -s tools/novice -p 'test_*.py'
	python3 -I tools/novice/check.py --root .

check-deps: novice-views
	python3 -I tools/novice/check_deps.py --root .

# L'interprete del Laboratorio contro tutti i casi "Prova con": stessa uscita che gcc da' in `make test`.
test-interprete: novice-views
	@if command -v node >/dev/null; then \
	  python3 -I tools/novice/casi_interprete.py > tools/novice/build/casi.json && node tools/novice/test_interprete.mjs tools/novice/build/casi.json; \
	else echo "test-interprete: node non trovato, saltato"; fi

all: test test-interprete check-syntax check-deps audit build

# Prova dell'interfaccia (palestra, filtri, indizi, localStorage rotto, 375 px) con Playwright.
# Non e' in `all` di proposito: richiede node e il pacchetto playwright con Chromium, che non sono
# requisiti del progetto (python3, gcc, bash). Dipende da build; si lancia a parte.
test-ui: build
	@command -v node >/dev/null || { echo "test-ui: node non trovato"; exit 1; }
	node tools/novice/test_palestra.js dist/C89_piramide.html
