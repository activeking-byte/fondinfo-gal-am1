// Decide dove sta ogni cosa. Non disegna nulla: si prova con Node, senza browser.
// Si guarda solo il passo corrente: lo spazio si riempie man mano, e la scena fa scivolare le cose al loro posto.

export const RIGA = 0.66;            // altezza di una variabile
export const TITOLO = 0.68;
export const BORDO = 0.16;
export const LARGA_PILA = 4.9;
export const LARGA_BLOCCO = 3.4;
const PER_RIGA = 4, PER_RIGA_CHAR = 8; // celle di un array sulla stessa riga
const MAX_RIGHE = 12;
const A_CAPO = 8;
const SPAZIO_X = 1.25, SPAZIO_Y = 1;
export const INIZIO_HEAP = 2.2;

const semplice = v => v.k !== 's' && v.k !== 'a';

/** Un valore diventa righe: {nome, celle:[foglia], da: indice della prima cella (array)}. */
export function righe(nome, v) {
  if (v.k === 's') {
    const r = v.c.flatMap(([n, x]) => righe(nome && n ? `${nome}.${n}` : nome || n, x));
    return r.length ? r : [{ nome, celle: [{ k: 'n', v: '{ }' }] }];
  }
  if (v.k !== 'a') return [{ nome, celle: [v] }];
  const fuori = [];
  if (v.t !== undefined) fuori.push({ nome, celle: [{ k: 'n', v: `"${v.t}"`, i: v.i, d: v.d, testo: 1 }] });
  else if (!v.e.length) return [{ nome, celle: [{ k: 'n', v: '[ ]' }] }];
  if (v.e.every(semplice)) {
    // i puntatori hanno bisogno di una riga ciascuno, per far partire il filo
    const n = v.e[0]?.k === 'p' ? 1 : v.e[0]?.d === 1 ? PER_RIGA_CHAR : PER_RIGA;
    if (v.t !== undefined && v.e.length > 2 * PER_RIGA_CHAR) return fuori;
    for (let i = 0; i < v.e.length; i += n)
      fuori.push({ nome: n === 1 ? `${nome}[${i}]` : i || fuori.length ? `[${i}]` : nome || '[0]', celle: v.e.slice(i, i + n), da: i });
  } else v.e.forEach((x, i) => fuori.push(...righe(`${nome}[${i}]`, x)));
  if (v.n > v.e.length) fuori.push({ nome: '', celle: [{ k: 'n', v: `altri ${v.n - v.e.length} elementi` }] });
  return fuori;
}

export function tagliate(r) {
  if (r.length <= MAX_RIGHE) return r;
  return [...r.slice(0, MAX_RIGHE - 1), { nome: '', celle: [{ k: 'n', v: `altre ${r.length - MAX_RIGHE + 1} righe` }] }];
}

export const righeBlocco = o => tagliate(
  o.v.k === 'b' ? [{ nome: '', celle: [{ k: 'n', v: o.v.x ? 'non inizializzato' : 'tipo non ancora noto', x: 1, nota: 1, i: o.i, d: o.d }] }]
    : semplice(o.v) ? [{ nome: 'valore', celle: [o.v] }] : righe('', o.v));

export const altezza = n => TITOLO + n * RIGA + BORDO;

/** I blocchi indicati da un valore; spenti compresi, perché un filo rosso deve pur arrivare da qualche parte. */
function* indicati(v) {
  if (v.k === 's') for (const [, x] of v.c) yield* indicati(x);
  else if (v.k === 'a') for (const x of v.e) yield* indicati(x);
  else if (v.k === 'p' && v.c?.[0] === 'b') yield +v.c.slice(1);
}

const altoBlocco = o => altezza(righeBlocco(o).length);

/**
 * Dove sta ogni blocco in un passo. Si parte dalle variabili, da main in su, e si seguono i puntatori:
 * una lista si legge da sinistra a destra nell'ordine in cui il programma la percorre.
 * modo: 'vivo', 'perso' (nessuno ci arriva più), 'guscio' (liberato e non più indicato da nessuno)
 */
