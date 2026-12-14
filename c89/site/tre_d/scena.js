// Disegna la memoria in 3D. Ogni funzione, blocco e puntatore è un oggetto che resta in vita tra un passo e l'altro
// e scivola verso il suo nuovo posto: si vede che cosa è cambiato, non solo il risultato.
import * as THREE from 'three';
import { OrbitControls } from './lib/addons/OrbitControls.js';
import {
  disponiBlocchi, disponiPila, righeBlocco, altezza,
  RIGA, TITOLO, BORDO, LARGA_PILA, LARGA_BLOCCO, INIZIO_HEAP,
} from './disposizione.js';

const C = {
  pila: '#8ebcff', heap: '#ffc069', filo: '#eef3ff', rosso: '#ff4658', velo: '#9c97c4',
  spento: '#6f6c96', testo: '#ffffff', nome: '#cfd8fa',
};
const FONT = '"Cascadia Mono", Consolas, monospace', FONT_UI = 'Bahnschrift, "Segoe UI", sans-serif';
const PX = 120;                                  // pixel di scritta per unità di spazio
const ROTTO = new Set(['libero', 'morto', 'casuale']);
const YAW = -0.24, ALTO = 0.16;                  // da dove si guarda la scena, in radianti
const V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z);

// ---- fili: la curva si calcola nella scheda video, così muoverli non costa nulla ----

const VERTICI = `
uniform vec3 a, b, c, d; uniform float raggio; varying float t; varying vec3 n;
vec3 curva(float u) { float w = 1. - u; return w*w*w*a + 3.*w*w*u*b + 3.*w*u*u*c + u*u*u*d; }
void main() {
  t = position.x;
  vec3 p = curva(t), q = curva(min(1., t + .01)) - curva(max(0., t - .01));
  vec3 g = normalize(q + vec3(1e-5, 0., 0.));
  vec3 l = normalize(cross(g, abs(g.z) > .95 ? vec3(0., 1., 0.) : vec3(0., 0., 1.))), m = cross(l, g);
  n = l * position.y + m * position.z;
  gl_Position = projectionMatrix * viewMatrix * vec4(p + n * raggio, 1.);
  n = normalize(normalMatrix * n);
}`;
const FRAMMENTI = `
uniform vec3 colore; uniform float tempo, forza, lungo, alone; varying float t; varying vec3 n;
void main() {
  // una goccia di luce corre dal puntatore verso ciò che indica
  float s = fract(t * lungo / 7. - tempo * .42), goccia = smoothstep(.80, .98, s) * (1. - smoothstep(.98, 1., s));
  if (alone > .5) { gl_FragColor = vec4(colore, pow(max(n.z, 0.), 1.6) * (.16 + .5 * goccia + .3 * forza)); }
  else gl_FragColor = vec4(mix(colore * .82, vec3(1.), goccia * .9), 1.);
  #include <colorspace_fragment>
}`;

function tubo() {
  const g = new THREE.BufferGeometry(), p = [], f = [], N = 48, M = 8;
  for (let i = 0; i <= N; i++) for (let j = 0; j < M; j++) p.push(i / N, Math.cos(j / M * 2 * Math.PI), Math.sin(j / M * 2 * Math.PI));
  for (let i = 0; i < N; i++) for (let j = 0; j < M; j++) {
    const q = i * M + j, r = i * M + (j + 1) % M;
    f.push(q, q + M, r, r, q + M, r + M);
  }
  g.setAttribute('position', new THREE.Float32BufferAttribute(p, 3));
  g.setIndex(f);
  return g;
}

/** Una molla: arriva al bersaglio in fretta, con un piccolo rimbalzo. v: dov'è, m: dove va, u: velocità. */
class Molla {
  constructor(v) { this.v = v.clone(); this.m = v.clone(); this.u = V(); }
  passo(dt, k) {
    const K = 150 * k * k, D = 19 * k;
    for (const i of ['x', 'y', 'z']) {
      this.u[i] += ((this.m[i] - this.v[i]) * K - this.u[i] * D) * dt;
      this.v[i] += this.u[i] * dt;
    }
  }
}

export class Scena {
  /** inPagina: la scena sta dentro un testo che scorre, quindi rotella e dito restano alla pagina. */
  constructor(tela, suggerimento, { inPagina = false } = {}) {
    this.tela = tela;
    this.inPagina = inPagina;
    this.suggerimento = suggerimento;
    this.r = new THREE.WebGLRenderer({ canvas: tela, antialias: true, alpha: true });
    this.r.setPixelRatio(Math.min(devicePixelRatio, 2));
    this.scena = new THREE.Scene();
    this.camera = new THREE.PerspectiveCamera(30, 1, 0.1, 2000);
    this.controlli = new OrbitControls(this.camera, tela);
    this.controlli.enableDamping = true;
    this.controlli.dampingFactor = 0.12;
    this.controlli.zoomToCursor = true;
    if (inPagina) { this.controlli.enableZoom = false; tela.style.touchAction = 'pan-y'; }
    this.controlli.addEventListener('start', () => { this.segue = false; });
    this.scena.add(new THREE.HemisphereLight('#dfe6ff', '#3a2a55', 2.1));
    const luce = new THREE.DirectionalLight('#ffffff', 2.2);
    luce.position.set(-6, 12, 14);
    this.scena.add(luce);

    this.calmo = matchMedia('(prefers-reduced-motion: reduce)').matches;
    this.piatta = false;
    this.segue = true;                           // la vista segue ciò che c'è, finché non la muovi tu
    this.ritmo = 1;
    this.tempo = 0;
    this.cose = new Map();                       // f<id>, g, b<id> -> oggetto
    this.fili = new Map();                       // puntatore -> filo
    this.vista = { c: V(), d: 30, yaw: YAW, alto: ALTO };
    this.meta = { c: V(), d: 30 };
    this.mondo = new THREE.Group();
    this.scena.add(this.mondo);

    this.tubo = tubo();
    this.punta = new THREE.ConeGeometry(0.13, 0.36, 18).rotateX(Math.PI / 2).translate(0, 0, -0.18);
    this.palla = new THREE.SphereGeometry(0.09, 16, 12);
    this.quadro = new THREE.PlaneGeometry(1, 1);
    this.cubo = new THREE.BoxGeometry(1, 1, 1);
    this.lastre = new Map();
    this.materiali = new Map();
    this.scritte = new Map();
    this.giro = 0;

    this.raggio = new THREE.Raycaster();
    tela.addEventListener('pointermove', e => this.sopra(e));
    tela.addEventListener('pointerleave', () => { suggerimento.hidden = true; });
    this.misura();
    this.ora = performance.now();
    this.occhi = [
      new ResizeObserver(() => this.misura()),
      new IntersectionObserver(v => this.r.setAnimationLoop(v.at(-1).isIntersecting ? t => this.fotogramma(t) : null)),
    ];
    for (const o of this.occhi) o.observe(tela.parentElement);
  }

