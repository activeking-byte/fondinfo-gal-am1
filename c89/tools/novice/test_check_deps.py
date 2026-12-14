"""Test di check_deps. Uso: python3 -I -m unittest discover -s tools/novice -p 'test_*.py'"""
import json
import os
import sys
import tempfile
import types
import unittest
from unittest import mock

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_deps


def scrivi(root, rel, testo):
    p = os.path.join(root, rel)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        f.write(testo)


def ex(i, usa="", schemi="", codice=""):
    det = "<details><summary>S</summary><!--code:%s--></details>" % codice if codice else ""
    return ('<div class="ex" data-id="%s" data-g="1" data-usa="%s" data-schemi="%s">'
            '<div class="et"><span>x</span>T</div>%s</div>\n' % (i, usa, schemi, det))


def progetto(root, esercizi_08="", esercizi_05="", snippet=None, palestra=None):
    scrivi(root, "site/ch/05_cicli.html", esercizi_05)
    scrivi(root, "site/ch/08_array.html", esercizi_08)
    for les in ("05_cicli", "08_array"):
        scrivi(root, "tools/novice/build/prose/%s.txt" % les, "Niente di spiegato qui.")
    scrivi(root, "tools/novice/build/used.json", json.dumps([]))
    for nome, testo in (palestra or {}).items():
        scrivi(root, "site/palestra/%s.html" % nome, testo)
    if snippet is not None:
        scrivi(root, "code/ex/s.c", "/*@snip main*/\n%s\n/*@end*/\n" % snippet)


class DipendenzeTest(unittest.TestCase):
    def prob(self, **kw):
        with tempfile.TemporaryDirectory() as root:
            progetto(root, **kw)
            return check_deps.problemi(root)

    def test_pulito(self):
        self.assertEqual(self.prob(esercizi_08=ex("08.1.1") + ex("08.2.1", usa="08.1.1")), [])

    def test_usa_successivo(self):
        p = self.prob(esercizi_08=ex("08.1.1", usa="08.3.1") + ex("08.3.1"))
        self.assertEqual(len(p), 1)
        self.assertIn("08.1.1", p[0])
        self.assertIn("successivo", p[0])

    def test_usa_inesistente(self):
        p = self.prob(esercizi_08=ex("08.1.1", usa="08.9.9"))
        self.assertEqual(len(p), 1)
        self.assertIn("inesistente", p[0])

    def test_id_duplicato(self):
        p = self.prob(esercizi_08=ex("08.1.1") + ex("08.1.1"))
        self.assertTrue(any("duplicato" in r and r.startswith("08.1.1") for r in p))

    def test_schema_senza_catalogo(self):
        p = self.prob(esercizi_08=ex("08.1.1", schemi="massimo"))
        self.assertTrue(any("massimo" in r and "inesistente" in r for r in p))

    def test_soluzione_con_sintassi_non_spiegata(self):
        p = self.prob(esercizi_05=ex("05.1.1", codice="ex/s.c#main"),
                      snippet="int main(void) { int i = 3; i--; return 0; }")
        self.assertTrue(any(r.startswith("05.1.1") and "op:--" in r and "05_cicli" in r for r in p), p)

    def test_snippet_mancante(self):
        p = self.prob(esercizi_05=ex("05.1.1", codice="ex/s.c#nonc"), snippet="int x;")
        self.assertTrue(any("nonc" in r for r in p))

    def test_esercizio_senza_codice_tollerato(self):
        self.assertEqual(self.prob(esercizi_05=ex("05.1.1")), [])


