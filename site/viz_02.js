/* Figure della tappa 2 (numeri complessi). Piano di Gauss con grafico(). */
const opzGauss_02 = (r = 3) => ({ x: [-r, r], y: [-r, r], W: 300, H: 290, passoX: 1, passoY: 1 });
const cerchio_02 = (G, cx, cy, r, cls) => {
  const f = s => x => { const d = r * r - (x - cx) * (x - cx); return d >= 0 ? cy + s * Math.sqrt(d) : NaN; };
  G.curva(f(1), cls, [cx - r, cx + r], 300); G.curva(f(-1), cls, [cx - r, cx + r], 300);
};
const arg_02 = (x, y) => Math.atan2(y, x);
const pi_02 = t => { const v = Math.round(t / Math.PI * 100) / 100; return (v === 0 ? '0' : num(v) + 'π'); };
const clamp_02 = (v, r) => Math.max(-r, Math.min(r, Math.round(v * 10) / 10));
const segno_02 = (x, y) => num(x) + (y < 0 ? ' − ' : ' + ') + num(Math.abs(y)) + 'i';

VIZ.gauss_02 = el => {
  let x = -1.5, y = 1, k = 0;
  const barra = barraScelta(el, ['z e z̄', '−z', '1/z'], '', i => { k = i; F.disegna(); });
  const F = figura(el, barra, () => opzGauss_02(3), G => {
    const r = Math.hypot(x, y);
    cerchio_02(G, 0, 0, r, 'lim');
    G.linea([x, 0], [x, y], 'taglio'); G.linea([0, y], [x, y], 'taglio');
    G.linea([0, 0], [x, y], 'cv c1');
    G.punto(x, y, 'c1', 'z', 5);
    const q = k === 0 ? [x, -y] : k === 1 ? [-x, -y] : [x / (r * r), -y / (r * r)];
    const nome = ['z̄', '−z', '1/z'][k];
    if (r > 1e-9) { G.linea([0, 0], q, 'cv cp'); G.punto(q[0], q[1], 'cp', nome, 5); }
    const t = arg_02(x, y);
    G.out.innerHTML = `z = <b class="c1">${segno_02(x, y)}</b>, |z| = ${num(r)}, arg z = <b>${pi_02(t)}</b>.<br>` +
      `${nome} = <b class="no">${segno_02(q[0], q[1])}</b> (modulo ${num(Math.hypot(q[0], q[1]))}).`;
  }, G => G.presa('c2', () => [x, y], (a, b) => { x = clamp_02(a, 2.9); y = clamp_02(b, 2.9); F.disegna(); }));
  F.costruisci();
};

VIZ.prodotto_02 = el => {
  let z = [1, .5], w = [.8, 1];
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  const F = figura(el, barra, () => opzGauss_02(4), G => {
    const p = [z[0] * w[0] - z[1] * w[1], z[0] * w[1] + z[1] * w[0]];
    [[z, 'c1', 'z'], [w, 'c2', 'w'], [p, 'cp', 'zw']].forEach(([v, c, n]) => { G.linea([0, 0], v, 'cv ' + c); G.punto(v[0], v[1], c, n, 5); });
    const d = v => Math.round(arg_02(v[0], v[1]) * 180 / Math.PI);
    G.out.innerHTML = `|z| = ${num(Math.hypot(...z))}, |w| = ${num(Math.hypot(...w))}: |zw| = <b>${num(Math.hypot(...p))}</b>.<br>arg z = ${d(z)}°, arg w = ${d(w)}°: arg zw = <b>${d(p)}°</b> (somma ${d(z) + d(w)}°, a meno di 360°).`;
  }, G => {
    G.presa('c1', () => z, (a, b) => { z = [clamp_02(a, 2), clamp_02(b, 2)]; F.disegna(); });
    G.presa('c2', () => w, (a, b) => { w = [clamp_02(a, 2), clamp_02(b, 2)]; F.disegna(); });
  });
  F.costruisci();
};