  /** Libera la scheda video. La scena poi non si usa più. */
  chiudi() {
    for (const o of this.occhi) o.disconnect();
    this.r.setAnimationLoop(null);
    this.azzera();
    for (const s of this.scritte.values()) { s.m.map.dispose(); s.m.dispose(); }
    this.controlli.dispose();
    this.r.dispose();
    this.r.forceContextLoss();
  }

  misura() {
    const { clientWidth: w, clientHeight: h } = this.tela.parentElement;
    if (!w || !h) return;
    this.r.setSize(w, h, false);
    this.camera.aspect = w / h;
    this.camera.updateProjectionMatrix();
    const aCapo = this.inPagina && w < h * 1.4 ? 2 : undefined;         // spazio stretto: le liste vanno a capo prima
    if (aCapo !== this.aCapo) { this.aCapo = aCapo; if (this.confini) this.mostra(this.n, this.ritmo); }
    if (this.confini) this.mira(true);
  }

  // ---- un fotogramma ----

  fotogramma(adesso) {
    const dt = Math.min(0.05, Math.max(0, (adesso - this.ora) / 1000));
    this.ora = adesso;
    if (!this.calmo) this.tempo += dt;
    const passi = Math.max(1, Math.ceil(dt / 0.008)), k = this.ritmo;
    for (const [id, o] of this.cose) {
      if (this.calmo) { o.pos.v.copy(o.pos.m); o.scala.v.copy(o.scala.m); }
      else for (let i = 0; i < passi; i++) { o.pos.passo(dt / passi, k); o.scala.passo(dt / passi, k); }
      const s = Math.max(0.001, o.scala.v.x), b = id[0] === 'b' && !this.calmo ? 1 : 0;
      o.g.scale.setScalar(s);
      o.g.position.copy(o.pos.v);
      // i blocchi galleggiano appena: sono sciolti nella memoria, non impilati
      o.g.position.y += b * Math.sin(this.tempo * 1.1 + o.fase) * 0.055;
      o.g.rotation.y = b * Math.sin(this.tempo * 0.8 + o.fase * 2) * 0.022;
      for (const l of o.lampi) {
        l.vita -= dt * 1.7 * Math.max(1, k * 0.8);
        l.m.material.opacity = Math.max(0, l.vita) * 0.75;
        l.m.visible = l.vita > 0;
      }
      if (o.via && s < 0.03) { this.mondo.remove(o.g); this.svuota(o); this.cose.delete(id); }
    }
    for (const [id, f] of this.fili) this.muoviFilo(id, f, dt, passi, k);
    if (this.segue) {
      const e = this.calmo ? 1 : 1 - Math.exp(-dt * 3.2 * Math.max(1, k * 0.7)), q = this.vista;
      q.c.lerp(this.meta.c, e);
      q.d += (this.meta.d - q.d) * e;
      q.yaw += ((this.piatta ? 0 : YAW) - q.yaw) * e;
      q.alto += ((this.piatta ? 0 : ALTO) - q.alto) * e;
      this.controlli.target.copy(q.c);
      this.camera.position.copy(occhio(q.yaw, q.alto)).multiplyScalar(q.d).add(q.c);
      this.camera.lookAt(q.c);
    }
    this.controlli.update();
    this.r.render(this.scena, this.camera);
  }

  // ---- inquadratura ----

  /** Dove mettersi per vedere tutto ciò che c'è adesso, con un po' d'aria intorno. */
  mira(subito) {
    const { x1, x2, y1, y2 } = this.confini, c = V((x1 + x2) / 2, (y1 + y2) / 2, 0.4);
    const o = this.piatta ? occhio(0, 0) : occhio(YAW, ALTO);
    const destra = V(0, 1, 0).cross(o).normalize(), su = o.clone().cross(destra);
    const tv = Math.tan(THREE.MathUtils.degToRad(this.camera.fov / 2)), to = tv * this.camera.aspect;
    const serve = centro => {
      let d = 0;
      for (const x of [x1, x2]) for (const y of [y1, y2]) {
        const p = V(x, y, 0).sub(centro), avanti = p.dot(o);
        d = Math.max(d, Math.abs(p.dot(destra)) / to + avanti, Math.abs(p.dot(su)) / tv + avanti);
      }
      return d * 1.1 + 0.8;
    };
    const ideale = Math.max(14, serve(c)), adesso = serve(this.meta.c);
    // se ci sta già tutto e non è lontanissimo, la vista sta ferma: niente mal di mare
    if (!subito && adesso <= this.meta.d * 1.03 && ideale > this.meta.d * 0.72 && c.distanceTo(this.meta.c) < ideale * 0.07) return;
    this.meta.c.copy(c);
    this.meta.d = ideale;
  }

