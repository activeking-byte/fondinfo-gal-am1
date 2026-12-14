"""Funzioni comuni agli script di verifica (SymPy).

Ogni content/calc/<argomento>.py espone calc() -> dict nome -> stringa LaTeX (senza delimitatori).
I valori vanno nella tappa tramite {{argomento.nome}}; le asserzioni controllano i risultati scritti nelle soluzioni.
"""
import sympy as sp


def L(x):
    """LaTeX di un'espressione SymPy."""
    return sp.latex(x)


def dec(x, cifre=3):
    """Decimale con la virgola in LaTeX: 1{,}732."""
    return ('%.*f' % (cifre, float(x))).replace('.', '{,}')
