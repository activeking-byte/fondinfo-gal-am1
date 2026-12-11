/* Figure della tappa 3 (funzioni e grafici). Usa grafico(), figura(), barraScelta(), cursore(). */
const clampSnap_03 = (v, a, b, p = .05) => Math.max(a, Math.min(b, Math.round(v / p) * p));
const sgnTxt_03 = v => (v < 0 ? '−' : '') + num(Math.abs(v));

/* catalogo delle funzioni elementari */
VIZ.elementari_03 = el => {
  const PI = Math.PI;
  const S = [
    { n: 'x²', f: x => x * x, x: [-3, 3], y: [-1, 6], dom: 'ℝ', im: '[0, +∞)', nota: 'pari; crescente su [0, +∞), decrescente su (−∞, 0]' },
    { n: 'x³', f: x => x ** 3, x: [-2.5, 2.5], y: [-8, 8], dom: 'ℝ', im: 'ℝ', nota: 'dispari; strettamente crescente; biunivoca' },
    { n: '√x', f: x => x >= 0 ? Math.sqrt(x) : NaN, x: [-1, 6], y: [-1, 3], dom: '[0, +∞)', im: '[0, +∞)', nota: 'strettamente crescente' },
    { n: '1/x', f: x => 1 / x, x: [-4, 4], y: [-4, 4], dom: 'ℝ∖{0}', im: 'ℝ∖{0}', nota: 'dispari; decrescente su (−∞,0) e su (0,+∞) separatamente' },
    { n: '|x|', f: Math.abs, x: [-4, 4], y: [-1, 4], dom: 'ℝ', im: '[0, +∞)', nota: 'pari' },
    { n: 'eˣ', f: Math.exp, x: [-3, 3], y: [-1, 6], dom: 'ℝ', im: '(0, +∞)', nota: 'strettamente crescente, sempre positiva' },
    { n: 'log x', f: x => x > 0 ? Math.log(x) : NaN, x: [-1, 6], y: [-4, 3], dom: '(0, +∞)', im: 'ℝ', nota: 'strettamente crescente; inversa di eˣ' },
    { n: 'sin x', f: Math.sin, x: [-7, 7], y: [-2, 2], dom: 'ℝ', im: '[−1, 1]', nota: 'dispari; periodica di periodo 2π' },
    { n: 'cos x', f: Math.cos, x: [-7, 7], y: [-2, 2], dom: 'ℝ', im: '[−1, 1]', nota: 'pari; periodica di periodo 2π' },
    { n: 'tan x', f: x => { const c = Math.cos(x); return Math.abs(c) < 1e-3 ? NaN : Math.tan(x); }, x: [-4.5, 4.5], y: [-4, 4], dom: 'ℝ∖{π/2 + kπ}', im: 'ℝ', nota: 'dispari; periodica di periodo π' },
    { n: 'arctan x', f: Math.atan, x: [-6, 6], y: [-2, 2], dom: 'ℝ', im: '(−π/2, π/2)', nota: 'dispari; strettamente crescente' },
    { n: 'arcsin x', f: x => Math.abs(x) <= 1 ? Math.asin(x) : NaN, x: [-2, 2], y: [-2, 2], dom: '[−1, 1]', im: '[−π/2, π/2]', nota: 'dispari; strettamente crescente' },
    { n: 'sinh x', f: Math.sinh, x: [-3, 3], y: [-6, 6], dom: 'ℝ', im: 'ℝ', nota: 'dispari; strettamente crescente' },
    { n: 'cosh x', f: Math.cosh, x: [-3, 3], y: [-1, 8], dom: 'ℝ', im: '[1, +∞)', nota: 'pari; minimo 1 in x = 0' },
    { n: 'tanh x', f: Math.tanh, x: [-4, 4], y: [-2, 2], dom: 'ℝ', im: '(−1, 1)', nota: 'dispari; strettamente crescente' },
  ];
  let k = 0, x0 = 1;
  const barra = barraScelta(el, S.map(s => s.n), '', i => { k = i; x0 = Math.min(1, S[i].x[1] - .5); F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k];
    G.curva(s.f, 'c1', s.x, 600);
    const y = s.f(x0);
    if (isFinite(y)) G.punto(x0, y, 'c2', null, 5);
    G.out.innerHTML = `<b>${s.n}</b>: dominio ${s.dom}, immagine ${s.im}.<br>${s.nota}. ` + (isFinite(y) ? `Per x = ${num(x0)}: f(x) = ${num(y)}.` : `x = ${num(x0)} <b class="no">non è nel dominio</b>.`);
  }, G => G.presa('c2', () => [x0, 0], x => { x0 = clampSnap_03(x, S[k].x[0] + .1, S[k].x[1] - .1); F.disegna(); }));
  F.costruisci();
};