  inquadra() {
    if (!this.confini) return;
    if (!this.segue) {                           // si riparte da dove sei, senza scatti
      const p = this.camera.position.clone().sub(this.controlli.target), q = this.vista;
      q.c.copy(this.controlli.target);
      q.d = p.length();
      q.yaw = Math.atan2(p.x, p.z);
      q.alto = Math.asin(THREE.MathUtils.clamp(p.y / q.d, -1, 1));
    }
    this.segue = true;
    this.controlli.enableRotate = !this.piatta;
    this.mira(true);
  }

  // ---- materiali, forme, scritte ----

  mat(nome, fai) {
    if (!this.materiali.has(nome)) this.materiali.set(nome, fai());
    return this.materiali.get(nome);
  }

  tinta(colore) { return this.mat(colore, () => new THREE.MeshBasicMaterial({ color: colore })); }

  corpo(tipo) {
    const [color, opacity, emissive] = {
      cima: ['#4a78d8', 0.62, '#16306e'], pila: ['#3a589e', 0.42, '#101d45'],
      heap: ['#b8762c', 0.8, '#4a2708'], guscio: ['#8a86b8', 0.13, '#000000'],
    }[tipo];
    return this.mat('corpo' + tipo, () => new THREE.MeshStandardMaterial({
      color, emissive, transparent: true, opacity, roughness: 0.32, metalness: 0.15, depthWrite: opacity > 0.5,
    }));
  }

  /** Lastra con gli angoli tondi; l'origine è l'angolo in alto a sinistra, la faccia davanti è a z = 0. */
  lastra(w, h, d) {
    const k = [w, h, d].map(n => n.toFixed(2)).join();
    if (!this.lastre.has(k)) {
      const r = 0.2, s = new THREE.Shape(), e = 0.05;
      s.moveTo(r, 0).lineTo(w - r, 0).quadraticCurveTo(w, 0, w, -r).lineTo(w, -h + r).quadraticCurveTo(w, -h, w - r, -h)
        .lineTo(r, -h).quadraticCurveTo(0, -h, 0, -h + r).lineTo(0, -r).quadraticCurveTo(0, 0, r, 0);
      this.lastre.set(k, new THREE.ExtrudeGeometry(s, {
        depth: d - 2 * e, bevelThickness: e, bevelSize: e, bevelSegments: 3, curveSegments: 8,
      }).translate(0, 0, -d + e));
    }
    return this.lastre.get(k);
  }

  /** Una scritta diventa un'immagine. Le misure sono in pixel veri: i caratteri sotto il pixel in Firefox spariscono. */
  scritta(chiave, w, h, disegna) {
    let s = this.scritte.get(chiave);
    if (!s) {
      const c = document.createElement('canvas');
      c.width = Math.round(w * PX);
      c.height = Math.round(h * PX);
      disegna(new Penna(c.getContext('2d')));
      const t = new THREE.CanvasTexture(c);
      t.colorSpace = THREE.SRGBColorSpace;
      t.anisotropy = 8;
      s = { m: new THREE.MeshBasicMaterial({ map: t, transparent: true, depthWrite: false }) };
      this.scritte.set(chiave, s);
    }
    s.giro = this.giro;
    return s.m;
  }

  pulisci() {
    if (this.scritte.size < 500) return;
    const usate = new Set([...this.cose.values()].map(o => o.faccia?.material));
    for (const [k, s] of this.scritte)
      if (s.giro < this.giro - 60 && !usate.has(s.m)) { s.m.map.dispose(); s.m.dispose(); this.scritte.delete(k); }
  }

  svuota(o) {
    for (const l of o.lampi) l.m.material.dispose();
    o.lampi = [];
    o.g.clear();
  }

  // ---- passi ----

  azzera() {
    for (const o of this.cose.values()) { this.mondo.remove(o.g); this.svuota(o); }
    for (const f of this.fili.values()) this.togliFilo(f);
    this.cose.clear();
    this.fili.clear();
    this.suggerimento.hidden = true;
  }

  carica(traccia) {
    this.azzera();
    for (const o of traccia.oggetti) if (!o.f && !o.nome) o.nome = `blocco ${o.id + 1}`;
    this.t = traccia;
    this.n = -1;
    this.segue = true;
    this.primo = true;
  }

