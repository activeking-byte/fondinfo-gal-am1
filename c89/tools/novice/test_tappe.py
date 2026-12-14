"""Test della divisione delle lezioni in tappe (site/build.py).
Uso: python3 -I -m unittest discover -s tools/novice -p 'test_tappe.py'"""
import glob
import importlib.util
import os
import re
import sys
import unittest

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
sys.path.insert(0, os.path.join(ROOT, "tools", "novice"))
_spec = importlib.util.spec_from_file_location("build", os.path.join(ROOT, "site", "build.py"))
build = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(build)
import schemi


def corpo(stem):
    return build.lesson_body(os.path.join(ROOT, "site", "ch", stem + ".html"))[1]


def testo(h):
    return re.sub(r"\s+", " ", re.sub(r"<[^>]*>", " ", h)).split()


class TappeTest(unittest.TestCase):
    def test_lezione_con_traccia(self):
        t = build.split_tappe(corpo("08_array"))
        self.assertEqual(set(t), {"capire", "vedere", "allenarsi"})
        self.assertIn("<!--trace:", t["vedere"])
        self.assertIn("<h2>Verifica", t["vedere"])
        self.assertIn("Gradino 0", t["allenarsi"])
        self.assertIn("IDEA CHIAVE", t["capire"])
        self.assertNotIn("<!--trace:", t["capire"])
        self.assertNotIn("<!--trace:", t["allenarsi"])

    def test_lezione_senza_traccia(self):
        t = build.split_tappe(corpo("01_macchina"))
        self.assertIn("<!--trace:", t["vedere"])  # 01 ha una traccia
        t = build.split_tappe(corpo("20_file"))
        self.assertIn("<h2>Verifica", t["vedere"])
        self.assertNotIn("<!--trace:", "".join(t.values()))
        self.assertIn("Gradino 0", t["allenarsi"])

    def test_sintesi_in_fondo_a_vedere(self):
        t = build.split_tappe(corpo("08_array"))
        self.assertTrue(t["vedere"].rstrip().endswith("</div>"))
        self.assertIn('class="sum"', t["vedere"])
        self.assertNotIn('class="sum"', t["capire"] + t["allenarsi"])

    def test_sintesi_in_capire_se_vedere_vuota(self):
        t = build.split_tappe('<div class="read">x</div>\n<h2>A</h2><p>a</p>\n'
                              '<h2>Esercizi</h2><div class="ex">e</div>\n<div class="sum">s</div>\n')
        self.assertEqual(t["vedere"], "")
        self.assertIn('class="sum"', t["capire"])
        self.assertIn("class=\"ex\"", t["allenarsi"])

    def test_marcatore_esplicito(self):
        t = build.split_tappe('<h2>A</h2><p>a</p>\n<h2>B</h2><!--tappa:2--><p>b</p>\n'
                              '<h2>Verifica</h2><p>v</p>\n<div class="sum">s</div>\n')
        self.assertIn("<h2>B", t["vedere"])
        self.assertNotIn("<h2>B", t["capire"])
        self.assertIn("<h2>A", t["capire"])

    def test_21_senza_allenarsi(self):
        t = build.split_tappe(corpo("21_esame"))
        self.assertEqual(t["allenarsi"], "")
        self.assertNotEqual(t["capire"], "")

    def test_nessun_contenuto_perso(self):
        for f in sorted(glob.glob(os.path.join(ROOT, "site", "ch", "*.html"))):
            b = build.lesson_body(f)[1]
            t = build.split_tappe(b)
            self.assertEqual(sorted(testo(b)), sorted(testo("".join(t.values()))), f)
            self.assertEqual(sorted(re.findall(r"<!--[^>]*-->", b)),
                             sorted(re.findall(r"<!--[^>]*-->", "".join(t.values()))), f)

    def test_gradini_in_details(self):
        w = build.wrap_gradini('<h2>Esercizi</h2>\n<h3 class="step">Gradino 0 · x</h3><p>a</p>\n'
                               '<h3 class="step">Gradino 1</h3><p>b</p>')
        self.assertEqual(w.count('<details class="gr"'), 2)
        self.assertIn("<summary>Gradino 0 · x</summary>", w)
        self.assertEqual(w.count("</details>"), 2)
        self.assertTrue(w.startswith("<h2>Esercizi</h2>"))

    def test_id_esercizi_conservati(self):
        # ogni esercizio della lezione compare in una tappa, con id ex-ID
        for f in sorted(glob.glob(os.path.join(ROOT, "site", "ch", "*.html"))):
            b = build.lesson_body(f)[1]
            ids = re.findall(r'data-id="([^"]+)"', b)
            out = build.emit_tappe(build.split_tappe(b))
            for i in ids:
                self.assertEqual(out.count('id="ex-%s"' % i), 1, (f, i))


class SchemiCosaTest(unittest.TestCase):
    def test_schemi_cosa(self):
        cat = schemi.load(ROOT)
        self.assertEqual(len(cat), 20)
        for sid, s in cat.items():
            cosa = s.get("cosa", "")
            self.assertTrue(cosa.strip(), sid)
            self.assertLessEqual(len(cosa.split()), 10, sid)


if __name__ == "__main__":
    unittest.main()
