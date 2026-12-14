"""Test di ctok.features. Uso: python3 -I -m unittest discover -s tools/novice -p 'test_*.py'"""
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ctok import features


class FeaturesTest(unittest.TestCase):
    def test_for_e_operatori(self):
        f = features("for (i = n; i >= 0; i--) x = a % b;")
        for k in ("kw:for", "op:--", "op:>=", "op:%"):
            self.assertIn(k, f)

    def test_asterisco_nei_quattro_ruoli(self):
        f = features("int *p = &x; y = *p * 2;")
        for k in ("op:*decl", "op:&addr", "op:*deref", "op:*mul"):
            self.assertIn(k, f)

    def test_formati_ed_escape(self):
        f = features('printf("%5.2f %ld\\n", x, n);')
        for k in ("fmt:%f", "fmt:width", "fmt:precision", "fmt:%ld", "esc:\\n"):
            self.assertIn(k, f)

    def test_parentesi_quadra_di_chiusura_non_conta(self):
        self.assertNotIn("op:]", features("a[i] = 0;"))


if __name__ == "__main__":
    unittest.main()