  /** ritmo: quanto correre (1 normale). */
  mostra(n, ritmo = 1) {
    const t = this.t, p = t.passi[n], avanti = n === this.n + 1;
    this.n = n;
    this.giro++;
    this.ritmo = ritmo;
    this.suggerimento.hidden = true;
    const vecchi = n ? this.valori(t.passi[n - 1]) : null, vivi = new Set(), partenze = [];
    this.nomi = this.chiama(p);
    this.celle = [];
    let x1 = Infinity, x2 = -Infinity, y1 = Infinity, y2 = -Infinity;
    const conta = (x, y, w, h) => { x1 = Math.min(x1, x); x2 = Math.max(x2, x + w); y1 = Math.min(y1, y - h); y2 = Math.max(y2, y); };

    for (const f of disponiPila(p, t.oggetti)) {
      const id = f.salto ? 'salto' : f.o.id === 'g' ? 'g' : 'f' + f.o.id;
      vivi.add(id);
      this.funzione(id, f, vecchi, partenze);
      conta(-LARGA_PILA, f.y, LARGA_PILA, f.h);
    }
    const posti = disponiBlocchi(p, t.oggetti, this.aCapo);
    const persi = new Set(t.problemi.filter(q => q.tipo === 'perso' && q.passo <= n).map(q => q.blocco));
    for (const io of p.b) {
      const o = t.oggetti[io], q = posti.get(o.id), s = q.modo === 'guscio' ? 0.42 : 1;
      vivi.add('b' + o.id);
      this.blocco(o, q, vecchi, persi.has(o.id), partenze, avanti);
      conta(q.x, q.y, LARGA_BLOCCO * s, (altezza(righeBlocco(o).length) + 0.5) * s);
    }
    for (const [id, o] of this.cose) if (!vivi.has(id) && !o.via) {
      o.via = true;                              // una funzione che finisce si stacca verso l'alto e svanisce
      o.scala.m.setScalar(0);
      o.pos.m.y += id[0] === 'f' ? 1.6 : 0;
      o.pos.m.z += 1.5;
    }
    const usati = new Set();
    for (const q of partenze) { const id = this.filo(q); if (id) usati.add(id); }
    for (const [id, f] of this.fili) if (!usati.has(id)) f.via = true;
    if (x1 > x2) conta(-LARGA_PILA, 3, LARGA_PILA, 3);     // non è rimasto niente da vedere
    this.confini = { x1: x1 - 0.2, x2: x2 + 0.7, y1: y1 - 0.3, y2: y2 + 0.6 };
    this.mira(this.primo);
    if (this.primo) {                            // si entra in scena avvicinandosi un po'
      this.vista.c.copy(this.meta.c);
      this.vista.d = this.meta.d * 1.25;
      this.primo = false;
    }
    this.pulisci();
  }

  cosa(id, da) {
    let o = this.cose.get(id);
    if (!o) {
      o = { g: new THREE.Group(), pos: new Molla(da), scala: new Molla(V(0.04, 0, 0)), lampi: [], firma: '', fase: (parseInt(id.slice(1)) || 0) * 1.7 };
      this.cose.set(id, o);
      this.mondo.add(o.g);
    }
    o.via = false;
    return o;
  }

  valori(p) {
    const m = new Map();
    const visita = (chi, v) => {
      if (v.k === 's') v.c.forEach(([, x]) => visita(chi, x));
      else if (v.k === 'a') v.e.forEach(x => visita(chi, x));
      else if (v.i !== undefined) m.set(chi + v.i, v.x ? null : v.v);
    };
    for (const io of [...p.p.map(x => x[0]), ...(p.g >= 0 ? [p.g] : [])]) {
      const o = this.t.oggetti[io];
      o.v.forEach(([, , v]) => visita(o.id === 'g' ? 'g' : 'f' + o.id, v));
    }
    for (const io of p.b) visita('b' + this.t.oggetti[io].id, this.t.oggetti[io].v);
    return m;
  }

  /** Indirizzo -> nome delle variabili, per scrivere &x dove c'è un puntatore a x. */
  chiama(p) {
    const m = new Map();
    const visita = (chi, nome, v) => {
      if (v.k === 's') { for (const [n, x] of v.c) visita(chi, n ? `${nome}.${n}` : nome, x); return; }
      if (v.k === 'a') v.e.forEach((x, i) => visita(chi, `${nome}[${i}]`, x));
      else if (v.i !== undefined) m.set(chi + ':' + v.i, nome);
    };
    // una struttura e il suo primo campo hanno lo stesso indirizzo: il tipo del puntatore dice quale dei due si intende
    const intera = (chi, nome, tipo, v) => {
      let x = v;
      while (x.k === 's' && x.c.length) x = x.c[0][1];
      if (v.k === 's' && x.i !== undefined) m.set(`${chi}:${x.i}=${tipo}`, nome);
    };
    for (const [io] of p.p) { const o = this.t.oggetti[io]; o.v.forEach(([n, tipo, v]) => { visita('f' + o.id, n, v); intera('f' + o.id, n, tipo, v); }); }
    if (p.g >= 0) this.t.oggetti[p.g].v.forEach(([n, tipo, v]) => { visita('g', n, v); intera('g', n, tipo, v); });
    for (const io of p.b) m.set('b' + this.t.oggetti[io].id, this.t.oggetti[io].nome);
    return m;
  }

  /** Nome della variabile a cui punta v, dato il tipo del puntatore. */
  indicata(v, tipo = '') {
    const k = v.c + ':' + v.a;
    return this.nomi.get(`${k}=${tipo.replace(/\s*\*$/, '')}`) || this.nomi.get(k);
  }

  dice(v, tipo) {
    if (v.k === 'p' && v.t === undefined && v.c?.[0] === 'b') return this.nomi.get(v.c);
    if (v.k === 'p' && v.s === 'vivo' && v.t === undefined) return '&' + (this.indicata(v, tipo) || '…');
    return diceValore(v);
  }

  // ---- funzioni e blocchi ----