/* trasformazioni g(x) = a f(b(x−h)) + k */
VIZ.trasforma_03 = el => {
  const S = [
    { n: 'x²', f: x => x * x }, { n: '|x|', f: Math.abs }, { n: 'sin x', f: Math.sin }, { n: 'eˣ', f: Math.exp }, { n: '√x', f: x => x >= 0 ? Math.sqrt(x) : NaN },
  ];
  let k = 0, a = 1, b = 1, h = 0, c = 0;
  const barra = barraScelta(el, S.map(s => s.n), 'f = ', i => { k = i; F.disegna(); });
  const F = figura(el, barra, () => ({ x: [-6, 6], y: [-6, 6], W: 300, H: 290, passoX: 2, passoY: 2 }), G => {
    const f = S[k].f;
    G.curva(f, 'cv-b', [-6, 6], 500);
    G.curva(x => a * f(b * (x - h)) + c, 'c1', [-6, 6], 600);
    G.punto(h, a * f(0) + c, 'c2', null, 4);
    const parti = [];
    if (h) parti.push(`traslata di ${sgnTxt_03(h)} in orizzontale`);
    if (c) parti.push(`traslata di ${sgnTxt_03(c)} in verticale`);
    if (Math.abs(a) !== 1) parti.push(`dilatata di ${num(Math.abs(a))} in verticale`);
    if (a < 0) parti.push('ribaltata rispetto all\'asse x');
    if (Math.abs(b) !== 1) parti.push(`dilatata di 1/${num(Math.abs(b))} in orizzontale`);
    if (b < 0) parti.push('ribaltata rispetto all\'asse y');
    G.out.innerHTML = `g(x) = <b>${num(a)}·f(${num(b)}·(x − ${num(h)})) + ${num(c)}</b><br>` + (parti.length ? 'Da f (verde chiaro) a g: il grafico è ' + parti.join(', ').replace(/traslata/g,'traslato').replace(/dilatata/g,'dilatato').replace(/ribaltata/g,'ribaltato') + '.' : 'g coincide con f.');
  }, G => G.presa('c2', () => [h, a * S[k].f(0) + c], (x, y) => { h = clampSnap_03(x, -5, 5, .25); c = clampSnap_03(y - a * (S[k].f(0) || 0), -5, 5, .25); F.disegna(); }));
  F.costruisci();
  const ins = [['a', -3, 3, 1, v => { a = v; }], ['b', -3, 3, 1, v => { b = v; }], ['h', -5, 5, 0, v => { h = v; }], ['k', -5, 5, 0, v => { c = v; }]]
    .map(([n, lo, hi, v0, set]) => cursore(el, n, lo, hi, .25, v0, v => { set(v); F.disegna(); }));
  const base = F.disegna;
  F.disegna = () => { base(); [a, b, h, c].forEach((v, i) => { ins[i].value = v; ins[i].nextElementSibling.textContent = num(v); }); };
};

/* −f, f(−x), |f|, f(|x|) per una funzione fissata */
VIZ.riflessioni_03 = el => {
  const f = x => x * x * x / 3 - x;
  const S = [
    { n: 'f(x)', g: f, t: 'il grafico di partenza.' },
    { n: '−f(x)', g: x => -f(x), t: 'ribaltato rispetto all\'asse x (cambia il segno dei valori).' },
    { n: 'f(−x)', g: x => f(-x), t: 'ribaltato rispetto all\'asse y (qui coincide con −f, perché f è dispari).' },
    { n: '|f(x)|', g: x => Math.abs(f(x)), t: 'la parte sotto l\'asse x è ribaltata verso l\'alto.' },
    { n: 'f(|x|)', g: x => f(Math.abs(x)), t: 'si tiene la parte con x ≥ 0 e la si riflette rispetto all\'asse y: il risultato è pari.' },
  ];
  let k = 3, x0 = -1.5;
  const barra = barraScelta(el, S.map(s => s.n), '', i => { k = i; F.disegna(); });
  barra.children[0].classList.remove('sel'); barra.children[3].classList.add('sel');
  const F = figura(el, barra, () => ({ x: [-3, 3], y: [-3, 3], W: 300, H: 290, passoX: 1, passoY: 1 }), G => {
    if (k) G.curva(f, 'cv-b', [-3, 3], 500);
    G.curva(S[k].g, 'c1', [-3, 3], 500);
    G.punto(x0, S[k].g(x0), 'c2', null, 5);
    G.out.innerHTML = `<b>${S[k].n}</b> è ${S[k].t}<br>x = ${num(x0)}: f(x) = ${num(f(x0))}, ${S[k].n} = ${num(S[k].g(x0))}.`;
  }, G => G.presa('c2', () => [x0, 0], x => { x0 = clampSnap_03(x, -2.9, 2.9); F.disegna(); }));
  F.costruisci();
};

