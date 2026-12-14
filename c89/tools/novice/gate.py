"""Cancello per lo studente vincolato.

Uso: python3 -I gate.py [--root PROJECT_DIR] ID SOLUZIONE.c
  ID  id dell'esercizio, es. 08.2.1, 20.0.3, 08.F.1 oppure P.017 (palestra: la lezione e' il massimo di data-lez)
     (forme storiche ancora valide: gate.py [--root R] LEZIONE ESERCIZIO SOL.c, con LEZIONE = 08_array
      ed ESERCIZIO = 2.1 oppure F.1; gate.py PROJECT_DIR LEZIONE ESERCIZIO SOL.c)
Richiede build/used.json e build/prose: make novice-views.
L'esercizio e i casi si leggono con exmeta.load (scale in site/ex, lezione 20 in site/ch, palestra).
Da codice: gate.check_code(root, lezione, sorgente) -> (rifiutati, imitati), feature -> riga;
gate.find(root, id[, lezione]) -> esercizio; gate.run_cases(esercizio, sorgente) -> stato di uscita.
1. Rifiuta la soluzione se usa feature non spiegate nelle lezioni fino a LEZIONE inclusa.
2. Compila con gcc -std=c89 -pedantic -Wall -Wextra -Werror.
3. Esegue i casi "Prova con" dell'esercizio e confronta l'uscita carattere per carattere.
Gli esercizi con data-carta="1" (su carta o al terminale) saltano 1 e 3: se la soluzione e' un .c lo compila, poi stampa
"esercizio su carta: confronta con la soluzione" ed esce con 0.
Esce con 0 solo se tutto passa.
"""
import argparse, glob, json, os, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ctok import features
import exmeta
from dictionary import load, allowed_up_to, build_dir, DEFAULT_ROOT


def check_code(root, lesson, src):
    """Confronta le feature di src con quelle spiegate fino a LESSON.

    Ritorna (rifiutati, imitati), entrambi feature -> riga. Rifiutati: non spiegate e mai viste negli
    esempi; imitati: non spiegate ma presenti negli esempi (codice o tracce) delle lezioni fino a LESSON.
    Serve build/used.json e build/prose (make novice-views)."""
    order, _, present = load(root)
    if lesson not in present:
        sys.exit("dizionario mancante per " + lesson)
    allowed = allowed_up_to(order, lesson) | {"lit:string"}
    # costrutti visti negli esempi della lezione (non nelle soluzioni) fino a LESSON: imitabili
    seen = set()
    used_json = os.path.join(build_dir(root), "used.json")
    with open(used_json, encoding="utf-8") as f:
        used_all = json.load(f)
    for L in used_all:
        for f, us in L["used"].items():
            if any(u["kind"] in ("lezione:codice", "lezione:traccia") for u in us):
                seen.add(f)
        if L["file"][:-5] == lesson:
            break
    used = features(src)
    bad = {f: ln for f, ln in used.items() if f not in allowed and f not in seen}
    imit = {f: ln for f, ln in used.items() if f not in allowed and f in seen}
    return bad, imit


def find(root, exid, lesson=None):
    """Cerca l'esercizio con exmeta.load. Con lesson (es. 08_array) exid puo' essere "2.1" o "F.1"."""
    if lesson is not None and not exid.startswith("P."):
        exid = lesson.split("_")[0] + "." + (exid if exid.count(".") else exid + ".1")
    for e in exmeta.load(root):
        if e["id"] == exid:
            return e
    raise KeyError("esercizio %s non trovato (id come 08.2.1, 08.F.1, 20.0.3, P.017)" % exid)