  funzione(id, f, vecchi, partenze) {
    const x = -LARGA_PILA, o = this.cosa(id, V(x, f.y + 2.2, f.z + 2));
    o.pos.m.set(x, f.y, f.z);
    o.scala.m.setScalar(1);
    if (f.salto) {
      this.faccia(o, 'salto' + f.salto, LARGA_PILA, f.h, 'pila', 0.2,
        g => g.testo(`altre ${f.salto} chiamate in mezzo`, LARGA_PILA / 2, f.h / 2, 0.28, C.pila, { ui: 1, centro: 1 }));
      return;
    }
    const righe = f.righe.map(r => this.riga(r, id, vecchi, false));
    this.scheda(o, id, {
      w: LARGA_PILA, h: f.h, titolo: id === 'g' ? 'Variabili globali' : f.o.f + '()', nota: f.riga ? `riga ${f.riga}` : '',
      righe, corpo: f.cima ? 'cima' : 'pila', colore: C.pila, vuota: 'nessuna variabile',
    }, partenze, 'dx');
  }

  blocco(o, q, vecchi, perso, partenze, avanti) {
    const id = 'b' + o.id, vivo = o.s === 1, guscio = q.modo === 'guscio', rr = righeBlocco(o), h = altezza(rr.length);
    const nuovo = !this.cose.has(id), c = this.cosa(id, V(q.x + 1.2, q.y - 1, 3.5));
    c.pos.m.set(q.x, q.y, guscio ? -1 : 0);
    c.scala.m.setScalar(guscio ? 0.42 : 1);
    const sotto = o.fuori ? ['scritto oltre la fine', C.rosso] : perso && vivo ? [`mai liberato (riga ${o.r})`, C.heap] : null;
    this.scheda(c, id, {
      w: LARGA_BLOCCO, h, titolo: o.nome, nota: vivo ? `${o.d} byte` : o.s === 3 ? 'trasferito' : 'liberato',
      righe: rr.map(r => this.riga({ ...r, tipo: o.ty }, id, vecchi, !vivo)),
      corpo: vivo ? 'heap' : 'guscio', colore: vivo ? C.heap : C.velo, spento: !vivo, sotto,
    }, partenze, 'sx');
    if (c.vivo && !vivo && avanti) this.lampo(c, 0, 0, LARGA_BLOCCO, h, C.rosso, 1.3);       // l'attimo della free
    if (nuovo && avanti) this.lampo(c, 0, 0, LARGA_BLOCCO, h, '#ffffff', 1.1);
    c.vivo = vivo;
  }

  riga(r, chi, vecchi, spento) {
    return {
      nome: r.nome, tipo: r.tipo, celle: r.celle.map((v, i) => {
        const rotto = v.k === 'p' && ROTTO.has(v.s) && !spento, velato = !!v.x || v.s === 'incerto';
        const nuovo = !!vecchi && !spento && v.i !== undefined && !velato && vecchi.get(chi + v.i) !== v.v && !v.testo;
        let testo = this.dice(v, r.tipo);
        if (r.celle.length > 1) testo = testo.replace(/^-?\d+ '(.+)'$/s, '$1');
        return { v, testo, rotto, velato, nuovo, nome: r.da === undefined ? r.nome : `[${r.da + i}]` };
      }),
    };
  }

  /** Il corpo in 3D con sopra, in un'unica immagine, titolo, nomi e valori. */
  scheda(o, id, q, partenze, lato) {
    const geo = [];
    q.righe.forEach((r, j) => {
      const w = q.w - 2 * BORDO, nw = r.nome ? Math.min(w * 0.5, Math.max(w * 0.3, 0.2 * r.nome.length + 0.22)) : 0;
      const cw = (w - nw) / r.celle.length;
      r.nw = nw;
      r.celle.forEach((c, i) => geo.push({
        ...c, tipo: r.tipo, quante: r.celle.length,
        x: BORDO + nw + i * cw, y: TITOLO + j * RIGA + 0.04, w: cw - 0.05, h: RIGA - 0.08,
      }));
    });
    const firma = [q.w, q.h, q.titolo, q.nota, q.corpo, q.sotto,
      ...q.righe.map(r => [r.nome, ...r.celle.map(c => [c.testo, +c.rotto, +c.velato, +c.nuovo])])].join('|');
    if (this.faccia(o, firma, q.w, q.h, q.corpo, id[0] === 'b' ? 0.7 : 0.28, g => this.disegna(g, q, geo), q.sotto))
      for (const c of geo) if (c.nuovo) this.lampo(o, c.x, c.y, c.w, c.h, q.colore, 1);
    o.geo = geo;
    for (const c of geo) {
      if (c.v.i !== undefined && !c.v.testo) this.celle.push({ id, lato, i: c.v.i, d: c.v.d, x: c.x, y: -c.y - c.h / 2, w: c.w, ultima: c.x + c.w > q.w - BORDO - 0.1 });
      if (c.v.k === 'p' && !q.spento) partenze.push({ o, id, v: c.v, x: c.x + c.w, y: -c.y - c.h / 2 });
    }
  }

  faccia(o, firma, w, h, corpo, spesso, disegna, sotto) {
    if (o.firma === firma) return false;
    o.firma = firma;
    this.svuota(o);
    o.g.add(new THREE.Mesh(this.lastra(w, h, spesso), this.corpo(corpo)));
    const alto = h + (sotto ? 0.5 : 0), m = new THREE.Mesh(this.quadro, this.scritta(firma, w, alto, disegna));
    m.scale.set(w, alto, 1);
    m.position.set(w / 2, -alto / 2, 0.02);
    m.renderOrder = 2;
    o.g.add(m);
    o.faccia = m;
    return true;
  }