/* test della retta orizzontale: iniettiva e suriettiva */
VIZ.iniettiva_03 = el => {
  const S = [
    { n: 'x²', f: x => x * x, x: [-3, 3], y: [-2, 6], inj: 'non iniettiva', sur: 'immagine [0, +∞): non suriettiva su ℝ' },
    { n: 'x³', f: x => x ** 3, x: [-2.5, 2.5], y: [-8, 8], inj: 'iniettiva', sur: 'immagine ℝ: suriettiva (biunivoca)' },
    { n: 'eˣ', f: Math.exp, x: [-3, 3], y: [-2, 6], inj: 'iniettiva', sur: 'immagine (0, +∞): non suriettiva su ℝ' },
    { n: 'x³−3x', f: x => x ** 3 - 3 * x, x: [-3, 3], y: [-6, 6], inj: 'non iniettiva', sur: 'immagine ℝ: suriettiva' },
    { n: 'sin x', f: Math.sin, x: [-7, 7], y: [-2, 2], inj: 'non iniettiva', sur: 'immagine [−1, 1]: non suriettiva su ℝ' },
  ];
  let k = 0, c = 1;
  const barra = barraScelta(el, S.map(s => s.n), 'f = ', i => { k = i; c = 1; F.costruisci(); });
  const F = figura(el, barra, () => ({ x: S[k].x, y: S[k].y }), G => {
    const s = S[k]; G.curva(s.f, 'c1', s.x, 700); G.orizz(c, 'lim');
    let cnt = 0; const N = 4000, [xa, xb] = s.x;
    let prev = s.f(xa) - c;
    for (let i = 1; i <= N; i++) { const v = s.f(xa + (xb - xa) * i / N) - c; if (prev === 0 || prev * v < 0) { cnt++; const x = xa + (xb - xa) * (i - .5) / N; G.punto(x, c, 'cp', null, 4); } prev = v; }
    G.out.innerHTML = `La retta y = ${num(c)} incontra il grafico in <b>${cnt}</b> punt${cnt === 1 ? 'o' : 'i'} (nella finestra).<br>f = ${s.n}: <b>${s.inj}</b>; ${s.sur}.`;
  }, G => G.presa('c2', () => [S[k].x[1] - .3, c], (x, y) => { c = clampSnap_03(y, S[k].y[0] + .1, S[k].y[1] - .1, .1); F.disegna(); }));
  F.costruisci();
};

/* grafico della funzione inversa: simmetria rispetto a y = x */
VIZ.inversa_03 = el => {
  const S = [
    { n: 'eˣ e log x', f: Math.exp, g: x => x > 0 ? Math.log(x) : NaN, df: [-3, 3], dg: [0.001, 3], t0: 0.5 },
    { n: 'x³ e ∛x', f: x => x ** 3, g: Math.cbrt, df: [-1.44, 1.44], dg: [-3, 3], t0: 1 },
    { n: 'x² (x≥0) e √x', f: x => x * x, g: x => x >= 0 ? Math.sqrt(x) : NaN, df: [0, 1.73], dg: [0, 3], t0: 1.2 },
    { n: 'sin x e arcsin x', f: Math.sin, g: x => Math.abs(x) <= 1 ? Math.asin(x) : NaN, df: [-Math.PI / 2, Math.PI / 2], dg: [-1, 1], t0: .8 },
  ];
  let k = 0, t = S[0].t0;
  const barra = barraScelta(el, S.map(s => s.n), '', i => { k = i; t = S[i].t0; F.disegna(); });
  const F = figura(el, barra, () => ({ x: [-3, 3], y: [-3, 3], W: 300, H: 290, passoX: 1, passoY: 1 }), G => {
    const s = S[k];
    G.linea([-3, -3], [3, 3], 'taglio');
    G.curva(s.f, 'c1', s.df, 400); G.curva(s.g, 'c2', s.dg, 400);
    const y = s.f(t);
    G.linea([t, y], [y, t], 'cv-b');
    G.punto(y, t, 'c2', null, 5);
    G.out.innerHTML = `Il punto (${num(t)} ; ${num(y)}) sta sul grafico di f (blu); il suo simmetrico rispetto a y = x, (${num(y)} ; ${num(t)}), sta sul grafico dell'inversa (giallo). Quindi f⁻¹(${num(y)}) = ${num(t)}.`;
  }, G => G.presa('c1', () => [t, S[k].f(t)], x => { t = clampSnap_03(x, S[k].df[0], S[k].df[1], .05); F.disegna(); }));
  F.costruisci();
};

