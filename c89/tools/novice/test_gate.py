"""Test di gate: ricerca dell'esercizio con exmeta e prova dei casi. Uso: python3 -I -m unittest discover -s tools/novice -p 'test_*.py'"""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gate

CH = '<!--meta {"id":"%s","n":%d}-->\n<h2>Teoria</h2>\n<h2>Esercizi</h2>\n%s<div class="sum">x</div>\n'
EX08 = """<h3 class="step">Gradino 2</h3>
<div class="ex" data-id="08.2.1" data-g="2" data-usa="" data-schemi=""><div class="et"><span>2.1</span>Somma</div>
<p>Testo.</p>
<div class="prova"><b>Prova con</b>
<div><code>3↵1 2 3</code> → <code>6</code></div>
</div>
</div>
"""
EX20 = """<div class="ex" data-id="20.0.1" data-g="0" data-usa="" data-schemi=""><div class="et"><span>0.1</span>Scrivi</div>
<div class="prova"><b>Prova con</b>
<div><code>42</code> → <code>scritto numero.txt; numero.txt: 42↵</code></div>
<div><code>7</code> (numero.txt contiene già <code>123↵</code>) → <code>scritto numero.txt; numero.txt: 7↵</code></div>
</div>
</div>
<div class="ex" data-id="20.0.2" data-g="0" data-usa="" data-schemi=""><div class="et"><span>0.2</span>Leggi</div>
<div class="prova"><b>Prova con</b>
<div><code>numero.txt: 42↵</code> → <code>84</code></div>
<div><code>numero.txt assente</code> → <code>mancano</code></div>
</div>
</div>
"""
PAL = """<div class="ex" data-id="P.001" data-g="0" data-lez="02,08" data-schemi="" data-usa=""><div class="et"><span>P.001</span>Copia</div>
<div class="prova"><b>Prova con</b>
<div><code>—</code> (<code>a.txt</code>: <code>x↵</code>) → <code>ok</code> (<code>b.txt</code>: <code>x↵</code>)</div>
<div><code>5</code> (<code>argv</code>: <code>uno due</code>) → <code>5 2</code></div>
</div>
</div>
"""
EXCARTA = """<div class="ex" data-id="01.0.1" data-g="0" data-carta="1" data-usa="" data-schemi=""><div class="et"><span>0.1</span>Scatola</div>
<div class="prova"><b>Prova con</b>
<div><code>a = 0</code> → <code>a = 7</code></div>
<div><code>a = 3</code> → <code>a = 7</code></div>
</div>
</div>
"""
S08 = r"""#include <stdio.h>
int main(void) { int n, i, x, s = 0; scanf("%d", &n); for (i = 0; i < n; i++) { scanf("%d", &x); s += x; } printf("%d\n", s); return 0; }
"""
S08_BAD = S08.replace("s += x", "s -= x")
S20 = r"""#include <stdio.h>
int main(void) { FILE *f; int n;
 f = fopen("numero.txt", "r");
 if (f == NULL) { printf("mancano\n"); return 0; }
 fscanf(f, "%d", &n); printf("%d\n", 2 * n); fclose(f); return 0; }
"""
S20_W = r"""#include <stdio.h>
int main(void) { FILE *f; int n; scanf("%d", &n);
 f = fopen("numero.txt", "w"); fprintf(f, "%d\n", n); fclose(f);
 printf("scritto numero.txt\n"); return 0; }
"""
SPAL = r"""#include <stdio.h>
int main(int argc, char **argv) { FILE *a, *b; int c; (void)argv;
 if (argc == 3) { printf("5 %d\n", argc - 1); return 0; }
 a = fopen("a.txt", "r"); b = fopen("b.txt", "w");
 while ((c = fgetc(a)) != EOF) fputc(c, b);
 fclose(a); fclose(b); printf("ok\n"); return 0; }
"""


def scrivi(root, rel, testo):
    p = os.path.join(root, rel)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "w", encoding="utf-8") as f:
        f.write(testo)
    return p


