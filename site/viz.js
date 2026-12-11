/* ---------- figure interattive (.viz[data-viz]) ----------
   Le figure si registrano in VIZ; viz(root) inizializza quelle presenti in root. I grafici (viz3.js e viz_NN.js)
   usano grafico(), figura(), barraScelta() e cursore(). */
const SVGNS = 'http://www.w3.org/2000/svg';
const VIZ = {};
const num = x => { const r = Math.round(x * 100) / 100; return (Object.is(r, -0) ? 0 : r).toString().replace('.', ','); };

function viz(root) {
  $$('.viz[data-viz]', root).forEach(el => {
    if (el.dataset.pronta || !VIZ[el.dataset.viz]) return;
    el.dataset.pronta = '1'; VIZ[el.dataset.viz](el);
  });
}