/* funzione composta e suo dominio */
VIZ.composta_03 = el => {
  const S = [
    { n: 'f = √x, g = x²−1', f: x => x >= 0 ? Math.sqrt(x) : NaN, g: x => x * x - 1, t: 'Dominio di f∘g: |x| ≥ 1, perché serve g(x) ≥ 0.' },
    { n: 'f = 1/x, g = x−1', f: x => x !== 0 ? 1 / x : NaN, g: x => x - 1, t: 'Dominio di f∘g: x ≠ 1, perché serve g(x) ≠ 0.' },
    { n: 'f = log x, g = 2−x', f: x => x > 0 ? Math.log(x) : NaN, g: x => 2 - x, t: 'Dominio di f∘g: x < 2, perché serve g(x) > 0.' },
  ];
  let k = 0, x0 = 2;
  const barra = barraScelta(el, S.map(s => s.n), '', i => { k = i; x0 = 2; F.disegna(); });
  const F = figura(el, barra, () => ({ x: [-4, 4], y: [-3, 5], passoX: 1, passoY: 1 }), G => {
    const s = S[k];
    G.curva(s.g, 'c2', [-4, 4], 400); G.curva(x => s.f(s.g(x)), 'c1', [-4, 4], 800);
    const gv = s.g(x0), fv = s.f(gv);
    G.punto(x0, gv, 'c2', null, 4); if (isFinite(fv)) G.punto(x0, fv, 'c1', null, 5);
    G.out.innerHTML = `x = ${num(x0)} → g(x) = ${num(gv)} → ` + (isFinite(fv) ? `f(g(x)) = <b>${num(fv)}</b>.` : '<b class="no">f non è definita in g(x): x non è nel dominio di f∘g</b>.') + `<br>${s.t} (giallo: g, blu: f∘g).`;
  }, G => G.presa('c2', () => [x0, 0], x => { x0 = clampSnap_03(x, -3.9, 3.9); F.disegna(); }));
  F.costruisci();
};

/* pari, dispari: f(−x) contro f(x) */
VIZ.parita_03 = el => {
  const S = [
    { n: 'x²', f: x => x * x, c: 'pari' }, { n: 'x³', f: x => x ** 3, c: 'dispari' }, { n: 'x²+x', f: x => x * x + x, c: 'né pari né dispari' },
    { n: '|x|', f: Math.abs, c: 'pari' }, { n: 'cos x', f: Math.cos, c: 'pari' }, { n: 'sin x', f: Math.sin, c: 'dispari' },
  ];
  let k = 0, x0 = 1.5;
  const barra = barraScelta(el, S.map(s => s.n), '', i => { k = i; F.disegna(); });
  const F = figura(el, barra, () => ({ x: [-4, 4], y: [-4, 4], W: 300, H: 290, passoX: 1, passoY: 1 }), G => {
    const f = S[k].f; G.curva(f, 'c1', [-4, 4], 500);
    G.linea([x0, 0], [x0, f(x0)], 'taglio'); G.linea([-x0, 0], [-x0, f(-x0)], 'taglio');
    G.punto(x0, f(x0), 'c2', null, 5); G.punto(-x0, f(-x0), 'cp', null, 5);
    const a = f(x0), b = f(-x0), uguale = Math.abs(a - b) < 1e-9, opposto = Math.abs(a + b) < 1e-9;
    G.out.innerHTML = `f(${num(x0)}) = ${num(a)}, f(${num(-x0)}) = ${num(b)}: ` + (uguale ? 'uguali (come per una funzione pari)' : opposto ? 'opposti (come per una funzione dispari)' : 'né uguali né opposti') + `.<br><b>f = ${S[k].n} è ${S[k].c}.</b> Pari: grafico simmetrico rispetto all'asse y; dispari: rispetto all'origine.`;
  }, G => G.presa('c2', () => [x0, 0], x => { x0 = clampSnap_03(x, .2, 3.8, .1); F.disegna(); }));
  F.costruisci();
};
