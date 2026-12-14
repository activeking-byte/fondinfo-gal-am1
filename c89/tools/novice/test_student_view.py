"""Test di student_view: la vista dello studente contiene schemi e palestra, senza soluzioni."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import student_view


def scrivi(root, rel, testo):
    p = os.path.join(root, rel)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        f.write(testo)


class VistaTest(unittest.TestCase):
    def test_schemi_palestra_e_nessuna_soluzione(self):
        with tempfile.TemporaryDirectory() as root, tempfile.TemporaryDirectory() as out:
            for n, nome in ((5, "05_cicli"), (8, "08_array")):
                scrivi(root, "site/ch/%s.html" % nome,
                       '<!--meta {"id":"x","n":%d,"t":"Titolo %d"}-->\n<h2>Teoria</h2>\n<p>Testo %d.</p>\n<div class="sum">x</div>\n' % (n, n, n))
            scrivi(root, "site/schemi/accumulatore.html",
                   '<!--schema {"id": "accumulatore", "nome": "Accumulatore", "lez": "05_cicli"}-->\n'
                   '<div class="read"><div class="key"><b>QUANDO RICONOSCERLO</b>Una somma.</div></div>\n')
            scrivi(root, "site/palestra/001_somma.html",
                   '<div class="ex" data-id="P.001" data-g="0" data-lez="05,08" data-schemi="" data-usa="">'
                   '<div class="et"><span>P.001</span>Somma lenta</div>\n<p>Somma i dati.</p>\n'
                   '<div class="prova"><b>Prova con</b>\n<div><code>1 2</code> → <code>3</code></div>\n</div>\n'
                   '<div class="ind1"><p>Indizio uno.</p></div>\n'
                   '<details class="sol"><summary>Soluzione</summary><p>SEGRETO</p></details>\n</div>\n')
            self.assertEqual(student_view.render(root, out), 2)
            with open(os.path.join(out, "05_cicli.txt"), encoding="utf-8") as f:
                t05 = f.read()
            with open(os.path.join(out, "08_array.txt"), encoding="utf-8") as f:
                t08 = f.read()
            self.assertIn("SCHEDA DELLO SCHEMA: Accumulatore", t05)
            self.assertIn("QUANDO RICONOSCERLO", t05)
            self.assertNotIn("Somma lenta", t05)
            self.assertIn("PALESTRA", t08)
            self.assertIn("Somma lenta", t08)
            self.assertIn("Indizio uno.", t08)
            self.assertIn("`1 2` → `3`", t08)
            self.assertNotIn("SEGRETO", t08)


if __name__ == "__main__":
    unittest.main()