def pal(i="P.001", g="1", lez="05", codice="ex/s.c#main", ind1=True, ind2=True, sol=True, prova=True):
    """Esercizio della palestra: testo, Prova con, ind1, ind2, details.sol."""
    return ('<div class="ex" data-id="%s" data-g="%s" data-lez="%s" data-schemi="" data-usa="">'
            '<div class="et"><span>%s</span>Titolo</div><p>Testo.</p>%s%s%s%s</div>\n' % (
                i, g, lez, i,
                '<div class="prova"><b>Prova con</b>\n<div><code>1</code> → <code>2</code></div>\n</div>' if prova else "",
                '<div class="ind1">Indizio uno.</div>' if ind1 else "",
                '<div class="ind2">Indizio due.</div>' if ind2 else "",
                '<details class="sol"><summary>Soluzione</summary><p>x</p><!--code:%s--></details>' % codice if sol else ""))


class PalestraTest(unittest.TestCase):
    SORGENTE = "int main(void) { int i = 3; i--; return 0; }"

    def prob(self, palestra, **kw):
        with tempfile.TemporaryDirectory() as root:
            progetto(root, palestra=palestra, snippet=kw.pop("snippet", "/* niente */"), **kw)
            return check_deps.problemi(root)

    def test_esercizio_valido(self):
        self.assertEqual(self.prob({"001_x": pal()}), [])

    def test_soluzione_gated_sulla_lezione_data_lez(self):
        # `--` e' spiegato solo alla lezione 05 nel dizionario di prova: con data-lez=05 vale la 05
        p = self.prob({"001_x": pal()}, snippet=self.SORGENTE)
        self.assertTrue(any(r.startswith("P.001") and "op:--" in r and "05_cicli" in r for r in p), p)

    def test_soluzione_gated_sulla_lezione_piu_avanzata(self):
        p = self.prob({"001_x": pal(lez="05,08")}, snippet=self.SORGENTE)
        self.assertTrue(any(r.startswith("P.001") and "op:--" in r and "08_array" in r for r in p), p)
        self.assertFalse(any("05_cicli" in r for r in p), p)

    def test_lezione_inesistente(self):
        p = self.prob({"001_x": pal(lez="99")})
        self.assertTrue(any("99" in r and "inesistente" in r for r in p), p)

    def test_lez_mancante(self):
        p = self.prob({"001_x": pal(lez="")})
        self.assertTrue(any("data-lez" in r for r in p), p)

    def test_id_e_difficolta(self):
        p = self.prob({"001_x": pal(i="P.1", g="9")})
        self.assertTrue(any("P.NNN" in r for r in p), p)
        self.assertTrue(any("difficoltà" in r for r in p), p)

    def test_blocchi_mancanti(self):
        p = self.prob({"001_x": pal(ind1=False, ind2=False, sol=False, prova=False)})
        for b in ("ind1", "ind2", "sol", "Prova con"):
            self.assertTrue(any(b in r for r in p), (b, p))


class SchemiTest(unittest.TestCase):
    def prob(self, catalogo, **kw):
        stub = types.ModuleType("schemi")
        stub.load = lambda root: catalogo
        with tempfile.TemporaryDirectory() as root:
            progetto(root, **kw)
            with mock.patch.dict(sys.modules, {"schemi": stub}):
                return check_deps.problemi(root)

    def test_schema_introdotto_dopo(self):
        p = self.prob({"x": {"nome": "X", "lez": "08_array"}}, esercizi_05=ex("05.1.1", schemi="x"))
        self.assertEqual(len(p), 1)
        self.assertTrue(p[0].startswith("05.1.1") and "introdotto" in p[0] and "08" in p[0], p)

    def test_schema_stessa_lezione_o_prima(self):
        cat = {"x": {"nome": "X", "lez": "05_cicli"}}
        self.assertEqual(self.prob(cat, esercizi_05=ex("05.1.1", schemi="x"),
                                   esercizi_08=ex("08.1.1", schemi="x")), [])

    def test_schema_lezione_sconosciuta(self):
        p = self.prob({"x": {"nome": "X", "lez": "99_boh"}}, esercizi_05=ex("05.1.1", schemi="x"))
        self.assertEqual(len(p), 1)
        self.assertIn("sconosciut", p[0])


if __name__ == "__main__":
    unittest.main()
