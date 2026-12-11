/* ---------- tappa 17: problemi da esame. Figura: f(x)=|x|^α sin(1/x) con f(0)=0 ---------- */
VIZ.ssin_17 = el => {
  let al = 1.5;
  const box = document.createElement('div'); el.appendChild(box);
  const barra = document.createElement('div'); barra.className = 'viz-cur'; el.appendChild(barra);
  let G = null;
  const costruisci = () => {
    box.replaceChildren();
    G = grafico(box, { x: [-1, 1], y: [-1, 1], passoX: .5, passoY: .5, W: 340, H: 230 });
    disegna();
  };
  const disegna = () => {
    G.pulisci();
    G.curva(x => Math.pow(Math.abs(x), al), 'cv-b', [-1, 1], 400);
    G.curva(x => -Math.pow(Math.abs(x), al), 'cv-b', [-1, 1], 400);
    G.curva(x => (x === 0 ? 0 : Math.pow(Math.abs(x), al) * Math.sin(1 / x)), 'c1', [-1, 1], 2400);
    G.punto(0, 0, 'cp', null, 3.5);
    const cont = al > 0, der = al > 1, dcont = al > 2;
    const si = t => `<b class="si">${t}</b>`, no = t => `<b class="no">${t}</b>`;
    G.out.innerHTML = `α = <b class="c2">${num(al)}</b>: continua in 0: ${cont ? si('sì') : no('no')} · derivabile in 0: ${der ? si('sì') : no('no')} ·  f′ continua in 0: ${dcont ? si('sì') : no('no')}`;
  };
  cursore(el, 'α', 0.1, 4, .1, al, v => { al = Math.round(v * 10) / 10; disegna(); });
  costruisci();
};