  disegna(g, q, geo) {
    g.testo(q.titolo, 0.24, TITOLO / 2 + 0.02, 0.37, q.spento ? C.velo : C.testo, { ui: 1, forte: 1, w: q.w - 1.75 });
    g.testo(q.nota, q.w - 0.24, TITOLO / 2 + 0.04, 0.26, q.colore, { ui: 1, destra: 1 });
    if (q.sotto) g.testo(q.sotto[0], 0.1, q.h + 0.28, 0.3, q.sotto[1], { ui: 1, forte: 1, w: q.w - 0.1 });
    if (!q.righe.length) g.testo(q.vuota || '', 0.24, TITOLO + RIGA / 2, 0.26, q.colore, { ui: 1 });
    q.righe.forEach((r, j) => {
      if (r.nome) g.testo(r.nome, BORDO + 0.1, TITOLO + (j + 0.5) * RIGA, 0.32, q.spento ? C.spento : C.nome, { w: r.nw - 0.14 });
    });
    for (const c of geo) {
      const colore = c.rotto ? C.rosso : c.velato ? C.velo : q.colore;
      if (!q.spento) g.piena(c.x, c.y, c.w, c.h, c.rotto ? '#3d1030' : '#100f26', 0.93);
      if (c.velato && !q.spento) g.velo(c.x, c.y, c.w, c.h);
      g.bordo(c.x, c.y, c.w, c.h, colore, q.spento ? 0.25 : c.nuovo ? 1 : 0.4, c.nuovo ? 0.055 : 0.022);
      g.testo(c.testo, c.x + c.w / 2, c.y + c.h / 2 + 0.01, c.quante > 4 ? 0.2 : c.quante > 1 ? 0.26 : 0.34,
        q.spento ? C.spento : c.rotto ? '#ffb9c0' : c.velato ? C.velo : C.testo, { centro: 1, w: c.w - (c.quante > 1 ? 0.03 : 0.14) });
    }
  }

  /** Un lampo che si spegne: qui è appena successo qualcosa. */
  lampo(o, x, y, w, h, colore, vita) {
    if (this.calmo) return;
    const m = new THREE.Mesh(this.quadro, new THREE.MeshBasicMaterial({
      color: colore, transparent: true, opacity: 0, blending: THREE.AdditiveBlending, depthWrite: false,
    }));
    m.position.set(x + w / 2, -y - h / 2, 0.05);
    m.scale.set(w, h, 1);
    m.renderOrder = 3;
    o.g.add(m);
    o.lampi.push({ m, vita });
  }

  // ---- fili ----

  /** Dove arriva un puntatore: {o, x, y, lato} nelle misure dell'oggetto indicato. */
  arrivo(v) {
    if (!v.c || v.a === undefined) return null;
    const o = this.cose.get(v.c), c = this.celle.find(q => q.id === v.c && q.i <= v.a && v.a < q.i + Math.max(1, q.d));
    if (!o || o.via) return null;                // per esempio una funzione nascosta tra le tante
    if (v.c[0] === 'b') {
      const inizio = this.t.passi[this.n].b.map(i => this.t.oggetti[i]).find(b => 'b' + b.id === v.c).i;
      // all'inizio di un blocco si punta il blocco; più avanti, la cella precisa
      if (v.a === inizio || !c) return { o, x: -0.06, y: -TITOLO / 2, lato: -1 };
      return this.inMezzo(o, c);
    }
    if (!c) return null;
    return c.ultima ? { o, x: c.x + c.w, y: c.y, lato: 1 } : this.inMezzo(o, c);
  }

  /** Un elemento in mezzo a una riga si indica in verticale, senza coprire i vicini: dall'alto se sopra c'è solo il titolo. */
  inMezzo(o, c) {
    const su = c.y > -TITOLO - RIGA ? 1 : -1;
    return { o, x: c.x + c.w / 2, y: c.y + su * (RIGA / 2 - 0.04), lato: 0, su };
  }

  filo(p) {
    const { v } = p, id = p.id + ':' + v.i;
    if (v.s === 'costante' || v.s === 'funzione' || v.s === 'file') return null;         // il testo o il nome è già scritto nella cella
    const a = this.arrivo(v), rotto = ROTTO.has(v.s);
    let f = this.fili.get(id);
    if (!f) this.fili.set(id, f = this.nuovoFilo(this.punto(p)));
    f.via = false;
    f.p = p;
    f.a = a;
    f.rotto = rotto;
    const stile = a ? '' : v.s === 'nullo' ? 'nullo' : rotto ? 'reciso' : 'vago';
    f.croce.visible = stile === 'reciso';
    f.tappo.visible = stile === 'nullo';
    f.punta.visible = !!a;
    f.monco = V(stile === 'nullo' ? 0.45 : 1.5, 0, 0);
    const colore = rotto ? C.rosso : stile === 'nullo' ? C.spento : stile ? C.velo : C.filo;
    f.colore.set(colore);
    for (const m of [f.punta, f.palla, f.tappo, ...f.croce.children]) m.material = this.tinta(colore);
    this.piega(f);
    if (a?.lato === 0) {
      const daPila = v.c[0] !== 'b';
      if (daPila) f.b.m.set(2, 0, 0.6);                              // si esce a destra e si rientra sopra la riga
      f.c.m.set(daPila ? LARGA_PILA - a.x + 1.4 : -0.25, a.su * 1.4, 0.6);
    }
    return id;
  }

  punto(p) { return p.o.g.localToWorld(V(p.x, p.y, 0.03)); }

