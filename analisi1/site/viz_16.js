/* ---------- Tappa 16: De l'Hôpital ----------
   rapporti_16: f/g e f'/g' hanno lo stesso limite; controesempio_16: f/g ha limite, f'/g' no. */

VIZ.rapporti_16 = el => {
  const S = [
    { nome: 'sin x / x', r: x => Math.sin(x) / x, d: x => Math.cos(x), l: 1, pt: 0, y: [-.2, 1.6] },
    { nome: '(1−cos x)/x²', r: x => (1 - Math.cos(x)) / (x * x), d: x => Math.sin(x) / (2 * x), l: .5, pt: 0, y: [-.2, 1.2] },
    { nome: '(eˣ−1−x)/x²', r: x => (Math.exp(x) - 1 - x) / (x * x), d: x => (Math.exp(x) - 1) / (2 * x), l: .5, pt: 0, y: [-.2, 1.6] },
    { nome: 'log x / √x (x→+∞)', r: x => Math.log(x) / Math.sqrt(x), d: x => 2 / Math.sqrt(x), l: 0, pt: 1, y: [-.2, 2.2] },
    { nome: 'x(π/2−arctan x) (x→+∞)', r: x => x * (Math.PI / 2 - Math.atan(x)), d: x => x * x / (1 + x * x), l: 1, pt: 1, y: [-.2, 1.4] },
  ];
  let k = 0, t = 1;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; F.costruisci(); });
  const F = figura(el, barra, () => {
    const s = S[k];
    return s.pt ? { x: [0, 5 + 45 * t], y: s.y } : { x: [-t, t], y: s.y };
  }, G => {
    const s = S[k], e = .004;
    G.orizz(s.l, 'lim');
    if (s.pt) {
      const W = 5 + 45 * t;
      G.curva(s.r, 'c1', [1, W], 300); G.curva(s.d, 'c2', [1, W], 300);
      G.out.innerHTML = `Per x → +∞: <b class="c1">f/g</b> e <b class="c2">f′/g′</b> tendono entrambi a <b>${num(s.l)}</b> (retta verde).`;
    } else {
      for (const [a, b] of [[-t, -e], [e, t]]) { G.curva(s.r, 'c1', [a, b], 160); G.curva(s.d, 'c2', [a, b], 160); }
      G.out.innerHTML = `Per x → 0: <b class="c1">f/g</b> (blu) e <b class="c2">f′/g′</b> (giallo) tendono entrambi a <b>${num(s.l)}</b> (retta verde).`;
    }
  });
  F.costruisci();
  cursore(el, 'finestra', .1, 2, .1, t, v => { t = v; F.costruisci(); });
};

VIZ.controesempio_16 = el => {
  const S = [
    { nome: 'x² sin(1/x) / sin x (x→0⁺)', r: x => x * x * Math.sin(1 / x) / Math.sin(x), d: x => (2 * x * Math.sin(1 / x) - Math.cos(1 / x)) / Math.cos(x), y: [-1.6, 1.6], pt: 0,
      txt: 'f/g → 0, ma f′/g′ oscilla tra circa −1 e 1: non ha limite' },
    { nome: '(x+sin x)/x (x→+∞)', r: x => (x + Math.sin(x)) / x, d: x => 1 + Math.cos(x), y: [-.2, 2.4], pt: 1,
      txt: 'f/g → 1, ma f′/g′ = 1 + cos x oscilla tra 0 e 2: non ha limite' },
  ];
  let k = 0, t = 1;
  const barra = barraScelta(el, S.map(s => s.nome), '', i => { k = i; F.costruisci(); });
  const F = figura(el, barra, () => {
    const s = S[k];
    return s.pt ? { x: [0, 5 + 45 * t], y: s.y } : { x: [0, .6 * t], y: s.y, passoX: .1 };
  }, G => {
    const s = S[k];
    if (s.pt) {
      const W = 5 + 45 * t;
      G.orizz(1, 'lim');
      G.curva(s.d, 'c2', [1, W], 1200); G.curva(s.r, 'c1', [1, W], 600);
    } else {
      G.orizz(0, 'lim');
      G.curva(s.d, 'c2', [.002, .6 * t], 3000); G.curva(s.r, 'c1', [.002, .6 * t], 3000);
    }
    G.out.innerHTML = `<b class="c1">f/g</b> (blu), <b class="c2">f′/g′</b> (giallo): ${s.txt}. Il teorema non si applica.`;
  });
  F.costruisci();
  cursore(el, 'finestra', .1, 2, .1, t, v => { t = v; F.costruisci(); });
};