export function disponiBlocchi(passo, oggetti, aCapo = A_CAPO) {
  const blocchi = new Map(passo.b.map(i => [oggetti[i].id, oggetti[i]]));
  const figli = new Map(), visti = new Set(), radici = [];
  const segui = b => {
    if (visti.has(b) || !blocchi.has(b)) return false;
    visti.add(b);
    const coda = [b];
    for (let i = 0; i < coda.length; i++) {         // in ampiezza: un nodo sta vicino a chi lo indica per primo
      const f = [];
      for (const c of indicati(blocchi.get(coda[i]).v))
        if (!visti.has(c) && blocchi.has(c)) { visti.add(c); f.push(c); coda.push(c); }
      figli.set(coda[i], f);
    }
    return true;
  };
  const contenitori = [...(passo.g >= 0 ? [passo.g] : []), ...passo.p.map(x => x[0])];
  for (const io of contenitori)
    for (const [, , v] of oggetti[io].v)
      for (const b of indicati(v)) if (segui(b)) radici.push(b);
  // quelli senza nessuno che li indichi: prima i vivi, poi i gusci
  const persi = [], gusci = [];
  const puntati = new Set([...blocchi.values()].filter(o => o.s === 1).flatMap(o => [...indicati(o.v)]));
  const soli = [...blocchi.values()].filter(o => !visti.has(o.id) && o.s === 1);
  for (const o of [...soli.filter(o => !puntati.has(o.id)), ...soli]) if (segui(o.id)) persi.push(o.id);
  for (const o of blocchi.values()) if (!visti.has(o.id)) gusci.push(o.id);

  const posti = new Map();
  const metti = (radice, y, modo) => {              // y: base; restituisce la base della fila dopo
    const catena = [radice];
    while (figli.get(catena.at(-1)).length === 1) catena.push(figli.get(catena.at(-1))[0]);
    if (!figli.get(catena.at(-1)).length) {
      // una lista lunga va a capo come il testo, invece di allontanarsi fino a sparire
      const colonne = Math.max(aCapo, Math.ceil(Math.sqrt(catena.length * 1.3))), file = Math.ceil(catena.length / colonne);
      const alto = Math.max(...catena.map(b => altoBlocco(blocchi.get(b))));
      catena.forEach((b, i) => posti.set(b, {
        x: INIZIO_HEAP + i % colonne * (LARGA_BLOCCO + SPAZIO_X),
        y: y + (file - 1 - Math.floor(i / colonne)) * (alto + SPAZIO_Y) + alto, modo,
      }));
      return y + file * (alto + SPAZIO_Y);
    }
    const ordine = [], pila = [[radice, 0]];
    while (pila.length) {
      const [b, col] = pila.pop(), f = figli.get(b);
      ordine.push(b);
      const posto = { x: INIZIO_HEAP + col * (LARGA_BLOCCO + SPAZIO_X), y: 0, modo };
      posti.set(b, posto);
      for (const c of f) pila.push([c, col + 1]);   // l'ultimo campo si visita per primo: resta in basso
      if (!f.length) {
        const alto = altoBlocco(blocchi.get(b));
        posto.y = y + alto;
        y += alto + SPAZIO_Y;
      }
    }
    for (const b of ordine.reverse()) {
      const f = figli.get(b);
      if (f.length) {
        posti.get(b).y = f.reduce((s, c) => s + posti.get(c).y, 0) / f.length;
        y = Math.max(y, posti.get(b).y + SPAZIO_Y);
      }
    }
    return y;
  };
  let y = 0;
  for (const b of radici) y = metti(b, y, 'vivo');
  for (const b of persi) y = metti(b, y + (radici.length ? 0.4 : 0), 'perso');
  // i gusci vanno in fondo, piccoli: raccontano che cosa c'era senza confondere
  gusci.forEach((b, i) => posti.set(b, { x: INIZIO_HEAP + i % 12 * 1.75, y: -1.1 - Math.floor(i / 12) * 1.35, modo: 'guscio' }));
  return posti;                                     // y è il bordo in alto del blocco
}

/** Le funzioni da disegnare in un passo, da main in su. Con molte chiamate quelle in mezzo si saltano. */
export function disponiPila(passo, oggetti, massimo = 11) {
  const tutte = passo.p.map(([io, riga]) => ({ o: oggetti[io], riga }));
  const saltate = Math.max(0, tutte.length - massimo);
  const viste = saltate ? [...tutte.slice(0, 2), { salto: saltate }, ...tutte.slice(2 + saltate)] : tutte;
  const misura = f => {
    f.righe = f.o.v.flatMap(([nome, tipo, v]) => tagliate(righe(nome, v)).map(r => ({ ...r, tipo })));
    f.h = altezza(Math.max(1, f.righe.length));
  };
  let y = 0;
  viste.forEach((f, j) => {
    if (f.salto) f.h = TITOLO; else misura(f);
    y += f.h;
    f.y = y;                                        // bordo in alto
    f.z = Math.min(j, 8) * 0.5;
    f.cima = j === viste.length - 1;
    y += 0.44;
  });
  if (passo.g >= 0) {
    const f = { o: oggetti[passo.g], riga: 0, y: -0.8, z: 0, cima: false };
    misura(f);
    viste.unshift(f);
  }
  return viste;
}