  nuovoFilo(da) {
    const fai = alone => {
      const u = { colore: { value: new THREE.Color() } };
      for (const k of 'abcd') u[k] = { value: V() };
      for (const k of ['tempo', 'forza', 'lungo', 'raggio']) u[k] = { value: 0 };
      u.alone = { value: alone };
      const m = new THREE.Mesh(this.tubo, new THREE.ShaderMaterial({
        uniforms: u, vertexShader: VERTICI, fragmentShader: FRAMMENTI,
        ...(alone ? { transparent: true, depthWrite: false, blending: THREE.AdditiveBlending } : {}),
      }));
      m.frustumCulled = false;
      m.renderOrder = alone ? 4 : 1;
      this.mondo.add(m);
      return m;
    };
    const pezzo = geo => { const m = new THREE.Mesh(geo, this.tinta(C.filo)); this.mondo.add(m); return m; };
    const f = {
      linea: fai(0), alone: fai(1), colore: new THREE.Color(),
      fine: new Molla(da), b: new Molla(V(0.3, 0, 0)), c: new Molla(V(-0.3, 0, 0)),
      punta: pezzo(this.punta), palla: pezzo(this.palla), tappo: pezzo(this.cubo), croce: new THREE.Group(),
    };
    f.tappo.scale.set(0.06, 0.3, 0.06);
    for (const s of [1, -1]) {
      const m = new THREE.Mesh(this.cubo, this.tinta(C.rosso));
      m.scale.set(0.46, 0.08, 0.08);
      m.rotation.z = s * Math.PI / 4;
      f.croce.add(m);
    }
    this.mondo.add(f.croce);
    return f;
  }

  togliFilo(f) {
    for (const m of [f.linea, f.alone]) m.material.dispose();
    this.mondo.remove(f.linea, f.alone, f.punta, f.palla, f.tappo, f.croce);
  }

  /** Che strada fa il filo, decisa sui posti di arrivo: così non cambia idea mentre le cose si muovono. */
  piega(f) {
    if (!f.a) { f.b.m.set(0.2, 0, 0); f.c.m.set(-0.2, 0, 0); return; }
    const posto = q => q.o.pos.m.clone().add(V(q.x, q.y, 0).multiplyScalar(q.o.scala.m.x));
    const da = posto(f.p), a = posto(f.a), dx = a.x - da.x, dy = a.y - da.y;
    if (f.a.lato > 0) {                          // verso una variabile: un'ansa a destra della pila
      const x = Math.max(da.x, a.x) + 1 + Math.min(1.8, Math.abs(dy) * 0.25);
      f.b.m.set(x - da.x, 0, 0.5);
      f.c.m.set(x - a.x, 0, 0.5);
    } else if (dx > 0.3) {
      let alto = -Infinity;
      for (const [id, o] of this.cose) {
        if (id[0] !== 'b' || o.via || o === f.a.o || o === f.p.o) continue;
        const m = o.pos.m, t = (m.x + 1.5 - da.x) / dx, y = da.y + dy * t;
        if (t > 0 && t < 1 && y < m.y + 0.2 && y > m.y - 3) alto = Math.max(alto, m.y);
      }
      if (alto > -Infinity) {                    // in mezzo c'è qualcosa: ci si passa sopra
        const su = alto + 1.9 + dx * 0.05;
        f.b.m.set(0.9, Math.max(0.6, su - da.y), 0.8);
        f.c.m.set(-0.9, Math.max(0.6, su - a.y), 0.8);
      } else {
        const k = Math.max(0.6, dx * 0.45);
        f.b.m.set(k, 0, 0.15);
        f.c.m.set(-k, 0, 0.15);
      }
    } else if (Math.abs(dy) > 1.5) {             // a capo: si torna passando nello spazio tra le file
      const k = 1.5 - dx * 0.1;
      f.b.m.set(k, dy / 2, 0.2);
      f.c.m.set(-k, -dy / 2, 0.2);
    } else {                                     // all'indietro: si passa davanti
      const k = 1.6 - dx * 0.12;
      f.b.m.set(k, 1.2, 2.2);
      f.c.m.set(-k, 1.2, 2.2);
    }
  }

  muoviFilo(id, f, dt, passi, k) {
    if (!this.cose.has(f.p.id)) { this.togliFilo(f); this.fili.delete(id); return; }
    const da = this.punto(f.p), via = f.via || f.p.o.via;
    f.fine.m.copy(via ? da : f.a ? this.punto(f.a) : da.clone().add(f.monco));
    for (const m of [f.fine, f.b, f.c])
      if (this.calmo) m.v.copy(m.m); else for (let i = 0; i < passi; i++) m.passo(dt / passi, k);
    const a = f.fine.v, lungo = da.distanceTo(a);
    if (via && lungo < 0.12) { this.togliFilo(f); this.fili.delete(id); return; }
    const b = da.clone().add(f.b.v), c = a.clone().add(f.c.v);
    const battito = !f.rotto ? 0 : this.calmo ? 0.6 : 0.5 + 0.5 * Math.sin(this.tempo * 4);
    for (const m of [f.linea, f.alone]) {
      const u = m.material.uniforms;
      u.a.value.copy(da); u.b.value.copy(b); u.c.value.copy(c); u.d.value.copy(a);
      u.colore.value.copy(f.colore);
      u.tempo.value = this.tempo;
      u.lungo.value = f.a && !this.calmo ? Math.max(7, lungo) : 0;
      if (!u.lungo.value) u.tempo.value = 0;     // fermo: niente goccia di luce
      u.forza.value = battito;
      u.raggio.value = m === f.alone ? 0.13 + battito * 0.07 : f.a ? 0.036 : 0.024;
    }
    f.alone.visible = !!f.a || f.rotto;
    f.palla.position.copy(da);
    f.punta.position.copy(a);
    f.punta.lookAt(a.clone().multiplyScalar(2).sub(c));
    f.tappo.position.copy(a);
    f.croce.position.copy(a);
  }