class GateTest(unittest.TestCase):
    def setUp(self):
        self.td = tempfile.TemporaryDirectory()
        self.root = self.td.name
        scrivi(self.root, "site/ch/08_array.html", CH % ("array", 8, ""))
        scrivi(self.root, "site/ex/08_array.html", EX08)
        scrivi(self.root, "site/ch/20_file.html", CH % ("file", 20, EX20))
        scrivi(self.root, "site/palestra/001_copia.html", PAL)
        scrivi(self.root, "site/ch/01_macchina.html", CH % ("macchina", 1, EXCARTA))

    def tearDown(self):
        self.td.cleanup()

    def sol(self, nome, testo):
        return scrivi(self.root, "sol/" + nome, testo)

    def test_trova_esercizio_con_data_attributes(self):
        ex = gate.find(self.root, "08.2.1")
        self.assertEqual(ex["id"], "08.2.1")
        self.assertEqual(gate.lesson_of(self.root, ex), "08_array")

    def test_forma_con_lezione_e_numero(self):
        self.assertEqual(gate.find(self.root, "2.1", "08_array")["id"], "08.2.1")

    def test_sconosciuto(self):
        with self.assertRaises(KeyError):
            gate.find(self.root, "08.9.9")

    def test_lezione_della_palestra_e_il_massimo_di_data_lez(self):
        ex = gate.find(self.root, "P.001")
        self.assertEqual(gate.lesson_of(self.root, ex), "08_array")

    def test_lezione_esercizio_in_ch(self):
        ex = gate.find(self.root, "20.0.1")
        self.assertEqual(gate.lesson_of(self.root, ex), "20_file")

    def test_run_lezione(self):
        ex = gate.find(self.root, "08.2.1")
        self.assertEqual(gate.run_cases(ex, self.sol("a.c", S08)), 0)
        self.assertEqual(gate.run_cases(ex, self.sol("b.c", S08_BAD)), 1)

    def test_run_lezione_20_inline_con_file(self):
        w = gate.find(self.root, "20.0.1")
        self.assertEqual(gate.run_cases(w, self.sol("w.c", S20_W)), 0)
        r = gate.find(self.root, "20.0.2")
        self.assertEqual(gate.run_cases(r, self.sol("r.c", S20)), 0)
        self.assertEqual(gate.run_cases(r, self.sol("w2.c", S20_W)), 1)
        # il programma che scrive non produce il file atteso se scrive altro
        self.assertEqual(gate.run_cases(w, self.sol("w3.c", S20_W.replace('"%d\\n", n', '"%d", n'))), 1)

    def test_run_palestra_con_file_e_argv(self):
        ex = gate.find(self.root, "P.001")
        self.assertEqual(gate.run_cases(ex, self.sol("p.c", SPAL)), 0)
        rotta = SPAL.replace("fputc(c, b)", "fputc(c + 1, b)")
        self.assertEqual(gate.run_cases(ex, self.sol("q.c", rotta)), 1)

    def test_esercizio_su_carta_non_esegue_i_casi(self):
        ex = gate.find(self.root, "01.0.1")
        self.assertTrue(ex["carta"])
        # un programma che non produce "a = 7" non fa fallire: le righe "Prova con" non sono ingresso/uscita
        self.assertEqual(gate.run_cases(ex, self.sol("c1.c", S08)), 0)
        self.assertEqual(gate.run_cases(ex, self.sol("c1.txt", "a = 7\n")), 0)
        self.assertEqual(gate.run_cases(ex, os.path.join(self.root, "non_esiste.txt")), 0)

    def test_esercizio_su_carta_con_c_che_non_compila(self):
        ex = gate.find(self.root, "01.0.1")
        self.assertEqual(gate.run_cases(ex, self.sol("c2.c", "int main(void) { return x; }")), 3)

    def test_esercizio_su_carta_dalla_riga_di_comando_senza_controllo_dei_costrutti(self):
        # la lezione 01 non spiega scanf: su carta il controllo dei costrutti non si applica
        self.assertEqual(gate.main(["--root", self.root, "01.0.1", self.sol("c3.c", S08)]), 0)

    def test_non_compila(self):
        ex = gate.find(self.root, "08.2.1")
        self.assertEqual(gate.run_cases(ex, self.sol("c.c", "int main(void) { return x; }")), 3)


if __name__ == "__main__":
    unittest.main()