def lesson_of(root, ex):
    """Lezione (nome del file in site/ch senza estensione) fino alla quale e' lecito usare i costrutti.
    Scale e lezione 20: il file stesso; palestra: la lezione con il numero massimo tra i data-lez."""
    if os.path.basename(os.path.dirname(ex["file"])) == "palestra":
        c = sorted(glob.glob(os.path.join(root, "site", "ch", max(ex["lez"]) + "_*.html")))
        return os.path.basename(c[0])[:-5]
    return os.path.basename(ex["file"])[:-5]


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=None)
    ap.add_argument("args", nargs="+", metavar="[PROJECT_DIR] ID SOLUZIONE.c")
    ns = ap.parse_args(argv)
    a = ns.args
    lez = None
    if len(a) == 2:
        root, (exid, sol) = ns.root or DEFAULT_ROOT, a
    elif len(a) == 3:
        root, (lez, exid, sol) = ns.root or DEFAULT_ROOT, a
    elif len(a) == 4:  # forma storica: PROJECT_DIR per primo
        root, lez, exid, sol = a
    else:
        ap.error("servono ID SOLUZIONE.c (con PROJECT_DIR opzionale in testa)")
    root = os.path.abspath(root)
    try:
        ex = find(root, exid, lez)
    except KeyError as e:
        print(e.args[0], file=sys.stderr)
        return 1
    if ex["carta"]:  # esercizio su carta: nessun costrutto da controllare, nessun caso da eseguire
        return run_cases(ex, sol)
    lesson = lesson_of(root, ex)
    with open(sol, encoding="utf-8") as f:
        src = f.read()
    bad, imit = check_code(root, lesson, src)
    if imit:
        print("AVVISO: costrutti copiati dagli esempi ma mai spiegati fin qui: " + ", ".join(sorted(imit)))
    if bad:
        print("RIFIUTATA: usi costrutti non ancora spiegati nel corso:")
        for f, ln in sorted(bad.items(), key=lambda x: x[1]):
            print("   riga %d: %s   | %s" % (ln, f, src.splitlines()[ln - 1].strip()))
        return 2
    return run_cases(ex, sol)


def run_cases(ex, sol):
    """Compila (C89, nessun avviso) ed esegue i casi "Prova con" come code/palestra/test.sh: ogni caso in una
    cartella vuota, file di ingresso creati prima, uscita e file prodotti confrontati carattere per carattere."""
    casi = ex["casi"]
    if ex["carta"]:
        if sol.endswith(".c") and os.path.exists(sol):
            c = subprocess.run(["gcc", "-std=c89", "-pedantic", "-Wall", "-Wextra", "-Werror", "-fsyntax-only", sol],
                               capture_output=True, text=True)
            if c.returncode:
                print("NON COMPILA:\n" + c.stderr)
                return 3
        print("esercizio su carta: confronta con la soluzione")
        return 0
    with tempfile.TemporaryDirectory() as tmp:
        exe = os.path.join(tmp, "a.out")
        c = subprocess.run(["gcc", "-std=c89", "-pedantic", "-Wall", "-Wextra", "-Werror", "-o", exe, sol, "-lm"],
                           capture_output=True, text=True)
        if c.returncode:
            print("NON COMPILA:\n" + c.stderr)
            return 3
        provati = [k for k in casi if "saltato" not in k]
        for k in casi:
            if "saltato" in k:
                print("SALTATO (forma libera, verifica a mano): " + k["saltato"])
        if not provati:
            print("COMPILA. Nessun caso 'Prova con' leggibile automaticamente: verifica a mano.")
            return 0
        fail = 0
        for i, k in enumerate(provati):
            d = os.path.join(tmp, "caso%d" % i)
            os.mkdir(d)
            for nome, cont in k["fin"].items():
                with open(os.path.join(d, nome), "w", encoding="utf-8", newline="") as f:
                    f.write(cont)
            try:
                r = subprocess.run([exe] + k["args"].split(), input=k["inp"] + "\n", capture_output=True, text=True,
                                   timeout=10, cwd=d)
                got = r.stdout
                if r.returncode < 0 or r.returncode >= 124:
                    got += "<USCITA ANOMALA %d>" % r.returncode
            except subprocess.TimeoutExpired:
                got = "<TIMEOUT>"
            msg = []
            if got.rstrip("\n") != k["out"].rstrip("\n"):
                msg.append("uscita: atteso %r, ottenuto %r" % (k["out"], got))
            for nome, cont in k["fout"].items():
                p = os.path.join(d, nome)
                real = None
                if os.path.exists(p):
                    with open(p, encoding="utf-8", newline="") as fh:
                        real = fh.read()
                if real != cont:
                    msg.append("file %s: atteso %r, ottenuto %r" % (nome, cont, real))
            fail += bool(msg)
            print(("OK      " if not msg else "FALLITO ") + repr(k["inp"]) + (" " + repr(k["fin"]) if k["fin"] else ""))
            for m in msg:
                print("   " + m)
        return 1 if fail else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
