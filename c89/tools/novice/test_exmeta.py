"""Test di exmeta.load. Uso: python3 -I -m unittest discover -s tools/novice -p 'test_*.py'"""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exmeta

CH = '<!--meta {"id":"array","n":8}-->\n<h2>Teoria</h2>\n<h2>Esercizi</h2>\n<div class="sum">x</div>\n'
EX = """<h2>Esercizi: la scala</h2>
<h3 class="step">Gradino 1 · mattoni</h3>
<div class="ex" data-id="08.1.1" data-g="1" data-usa="" data-schemi=""><div class="et"><span>1.1</span>Stampa al <code>contrario</code></div>
<p>Testo.</p>
<div class="prova"><b>Prova con</b>
<div><code>3↵1 2 3</code> → <code>3 2 1</code></div>
</div>
<details><summary>Soluzione</summary><p>Ragiono.</p><!--code:ex/08_1_1.c#main--></details>
</div>
<h3 class="step">Gradino 2 · combinare</h3>
<div class="ex final" data-id="08.2.1" data-g="2" data-usa="08.1.1" data-schemi="massimo, scansione"><div class="et"><span>2.1</span>Secondo</div>
<p class="uses">Parte da: 1.1</p>
</div>
"""


def scrivi(root, rel, testo):
    p = os.path.join(root, rel)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        f.write(testo)


class LoadTest(unittest.TestCase):
    def test_due_esercizi(self):
        with tempfile.TemporaryDirectory() as root:
            scrivi(root, "site/ch/08_array.html", CH)
            scrivi(root, "site/ex/08_array.html", EX)
            ex = exmeta.load(root)
            self.assertEqual([e["id"] for e in ex], ["08.1.1", "08.2.1"])
            self.assertLess(ex[0]["ordine"], ex[1]["ordine"])
            self.assertEqual(ex[0]["usa"], [])
            self.assertEqual(ex[1]["usa"], ["08.1.1"])
            self.assertEqual(ex[1]["schemi"], ["massimo", "scansione"])
            self.assertEqual(ex[0]["g"], "1")
            self.assertEqual(ex[0]["lez"], ["08"])
            self.assertEqual(ex[0]["titolo"], "Stampa al contrario")
            self.assertEqual(ex[0]["prova"], [("3\n1 2 3", "3 2 1")])
            self.assertEqual(ex[0]["codice"], ["ex/08_1_1.c#main"])
            self.assertEqual(ex[1]["codice"], [])
            self.assertEqual(ex[0]["file"], os.path.join("site", "ex", "08_array.html"))

    def test_scala_dentro_la_lezione_e_ordine_tra_file(self):
        with tempfile.TemporaryDirectory() as root:
            scrivi(root, "site/ch/02b_lab.html",
                   '<div class="ex" data-id="02b.1.1" data-g="1"><div class="et"><span>1.1</span>A</div></div>')
            scrivi(root, "site/ch/08_array.html", CH)
            scrivi(root, "site/ex/08_array.html", EX)
            ex = exmeta.load(root)
            self.assertEqual([e["id"] for e in ex], ["02b.1.1", "08.1.1", "08.2.1"])
            self.assertEqual([e["ordine"] for e in ex], [0, 1, 2])

    def test_palestra_dopo_le_lezioni(self):
        with tempfile.TemporaryDirectory() as root:
            scrivi(root, "site/ch/08_array.html", CH)
            scrivi(root, "site/ex/08_array.html", EX)
            scrivi(root, "site/palestra/001_x.html",
                   '<div class="ex" data-id="P.001" data-g="2" data-lez="05,08"><div class="et">T</div></div>')
            ex = exmeta.load(root)
            self.assertEqual(ex[-1]["id"], "P.001")
            self.assertEqual(ex[-1]["lez"], ["05", "08"])
            self.assertEqual(ex[-1]["ordine"], 2)

    def test_gradino_ripasso(self):
        with tempfile.TemporaryDirectory() as root:
            scrivi(root, "site/ch/08_array.html", CH)
            scrivi(root, "site/ex/08_array.html", EX + '''<h3 class="step">Ripasso</h3>
<div class="ex" data-id="08.R.1" data-g="R" data-usa="08.1.1" data-schemi="massimo"><div class="et"><span>R1</span>Mescolare</div>
<p class="uses">Ti servono: <a href="#array/ex-08.1.1">1.1</a>.</p>
<div class="prova"><b>Prova con</b>
<div><code>1↵5</code> → <code>5</code></div>
</div>
<details><summary>Soluzione</summary><p>x</p><!--code:ex/08_R_1.c#main--></details>
</div>
''')
            ex = exmeta.load(root)
            r = ex[-1]
            self.assertEqual((r["id"], r["g"], r["titolo"]), ("08.R.1", "R", "Mescolare"))
            self.assertEqual(r["usa"], ["08.1.1"])
            self.assertEqual(r["prova"], [("1\n5", "5")])
            self.assertEqual(r["codice"], ["ex/08_R_1.c#main"])

    def test_data_id_mancante_e_errore(self):
        with tempfile.TemporaryDirectory() as root:
            scrivi(root, "site/ch/08_array.html", CH)
            scrivi(root, "site/ex/08_array.html",
                   '<div class="ex"><div class="et"><span>1.1</span>Senza id</div></div>')
            with self.assertRaises(ValueError):
                exmeta.load(root)

    def test_bin_esplicito_non_salta_chi_scrive_il_file(self):
        def es(attr):
            return ('<div class="ex" data-id="P.086" data-g="2" data-lez="20"%s><div class="et"><span>P.086</span>A</div>\n'
                    '<div class="prova"><b>Prova con</b>\n<div><code>4 7 2 0</code> → <code>2 7 4</code></div>\n'
                    '<div><code>0</code> → <code>nessun valore</code></div>\n</div>\n'
                    '<p>Scrive <code>numeri.bin</code> con fwrite.</p></div>') % attr
        with tempfile.TemporaryDirectory() as root:
            scrivi(root, "site/palestra/086_x.html", es(""))
            casi = exmeta.load(root)[0]["casi"]
            self.assertEqual([("saltato" in c) for c in casi], [False, False])
            self.assertEqual(casi[0]["inp"], "4 7 2 0")
            self.assertEqual(casi[0]["out"], "2 7 4")
            scrivi(root, "site/palestra/086_x.html", es(' data-bin="1"'))
            self.assertEqual([("saltato" in c) for c in exmeta.load(root)[0]["casi"]], [True, True])

    def test_carta_e_controllo_senza_codice(self):
        ex = ('<div class="ex" data-id="08.0.1" data-g="0" data-carta="1"><div class="et"><span>0.1</span>A</div></div>\n'
              '<div class="ex" data-id="08.0.2" data-g="0"><div class="et"><span>0.2</span>B</div></div>\n')
        with tempfile.TemporaryDirectory() as root:
            scrivi(root, "site/ch/08_array.html", CH)
            scrivi(root, "site/ex/08_array.html", ex)
            e = exmeta.load(root)
            self.assertEqual([x["carta"] for x in e], [True, False])
            self.assertEqual(exmeta.main(["--root", root]), 1)  # 08.0.2 non ha codice ne' data-carta
            scrivi(root, "site/ex/08_array.html", ex.replace('data-g="0"><div class="et"><span>0.2', 'data-g="0" data-carta="1"><div class="et"><span>0.2'))
            self.assertEqual(exmeta.main(["--root", root]), 0)


if __name__ == "__main__":
    unittest.main()
