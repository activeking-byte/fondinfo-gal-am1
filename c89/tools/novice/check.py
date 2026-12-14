"""Controllore meccanico: per ogni lezione, feature usate nel codice prima di essere spiegate.

Uso: python3 -I check.py [--root PROJECT_DIR] [--report REPORT.md]
Default: root = due livelli sopra lo script, report = tools/novice/build/report_check.md
Legge build/used.json (da extract.py) ed explained_*.json. Classifica ogni uso come:
  MAI      la feature non è spiegata in nessuna lezione
  DOPO     è spiegata solo in una lezione successiva
  PARZIALE è spiegata prima solo in modo parziale
Il codice nella prosa (<code>) è riportato a parte: è rumoroso (comandi di shell, notazioni).
Esce con codice 1 se nel codice (non nella prosa) c'è almeno una voce MAI o DOPO.
"""
import argparse, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dictionary import load, first_explained, build_dir, DEFAULT_ROOT

ap = argparse.ArgumentParser()
ap.add_argument("--root", default=DEFAULT_ROOT)
ap.add_argument("--report", default=None)
ARGS = ap.parse_args()
ROOT = os.path.abspath(ARGS.root)
REPORT = ARGS.report or os.path.join(build_dir(ROOT), "report_check.md")

order, rejected, present = load(ROOT)
used = json.load(open(os.path.join(build_dir(ROOT), "used.json"), encoding="utf-8"))
full, part = first_explained(order)
names = [les for les, _ in order]
idx = {les: i for i, les in enumerate(names)}
NOISE = {"pp:#fine", "pp:#titolo", "op:]"}

rows = []
for L in used:
    les = L["file"][:-5]
    for f, uses in L["used"].items():
        if f in NOISE:
            continue
        fe = full.get(f)
        pe = part.get(f)
        if fe and idx[fe] <= idx[les]:
            continue
        if pe and idx[pe] <= idx[les]:
            status = "PARZIALE"
        elif fe or pe:
            status = "DOPO " + (fe or pe)
        else:
            status = "MAI"
        code_uses = [u for u in uses if not u["kind"].endswith(":prosa")]
        prose_uses = [u for u in uses if u["kind"].endswith(":prosa")]
        rows.append((les, f, status, code_uses, prose_uses))

out = ["# Controllo meccanico: feature usate prima di essere spiegate", ""]
missing = [n for n in names if n not in present]
if missing:
    out += ["**Lezioni senza dizionario (risultati incompleti):** " + ", ".join(missing), ""]
out += ["Citazioni scartate perché non trovate nel testo: %d" % len(rejected), ""]

# riepilogo per feature (prima lezione che la usa nel codice)
out += ["## Riepilogo per feature", "", "| Feature | Primo uso nel codice | Stato | Spiegata in | Esempio |", "|---|---|---|---|---|"]
seen = set()
for les, f, st, cu, pu in rows:
    if not cu or f in seen:
        continue
    seen.add(f)
    u = cu[0]
    where = full.get(f) or part.get(f) or "—"
    out.append("| `%s` | %s (%s, `%s`) | %s | %s | `%s` |" % (f, les, u["kind"], u["src"], st, where, u["text"][:60].replace("|", "\\|")))
out += ["", "## Solo nella prosa (`<code>`), da verificare a mano", "", "| Feature | Lezione | Stato | Testo |", "|---|---|---|---|"]
seenp = set()
for les, f, st, cu, pu in rows:
    if cu or not pu or f in seenp or f in seen:
        continue
    seenp.add(f)
    out.append("| `%s` | %s | %s | `%s` |" % (f, les, st, pu[0]["text"][:60].replace("|", "\\|")))
out += ["", "## Dettaglio per lezione", ""]
for les in names:
    rs = [r for r in rows if r[0] == les and r[3]]
    if not rs:
        continue
    out.append("### " + les)
    for _, f, st, cu, _ in rs:
        srcs = sorted({"%s (%s)" % (u["src"], u["kind"]) for u in cu})
        out.append("- `%s` — %s — %s" % (f, st, "; ".join(srcs[:4]) + (" …" if len(srcs) > 4 else "")))
    out.append("")
os.makedirs(os.path.dirname(os.path.abspath(REPORT)), exist_ok=True)
open(REPORT, "w", encoding="utf-8").write("\n".join(out) + "\n")
gravi = [r for r in rows if r[3] and (r[2] == "MAI" or r[2].startswith("DOPO"))]
print("feature problematiche nel codice:", len(seen), "| solo prosa:", len(seenp), "| citazioni scartate:", len(rejected))
print("voci MAI/DOPO nel codice:", len(gravi), "| rapporto:", REPORT)
sys.exit(1 if gravi else 0)
