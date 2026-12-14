/* ---------- controlli comuni alle figure ---------- */

/* cursore numerico sotto la figura */
function cursore(el, nome, min, max, passo, val, cambia) {
  let box = el.querySelector('.viz-cur');
  if (!box) { box = document.createElement('div'); box.className = 'viz-cur'; el.appendChild(box); }
  const l = document.createElement('label');
  l.innerHTML = `<span>${nome}</span><input type="range" min="${min}" max="${max}" step="${passo}" value="${val}"><output>${num(val)}</output>`;
  box.appendChild(l);
  const inp = l.querySelector('input'), out = l.querySelector('output');
  inp.addEventListener('input', () => { out.textContent = num(+inp.value); cambia(+inp.value); });
  return inp;
}