VIZ.potenze_02 = el => {
  let z = [.9, .6];
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  const F = figura(el, barra, () => opzGauss_02(3), G => {
    const r = Math.hypot(...z), t = arg_02(...z);
    cerchio_02(G, 0, 0, 1, 'lim');
    let prev = [1, 0]; G.punto(1, 0, 'ok', '1', 3.5);
    for (let k = 1; k <= 8; k++) {
      const p = [Math.pow(r, k) * Math.cos(k * t), Math.pow(r, k) * Math.sin(k * t)];
      G.linea(prev, p, 'taglio'); G.punto(p[0], p[1], k === 1 ? 'c1' : 'cp', 'z' + (k > 1 ? k : ''), k === 1 ? 5 : 4); prev = p;
    }
    G.out.innerHTML = `|z| = ${num(r)}: ` + (Math.abs(r - 1) < .05 ? 'le potenze restano sulla circonferenza.' : r > 1 ? 'le potenze si allontanano a spirale.' : 'le potenze si avvicinano all\'origine.') + `<br>arg z = ${pi_02(t)}: ogni potenza ruota di questo angolo.`;
  }, G => G.presa('c2', () => z, (a, b) => { z = [clamp_02(a, 2.5), clamp_02(b, 2.5)]; F.disegna(); }));
  F.costruisci();
};

VIZ.radici_02 = el => {
  let w = [-1, 1], n = 3;
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  const F = figura(el, barra, () => opzGauss_02(3), G => {
    const rho = Math.hypot(...w), th = arg_02(...w), r = Math.pow(rho, 1 / n);
    cerchio_02(G, 0, 0, r, 'lim');
    const P = [];
    for (let k = 0; k < n; k++) { const a = (th + 2 * Math.PI * k) / n; P.push([r * Math.cos(a), r * Math.sin(a)]); }
    for (let k = 0; k < n; k++) G.linea(P[k], P[(k + 1) % n], 'cv c1');
    P.forEach((p, k) => G.punto(p[0], p[1], k === 0 ? 'ok' : 'c1', 'w' + k, 5));
    G.punto(w[0], w[1], 'c2', 'w', 4);
    G.out.innerHTML = `w = ${segno_02(...w)} = ${num(rho)}·e<sup>i·${pi_02(th)}</sup>. Radici ${n}-esime: modulo <b>${num(r)}</b>, w₀ ha argomento <b>${pi_02(th / n)}</b>, passo ${pi_02(2 * Math.PI / n)}.`;
  }, G => G.presa('c2', () => w, (a, b) => { const x = clamp_02(a, 2.9), y = clamp_02(b, 2.9); if (Math.hypot(x, y) > .1) { w = [x, y]; F.disegna(); } }));
  cursore(el, 'n', 2, 8, 1, n, v => { n = v; F.disegna(); });
  F.costruisci();
};

VIZ.luoghi_02 = el => {
  let modo = 0, c = [.5, .5], r = 1.5, a = [-1.5, .5], b = [1.5, -1];
  const barra = barraScelta(el, ['|z−c| = r', '|z−a| = |z−b|'], '', i => { modo = i; F.disegna(); });
  const F = figura(el, barra, () => opzGauss_02(3), G => {
    if (modo === 0) {
      cerchio_02(G, c[0], c[1], r, 'c1'); G.punto(c[0], c[1], 'c2', 'c', 4);
      G.out.innerHTML = `|z − c| = ${num(r)} con c = ${segno_02(...c)}: circonferenza di centro c e raggio r.`;
    } else {
      const m = [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2], d = [b[0] - a[0], b[1] - a[1]], l = Math.hypot(...d) || 1, nn = [-d[1] / l, d[0] / l];
      G.linea(a, b, 'taglio'); G.linea([m[0] - 8 * nn[0], m[1] - 8 * nn[1]], [m[0] + 8 * nn[0], m[1] + 8 * nn[1]], 'cv c1');
      G.punto(a[0], a[1], 'c2', 'a', 4); G.punto(b[0], b[1], 'cp', 'b', 4); G.punto(m[0], m[1], 'ok', null, 3);
      G.out.innerHTML = `I punti equidistanti da a e da b formano la retta perpendicolare ad ab nel punto medio ${segno_02(...m)}.`;
    }
  }, G => {
    G.presa('c2', () => modo === 0 ? c : [-99, 0], (x, y) => { c = [clamp_02(x, 2), clamp_02(y, 2)]; F.disegna(); });
    G.presa('cp', () => modo === 0 ? [c[0] + r, c[1]] : [-99, 0], x => { r = Math.max(.3, Math.min(3, Math.round((x - c[0]) * 10) / 10)); F.disegna(); });
    G.presa('c2', () => modo === 1 ? a : [-99, 0], (x, y) => { a = [clamp_02(x, 2.8), clamp_02(y, 2.8)]; F.disegna(); });
    G.presa('cp', () => modo === 1 ? b : [-99, 0], (x, y) => { b = [clamp_02(x, 2.8), clamp_02(y, 2.8)]; F.disegna(); });
  });
  F.costruisci();
};