  // ---- mouse ----

  sopra(e) {
    const s = this.suggerimento, b = this.tela.getBoundingClientRect();
    if (e.buttons) { s.hidden = true; return; }
    this.raggio.setFromCamera(new THREE.Vector2((e.clientX - b.x) / b.width * 2 - 1, 1 - (e.clientY - b.y) / b.height * 2), this.camera);
    const facce = new Map([...this.cose.values()].filter(o => o.faccia && o.geo && !o.via).map(o => [o.faccia, o]));
    const colpo = this.raggio.intersectObjects([...facce.keys()], false)[0], o = colpo && facce.get(colpo.object);
    let cella = null;
    if (o) {
      const p = o.g.worldToLocal(colpo.point.clone());
      cella = o.geo.find(c => p.x >= c.x && p.x <= c.x + c.w && -p.y >= c.y && -p.y <= c.y + c.h);
    }
    if (!cella) { s.hidden = true; return; }
    s.textContent = this.spiega(cella);
    s.hidden = false;
    s.style.left = Math.min(e.clientX - b.x + 14, b.width - s.offsetWidth - 8) + 'px';
    s.style.top = Math.min(e.clientY - b.y + 16, b.height - s.offsetHeight - 8) + 'px';
  }

  spiega({ v, tipo, nome }) {
    const chi = this.nomi.get(v.c), parti = [nome, tipo && `tipo: ${tipo}`];
    if (v.x) parti.push('Mai inizializzato: contiene un valore a caso.');
    else if (v.k === 'p') parti.push({
      nullo: 'Non punta a nulla.', incerto: 'Mai inizializzato: non si sa dove punta.',
      vivo: v.c?.[0] === 'b' ? `Punta a ${chi}.` : `Punta alla variabile ${this.indicata(v, tipo) || ''}.`,
      libero: `Punta a ${chi}, già liberato.`,
      morto: 'Punta a una variabile che non esiste più.' + (v.riusato ? ' Quel posto ora è usato da altro.' : ''),
      oltre: `Punta subito dopo la fine di ${chi}: lecito, ma non va letto.`,
      costante: 'Testo fisso scritto nel programma.', funzione: 'Punta a una funzione.', casuale: 'Contiene un numero che non è l’indirizzo di niente.', file: `File aperto con fopen: ${v.c}.`,
      ignoto: 'Punta fuori da tutto ciò che Memoria riesce a vedere.',
    }[v.s]);
    if (v.k !== '?' && v.v !== undefined && !v.x) parti.push(`valore: ${v.v}`);
    if (v.i !== undefined) parti.push(`indirizzo: 0x${v.i.toString(16)}` + (v.d ? `, ${v.d} byte` : ''));
    return parti.filter(Boolean).join('\n');
  }
}

const occhio = (yaw, alto) => V(Math.sin(yaw) * Math.cos(alto), Math.sin(alto), Math.cos(yaw) * Math.cos(alto));

/** Disegna su un'immagine usando le unità dello spazio, ma con caratteri e tratti in pixel veri. */
class Penna {
  constructor(g) { this.g = g; }

  testo(s, x, y, alto, colore, { ui, forte, destra, centro, w } = {}) {
    const { g } = this;
    g.font = `${forte ? '600 ' : ''}${Math.round(alto * PX)}px ${ui ? FONT_UI : FONT}`;
    if (w && g.measureText(s).width > w * PX) {
      while (s.length > 1 && g.measureText(s + '…').width > w * PX) s = s.slice(0, -1);
      s += '…';
    }
    g.textAlign = destra ? 'right' : centro ? 'center' : 'left';
    g.textBaseline = 'alphabetic';
    g.fillStyle = colore;
    g.fillText(s, Math.round(x * PX), Math.round((y + alto * 0.34) * PX));
  }

  piena(x, y, w, h, colore, opaco) {
    const { g } = this;
    g.globalAlpha = opaco;
    g.fillStyle = colore;
    g.beginPath();
    g.roundRect(x * PX, y * PX, w * PX, h * PX, 0.09 * PX);
    g.fill();
    g.globalAlpha = 1;
  }

  bordo(x, y, w, h, colore, opaco, spesso) {
    const { g } = this, m = spesso / 2;
    g.globalAlpha = opaco;
    g.strokeStyle = colore;
    g.lineWidth = spesso * PX;
    g.beginPath();
    g.roundRect((x + m) * PX, (y + m) * PX, (w - spesso) * PX, (h - spesso) * PX, 0.08 * PX);
    g.stroke();
    g.globalAlpha = 1;
  }

  /** Righe diagonali: il valore c'è, ma non significa nulla. */
  velo(x, y, w, h) {
    const { g } = this;
    g.save();
    g.beginPath();
    g.rect(x * PX, y * PX, w * PX, h * PX);
    g.clip();
    g.strokeStyle = 'rgba(156,151,196,.3)';
    g.lineWidth = 4;
    for (let k = x - h; k < x + w; k += 0.14) {
      g.beginPath();
      g.moveTo(k * PX, (y + h) * PX);
      g.lineTo((k + h) * PX, y * PX);
      g.stroke();
    }
    g.restore();
  }
}

function diceValore(v) {
  if (v.k === '?') return 'non letto';
  if (v.k !== 'p') return v.x && !v.nota ? '?' : String(v.v);
  if (v.t !== undefined) return `"${v.t}"`;
  return { nullo: 'NULL', incerto: '?', funzione: v.c, file: v.c, morto: 'sparita' }[v.s] || v.v;
}
