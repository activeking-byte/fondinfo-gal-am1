"""Test del catalogo degli schemi. Uso: python3 -I -m unittest discover -s tools/novice -p 'test_*.py'"""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_deps
import schemi
from test_check_deps import ex, progetto, scrivi


def scheda(root, sid, lez, nome="N", corpo="<p>x</p>"):
    scrivi(root, "site/schemi/%s.html" % sid,
           '<!--schema {"id":"%s","nome":"%s","lez":"%s"}-->\n%s\n' % (sid, nome, lez, corpo))


class LoadTest(unittest.TestCase):
    def test_carica(self):
        with tempfile.TemporaryDirectory() as root:
            progetto(root)
            scheda(root, "massimo", "05_cicli", nome="Massimo e minimo")
            self.assertEqual(schemi.load(root), {"massimo": {"nome": "Massimo e minimo", "lez": "05_cicli"}})

    def test_lezione_inesistente(self):
        with tempfile.TemporaryDirectory() as root:
            progetto(root)
            scheda(root, "x", "99_boh")
            with self.assertRaises(ValueError) as c:
                schemi.load(root)
            self.assertIn("99_boh", str(c.exception))

    def test_id_diverso_dal_file(self):
        with tempfile.TemporaryDirectory() as root:
            progetto(root)
            scrivi(root, "site/schemi/a.html", '<!--schema {"id":"b","nome":"B","lez":"05_cicli"}-->\n')
            with self.assertRaises(ValueError):
                schemi.load(root)

    def test_senza_meta(self):
        with tempfile.TemporaryDirectory() as root:
            progetto(root)
            scrivi(root, "site/schemi/a.html", "<p>niente</p>\n")
            with self.assertRaises(ValueError):
                schemi.load(root)

    def test_codice(self):
        with tempfile.TemporaryDirectory() as root:
            progetto(root)
            scheda(root, "a", "05_cicli", corpo="<!--code:schemi/a.c#passo|Il passo-->")
            self.assertEqual(schemi.codice(root), {"a": ["schemi/a.c#passo"]})


class CheckDepsTest(unittest.TestCase):
    def test_schema_introdotto_dopo(self):
        with tempfile.TemporaryDirectory() as root:
            progetto(root, esercizi_05=ex("05.1.1", schemi="bin"))
            scrivi(root, "site/ch/09_algarray.html", "")
            scrivi(root, "tools/novice/build/prose/09_algarray.txt", "Niente.")
            scheda(root, "bin", "09_algarray")
            p = check_deps.problemi(root)
            self.assertEqual(len(p), 1, p)
            self.assertTrue(p[0].startswith("05.1.1") and "schema bin introdotto" in p[0] and "09" in p[0], p)

    def test_codice_della_scheda_controllato(self):
        with tempfile.TemporaryDirectory() as root:
            progetto(root)
            scheda(root, "a", "05_cicli", corpo="<!--code:schemi/a.c#passo-->")
            scrivi(root, "code/schemi/a.c", "/*@snip passo*/\ni--;\n/*@end*/\n")
            p = check_deps.problemi(root)
            self.assertTrue(any(r.startswith("schema a:") and "op:--" in r and "05_cicli" in r for r in p), p)

    def test_codice_della_scheda_mancante(self):
        with tempfile.TemporaryDirectory() as root:
            progetto(root)
            scheda(root, "a", "05_cicli", corpo="<!--code:schemi/a.c#boh-->")
            p = check_deps.problemi(root)
            self.assertTrue(any(r.startswith("schema a:") and "boh" in r for r in p), p)


if __name__ == "__main__":
    unittest.main()
