// Un interprete di C89 scritto per studiare: esegue il programma nella pagina e fotografa la memoria a ogni passo.
// La memoria e' fatta di byte veri (puntatori di 8 byte, int di 4). Di ogni byte si sa a quale variabile o blocco
// appartiene e se qualcuno ci ha mai scritto: cosi' gli errori che gcc lascia correre qui hanno un nome e una riga.
//
//   esegui(sorgente, {ingresso, file, argomenti, registra, maxPassi})
//     -> {errori, avvisi, passi, oggetti, problemi, uscita, erroreStd, file, fine}

const NULLI = 4096, HEAP = 2 << 20, PILA = 2 << 20, VUOTO = 0xFE, BORDO = 16;
const MAX_CHIAMATE = 400, MAX_USCITA = 2e5, MAX_ELEMENTI = 64, MAX_TESTO = 60;

class ErroreC extends Error { constructor(riga, testo) { super(testo); this.riga = riga; } }   // il programma non si puo' eseguire
class Guasto extends Error {}                                                                   // si ferma mentre gira
class Fine extends Error { constructor(stato) { super('fine'); this.stato = stato; } }          // exit()
class Fermo extends Error {}                                                                    // troppi passi

// ---- tipi ----

const num = (nome, k, n, u = 0) => ({ k, n, u, nome });
const CHAR = num('char', 'i', 1), UCHAR = num('unsigned char', 'i', 1, 1), SHORT = num('short', 'i', 2), USHORT = num('unsigned short', 'i', 2, 1);
const INT = num('int', 'i', 4), UINT = num('unsigned int', 'i', 4, 1), LONG = num('long', 'i', 8), ULONG = num('unsigned long', 'i', 8, 1);
const FLOAT = num('float', 'f', 4), DOUBLE = num('double', 'f', 8), VOID = { k: 'v', nome: 'void' };
const punt = a => ({ k: 'p', a }), arr = (a, n) => ({ k: 'a', a, n });
const FILE_T = { k: 's', c: { tag: 'FILE', alias: 'FILE', campi: null, opaco: 1 } };
const PVOID = punt(VOID), PCHAR = punt(CHAR), PFILE = punt(FILE_T);

const dim = t => t.k === 'p' ? 8 : t.k === 'a' ? (t.n || 0) * dim(t.a) : t.k === 's' ? t.c.n || 0 : t.n || 1;
const allinea = t => t.k === 'p' ? 8 : t.k === 'a' ? allinea(t.a) : t.k === 's' ? t.c.al || 1 : t.n || 1;
const su = (x, a) => Math.ceil(x / a) * a;
const numerico = t => t.k === 'i' || t.k === 'f', scalare = t => numerico(t) || t.k === 'p';
const nomeTipo = t => t.alias || (t.k === 'p' ? (x => x + (x.endsWith('*') ? '*' : ' *'))(nomeTipo(t.a)) :
  t.k === 'a' ? `${nomeTipo(t.a)}[${t.n ?? ''}]` : t.k === 's' ? `${t.c.unione ? 'union' : 'struct'} ${t.c.tag || ''}`.trim() :
  t.k === 'fn' ? `funzione che restituisce ${nomeTipo(t.r)}` : t.nome);
const stesso = (a, b) => a.k === b.k && (a.k === 'i' || a.k === 'f' ? a.n === b.n && a.u === b.u : a.k === 's' ? a.c === b.c :
  a.k === 'p' || a.k === 'a' ? stesso(a.a, b.a) : a.k === 'fn' ? stesso(a.r, b.r) : true);
const promosso = t => t.k === 'i' && t.n < 4 || t.en ? INT : t;
function comune(a, b) {
  if (a.k === 'f' || b.k === 'f') return a.k === 'f' && a.n === 8 || b.k === 'f' && b.n === 8 ? DOUBLE : FLOAT;
  a = promosso(a); b = promosso(b);
  if (a.n !== b.n) return a.n > b.n ? a : b;
  return a.u ? a : b;
}

// ---- parole del programma ----

const PAROLE = new Set(('auto break case char const continue default do double else enum extern float for goto if int long register return ' +
  'short signed sizeof static struct switch typedef union unsigned void volatile while').split(' '));
const OPER = /^(?:\.\.\.|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*\/%&|^]=|##|[-+*\/%&|^=<>!~?:;,.(){}[\]#])/;
const FUGHE = { n: 10, t: 9, r: 13, a: 7, b: 8, f: 12, v: 11, '\\': 92, "'": 39, '"': 34, '?': 63 };
const byteDi = s => Array.from(new TextEncoder().encode(s));

function parole(src, avviso) {
  const out = [];
  let i = 0, riga = 1, capo = true;
  const letterale = fine => {
    const b = [], r0 = riga;
    for (i++; src[i] !== fine;) {
      if (i >= src.length || src[i] === '\n') throw new ErroreC(r0, fine === '"' ? 'manca la virgoletta " che chiude il testo' : "manca l'apice ' che chiude il carattere");
      if (src[i] !== '\\') { const c = String.fromCodePoint(src.codePointAt(i)); b.push(...byteDi(c)); i += c.length; continue; }
      const o = /^[0-7]{1,3}/.exec(src.slice(++i, i + 3)), x = /^x([0-9a-fA-F]+)/.exec(src.slice(i, i + 10));
      if (o) { b.push(parseInt(o[0], 8) & 255); i += o[0].length; }
      else if (x) { b.push(parseInt(x[1], 16) & 255); i += x[0].length; }
      else if (src[i] === '\n') { riga++; i++; }
      else if (src[i] in FUGHE) b.push(FUGHE[src[i++]]);
      else throw new ErroreC(riga, `\\${src[i]} non è un carattere speciale del C`);
    }
    i++;
    return b;
  };
  while (i < src.length) {
    const c = src[i];
    if (c === '\n') { riga++; i++; capo = true; continue; }
    if (c === '\\' && /^\\\r?\n/.test(src.slice(i, i + 3))) { i = src.indexOf('\n', i) + 1; riga++; continue; }
    if (/\s/.test(c)) { i++; continue; }
    if (src.startsWith('/*', i)) {
      const f = src.indexOf('*/', i + 2);
      if (f < 0) throw new ErroreC(riga, 'questo commento /* non si chiude mai: manca */');
      riga += src.slice(i, f).split('\n').length - 1;
      i = f + 2;
      continue;
    }
    if (src.startsWith('//', i)) {
      avviso(riga, 'in C89 i commenti con // non esistono: si usa /* ... */');
      while (i < src.length && src[i] !== '\n') i++;
      continue;
    }
    const p = { r: riga, capo, dopoSpazio: /\s/.test(src[i - 1] || ' ') };
    capo = false;
    let m;
    if ((m = /^[A-Za-z_]\w*/.exec(src.slice(i, i + 80)))) { p.k = 'id'; p.v = m[0]; i += m[0].length; }
    else if ((m = /^(0[xX][0-9a-fA-F]+|\d+)[uUlL]*(?![\w.])/.exec(src.slice(i, i + 80)))) {
      p.k = 'num'; p.v = m[0]; i += m[0].length;
      const cifre = m[1], base = /^0[xX]/.test(cifre) ? 16 : cifre.length > 1 && cifre[0] === '0' ? 8 : 10;
      if (base === 8 && /[89]/.test(cifre)) throw new ErroreC(p.r, `${cifre} comincia per 0, quindi è in base 8, dove 8 e 9 non esistono`);
      const n = BigInt(base === 8 ? '0o' + cifre.slice(1) : cifre), suf = p.v.slice(cifre.length).toLowerCase();
      p.t = suf.includes('l') || n > 0xFFFFFFFFn || base === 10 && !suf.includes('u') && n > 0x7FFFFFFFn ? suf.includes('u') ? ULONG : LONG
        : suf.includes('u') || n > 0x7FFFFFFFn ? UINT : INT;
      p.n = p.t.n === 8 ? n : Number(n);
    } else if ((m = /^(\d+\.\d*|\.\d+|\d+(?=[eE]))([eE][-+]?\d+)?[fFlL]?/.exec(src.slice(i, i + 80)))) {
      p.k = 'num'; p.v = m[0]; i += m[0].length;
      p.t = /[fF]$/.test(m[0]) ? FLOAT : DOUBLE;
      p.n = p.t === FLOAT ? Math.fround(parseFloat(m[0])) : parseFloat(m[0]);
    } else if (c === '"') { p.k = 'str'; p.b = letterale('"'); p.v = 'testo'; }
    else if (c === "'") {
      p.k = 'num'; p.v = 'carattere'; p.t = INT; p.car = 1;
      const b = letterale("'");
      if (!b.length) throw new ErroreC(p.r, "tra gli apici '' manca il carattere");
      if (b.length > 1) throw new ErroreC(p.r, "tra apici va un solo carattere; per un testo servono le virgolette \"\"");
      p.n = b[0] << 24 >> 24;
    } else if ((m = OPER.exec(src.slice(i, i + 3)))) { p.k = 'op'; p.v = m[0]; i += m[0].length; }
    else throw new ErroreC(riga, /\d/.test(c) ? 'numero scritto male' : `il carattere ${c} qui non è C`);
    out.push(p);
  }
  return out;
}

const LIBRERIE = {
  'stdio.h': 'printf scanf fprintf fscanf sprintf sscanf puts putchar getchar fopen fclose fgetc getc fputc putc fgets fputs fread fwrite fseek ftell rewind feof ferror fflush ungetc remove gets FILE EOF stdin stdout stderr SEEK_SET SEEK_CUR SEEK_END NULL',
  'stdlib.h': 'malloc calloc realloc free exit abs labs atoi atol atof rand srand NULL RAND_MAX EXIT_SUCCESS EXIT_FAILURE',
  'string.h': 'strlen strcpy strncpy strcat strncat strcmp strncmp strchr strrchr strstr memset memcpy memmove memcmp NULL',
  'math.h': 'sqrt pow fabs floor ceil sin cos tan asin acos atan atan2 exp log log10 fmod',
  'ctype.h': 'isalpha isdigit isalnum isspace isupper islower ispunct toupper tolower',
  'limits.h': 'INT_MAX INT_MIN UINT_MAX CHAR_MAX CHAR_MIN CHAR_BIT SHRT_MAX SHRT_MIN LONG_MAX LONG_MIN',
  'float.h': 'FLT_MAX FLT_MIN DBL_MAX DBL_MIN FLT_EPSILON DBL_EPSILON', 'time.h': 'time', 'assert.h': 'assert', 'stddef.h': 'NULL',
};
const COSTANTI = {
  NULL: [PVOID, 0], EOF: [INT, -1], SEEK_SET: [INT, 0], SEEK_CUR: [INT, 1], SEEK_END: [INT, 2], RAND_MAX: [INT, 2147483647],
  EXIT_SUCCESS: [INT, 0], EXIT_FAILURE: [INT, 1], INT_MAX: [INT, 2147483647], INT_MIN: [INT, -2147483648], UINT_MAX: [UINT, 4294967295],
  CHAR_MAX: [INT, 127], CHAR_MIN: [INT, -128], CHAR_BIT: [INT, 8], SHRT_MAX: [INT, 32767], SHRT_MIN: [INT, -32768],
  LONG_MAX: [LONG, 0x7FFFFFFFFFFFFFFFn], LONG_MIN: [LONG, -0x8000000000000000n], FLT_MAX: [FLOAT, 3.4028234663852886e38],
  FLT_MIN: [FLOAT, 1.1754943508222875e-38], DBL_MAX: [DOUBLE, Number.MAX_VALUE], DBL_MIN: [DOUBLE, 2.2250738585072014e-308],
  FLT_EPSILON: [FLOAT, 1.1920928955078125e-7], DBL_EPSILON: [DOUBLE, Number.EPSILON],
};

/** #include, #define e le condizioni; restituisce le parole gia' sostituite. */
function precompila(tutte, inclusi) {
  const macro = new Map(), out = [], cond = [];
  const sostituisci = (lista, vietate) => {
    const r = [];
    for (let i = 0; i < lista.length; i++) {
      const p = lista[i], m = p.k === 'id' && !vietate.has(p.v) && macro.get(p.v);
      if (!m) { r.push(p); continue; }
      const dentro = new Set(vietate).add(p.v);
      let corpo = m.corpo;
      if (m.par) {
        if (lista[i + 1]?.v !== '(') { r.push(p); continue; }
        const arg = [[]];
        let liv = 0;
        for (i++; i < lista.length; i++) {
          const v = lista[i].k === 'op' ? lista[i].v : '';
          if (v === '(' && liv++ === 0) continue;
          if (v === ')' && --liv === 0) break;
          if (v === ',' && liv === 1) arg.push([]); else arg.at(-1).push(lista[i]);
        }
        if (liv) throw new ErroreC(p.r, `manca ) dopo ${p.v}(`);
        if (arg.length !== m.par.length && !(m.par.length === 0 && !arg[0].length)) throw new ErroreC(p.r, `${p.v} vuole ${m.par.length} argomenti`);
        corpo = corpo.flatMap(q => q.k === 'id' && m.par.includes(q.v) ? sostituisci(arg[m.par.indexOf(q.v)], vietate) : [q]);
      }
      r.push(...sostituisci(corpo.map(q => ({ ...q, r: p.r })), dentro));
    }
    return r;
  };
  let testo = [];
  const scarica = () => { out.push(...sostituisci(testo, new Set())); testo = []; };
  for (let i = 0; i < tutte.length;) {
    const p = tutte[i];
    if (!(p.capo && p.v === '#' && p.k === 'op')) { if (cond.every(Boolean)) testo.push(p); i++; continue; }
    let j = i + 1;
    while (j < tutte.length && !tutte[j].capo) j++;
    const d = tutte.slice(i + 1, j), cosa = d[0]?.v;
    i = j;
    if (cosa === 'ifdef' || cosa === 'ifndef') { scarica(); cond.push(macro.has(d[1]?.v) === (cosa === 'ifdef')); continue; }
    if (cosa === 'else') { scarica(); cond.push(!cond.pop()); continue; }
    if (cosa === 'endif') { scarica(); cond.pop(); continue; }
    if (cosa === 'if' || cosa === 'elif') throw new ErroreC(p.r, `#${cosa} qui non è gestito`);
    if (!cond.every(Boolean)) continue;
    scarica();
    if (cosa === 'include') {
      const nome = d.slice(2).filter(q => q.v !== '>').map(q => q.v).join('');
      if (d[1]?.k === 'str') throw new ErroreC(p.r, 'qui si può includere solo la libreria standard, con < >');
      if (!LIBRERIE[nome]) throw new ErroreC(p.r, `la libreria <${nome}> qui non c'è`);
      inclusi.add(nome);
    } else if (cosa === 'define') {
      const n = d[1];
      if (n?.k !== 'id') throw new ErroreC(p.r, 'dopo #define va il nome della costante');
      let corpo = d.slice(2), par = null;
      if (corpo[0]?.v === '(' && !corpo[0].dopoSpazio) {
        const f = corpo.findIndex(q => q.v === ')');
        if (f < 0) throw new ErroreC(p.r, `manca ) nella definizione di ${n.v}`);
        par = corpo.slice(1, f).filter(q => q.v !== ',').map(q => q.v);
        corpo = corpo.slice(f + 1);
      }
      if (corpo.some(q => q.v === '#' || q.v === '##')) throw new ErroreC(p.r, '# e ## nelle macro qui non sono gestiti');
      macro.set(n.v, { par, corpo, r: p.r });
    } else if (cosa === 'undef') macro.delete(d[1]?.v);
    else if (cosa && cosa !== 'pragma') throw new ErroreC(p.r, `#${cosa} non esiste o qui non è gestito`);
  }
  scarica();
  return { out, macro };
}

// ---- compilazione ed esecuzione ----

export function esegui(sorgente, { ingresso = '', file = {}, argomenti = [], registra = true, maxPassi = 2000, maxBlocchi = 60, maxGiri = 3e6 } = {}) {
  const avvisi = [], inclusi = new Set();
  const avviso = (riga, testo) => { if (!avvisi.some(a => a.riga === riga && a.testo === testo)) avvisi.push({ riga, testo }); };
  const vuota = errori => ({ errori, avvisi, passi: [], oggetti: [], problemi: [], uscita: '', erroreStd: '', file: {}, fine: null });

  // -- stato mentre gira --
  let mem, vista, ini, own, sp, hp, fondoPila, cimaPila;
  let F = null, R, rigaOra = 0, giri = 0, epoca = 0, nFrame = 0, tagliata = '';
  const pila = [], oggettiVivi = [null], blocchi = [], problemi = [], passi = [], oggetti = [], indice = new Map();
  const uscita = [], erroreStd = [], dischi = new Map(), flussi = [];
  const G = { id: 'g', f: 'globali', vis: [], sporco: 1 };
  let statici = NULLI;                                    // prossimo indirizzo libero tra globali e testi fissi
  const avvio = [], funzioni = [];                        // cose da fare prima di main; funzioni per indirizzo

  // -- errori mentre gira --
  const segna = (tipo, testo, altro = {}) => {
    if (problemi.some(p => p.riga === rigaOra && p.testo === testo)) return;
    problemi.push({ passo: Math.max(0, passi.length - 1), riga: rigaOra, tipo, testo, ...altro });
  };
  const NULLO = 'il programma usa un puntatore che vale NULL';
  const pieno = a => a === 0 ? guasto(NULLO) : a;
  const guasto = testo => { throw new Guasto(testo); };
  const nomeBlocco = b => `${b.t?.k === 's' && (b.t.c.alias || b.t.c.tag) || 'blocco'} ${b.id + 1}`;
  const chiama = o => o.g === 'b' ? nomeBlocco(o) : o.g === 'l' ? 'un testo fisso' : o.nome;
  const inHeap = a => blocchi.find(b => a >= b.i - BORDO && a < b.i + b.d + BORDO);

  /** Si puo' toccare la memoria da a ad a+n? Se no, si spiega perche'. */
  function controlla(a, n, scrive) {
    const o = own[a];
    if (o > 0 && own[a + n - 1] === o) {
      if (scrive) {
        const x = oggettiVivi[o];
        if (x.g === 'l') guasto('il programma prova a cambiare un testo fisso scritto tra virgolette: non si può. Serve un array di char');
        (x.fr || x).sporco = 1;
      }
      return;
    }
    const cosa = scrive ? 'scrive' : 'legge';
    if (!(a >= NULLI)) guasto(a === 0 ? NULLO : a < 2048 ? `il programma usa un puntatore che vale 0x${a.toString(16)}, che non è l'indirizzo di niente` : 'questo puntatore non indica una variabile');
    if (a >= cimaPila) guasto(`il programma usa un puntatore mai inizializzato: contiene un indirizzo a caso`);
    if (o < 0) {
      const x = oggettiVivi[-o];
      guasto(x ? `il programma ${cosa} ${x.nome}, che non esiste più: ${x.fr.finita ? x.fr.f + ' è finita' : 'il suo blocco { } è finito'}` : 'il programma usa una variabile che non esiste più: la sua funzione è finita');
    }
    const b = inHeap(a);
    if (b && b.s !== 1) guasto(`il programma ${cosa} dentro ${nomeBlocco(b)}, già liberato con free`);
    if (b) guasto(`il programma ${cosa} ${a < b.i ? "prima dell'inizio" : 'oltre la fine'} di ${nomeBlocco(b)}, che è di ${b.d} byte`);
    for (let k = 1; k <= BORDO + 8; k++) {
      if (own[a - k] > 0 && a - k > 0) guasto(`il programma ${cosa} oltre la fine di ${chiama(oggettiVivi[own[a - k]])}`);
      if (own[a + k] > 0) guasto(`il programma ${cosa} prima dell'inizio di ${chiama(oggettiVivi[own[a + k]])}`);
    }
    guasto(`il programma ${cosa} in un punto della memoria che non gli appartiene`);
  }

  function maiScritto(a) {
    const o = oggettiVivi[own[a]];
    if (o.detto) return;                                  // una volta per variabile: il resto ne e' la conseguenza
    o.detto = 1;
    segna('grave', `${o.g === 'b' || o.d > 8 ? 'una parte di ' : ''}${chiama(o)} viene usata prima di ricevere un valore: contiene un numero a caso`);
  }

  // -- leggere e scrivere un tipo --
  const LEGGI = { i1: a => vista.getInt8(a), i11: a => vista.getUint8(a), i2: a => vista.getInt16(a, true), i21: a => vista.getUint16(a, true),
    i4: a => vista.getInt32(a, true), i41: a => vista.getUint32(a, true), i8: a => vista.getBigInt64(a, true), i81: a => vista.getBigUint64(a, true),
    f4: a => vista.getFloat32(a, true), f8: a => vista.getFloat64(a, true), p: a => Number(vista.getBigUint64(a, true)) };
  const SCRIVI = { i1: (a, v) => vista.setInt8(a, v), i2: (a, v) => vista.setInt16(a, v, true), i4: (a, v) => vista.setInt32(a, v, true),
    i8: (a, v) => vista.setBigInt64(a, v, true), f4: (a, v) => vista.setFloat32(a, v, true), f8: (a, v) => vista.setFloat64(a, v, true),
    p: (a, v) => vista.setBigUint64(a, BigInt(v), true) };
  const grezzo = t => LEGGI[t.k === 'p' ? 'p' : t.k + t.n + (t.u ? 1 : '')];

  function lettore(t) {
    const n = dim(t);
    if (t.k === 's') return a => { controlla(a, n); return { b: mem.slice(a, a + n), s: ini.slice(a, a + n) }; };
    const g = grezzo(t);
    return a => { controlla(a, n); if (!ini[a]) maiScritto(a); return g(a); };
  }
  function scrittore(t) {
    const n = dim(t);
    if (t.k === 's') return (a, v) => { controlla(a, n, 1); mem.set(v.b, a); ini.set(v.s, a); };
    const s = SCRIVI[t.k === 'p' ? 'p' : t.k + t.n];
    return (a, v) => { controlla(a, n, 1); s(a, v); ini.fill(1, a, a + n); };
  }

  const taglia = (t, v) => t.n === 4 ? t.u ? v >>> 0 : v | 0 : t.n === 2 ? t.u ? v & 65535 : v << 16 >> 16 : t.u ? v & 255 : v << 24 >> 24;
  const grande = (t, v) => t.u ? BigInt.asUintN(64, v) : BigInt.asIntN(64, v);
  function conversione(a, da) {
    if (a.k === 'v') return () => undefined;
    if (a.k === 's') return v => v;
    if (a.k === 'f') return a.n === 4 ? v => Math.fround(Number(v)) : v => Number(v);
    if (a.k === 'p') {
      if (da.k === 'p' && da.a.k === 'v' && a.a.k !== 'v' && a.a.k !== 'fn') return v => { if (v) tipizza(v, a.a); return v; };
      return v => Number(v);
    }
    if (da.k === 'f') return v => {
      const x = Number.isFinite(v) ? Math.trunc(v) : 0;
      if (a.n === 8) return grande(a, BigInt(x));
      if (a.n === 4 && !a.u && (x > 2147483647 || x < -2147483648)) segna('grave', `${v} non sta in un int`);
      return taglia(a, x);
    };
    if (a.n === 8) return v => grande(a, BigInt(v));
    if (da.k === 'i' && da.n < 8) return da.n === a.n && da.u === a.u ? v => v : v => taglia(a, v);
    return v => taglia(a, Number(BigInt.asIntN(32, BigInt(v))));
  }
  /** Un blocco di malloc prende il tipo del primo puntatore che lo riceve. */
  function tipizza(a, t) {
    const b = oggettiVivi[own[a]];
    if (b?.g === 'b' && b.i === a && (!b.t || dim(t) > dim(b.t)) && dim(t) && dim(t) <= b.d) { b.t = t; b.sporco = 1; epoca++; }
  }

  // -- oggetti in memoria --
  const registraOggetto = o => { o.n = oggettiVivi.push(o) - 1; own.fill(o.n, o.i, o.i + o.d); return o; };
  /** La variabile sparisce, ma il suo posto la ricorda: serve a spiegare chi la usa ancora. */
  function sparisce(o) {
    own.fill(-o.n, o.i, o.i + o.d);
    if (!registra || tagliata) oggettiVivi[o.n] = null;
  }
  function inPila(fr, nome, t, par) {
    const d = dim(t), al = Math.max(allinea(t), 1);
    if (sp - d - BORDO < fondoPila) guasto('le variabili non stanno più nella pila: troppa memoria');
    sp = Math.floor((sp - d - BORDO) / al) * al;
    mem.fill(VUOTO, sp, sp + d);
    ini.fill(0, sp, sp + d);
    return registraOggetto({ g: 'v', i: sp, d, nome, t, par, fr });
  }
  function malloc(d, zero) {
    d = Number(d);
    if (d < 0 || hp + d + 2 * BORDO > fondoPila) return 0;
    const b = { g: 'b', id: blocchi.length, i: hp, d, s: 1, r: rigaOra, t: null, sporco: 1 };
    mem.fill(zero ? 0 : VUOTO, hp, hp + d);
    ini.fill(zero ? 1 : 0, hp, hp + d);
    hp = su(hp + Math.max(d, 1) + BORDO, 16);
    blocchi.push(registraOggetto(b));
    epoca++;
    return b.i;
  }
  function free(a, stato = 1) {
    if (!a) return null;
    const o = oggettiVivi[own[a]], b = o?.g === 'b' && o.i === a ? o : blocchi.find(x => x.i === a);
    if (!b) {
      guasto(o?.g === 'b' ? `free vuole l'indirizzo iniziale di ${nomeBlocco(o)}, non uno in mezzo`
        : o ? `free su ${chiama(o)}, che non viene da malloc` : a >= cimaPila ? 'free su un puntatore mai inizializzato' : 'free su un indirizzo che non viene da malloc');
    }
    if (b.s !== 1) guasto(`free ripetuta: ${nomeBlocco(b)} era già stato liberato alla riga ${b.rf}`);
    b.s = stato === 1 ? 2 : 3;
    b.rf = rigaOra;
    b.sporco = 1;
    own.fill(0, b.i, b.i + b.d);
    epoca++;
    return b;
  }

  // ---- fotografie ----

  function testoIn(a, max) {
    const b = [], o = own[a];
    for (let k = 0; k < max && k < MAX_TESTO; k++) {
      if (!own[a + k] || own[a + k] !== o || !ini[a + k]) return null;
      if (!mem[a + k]) return new TextDecoder().decode(new Uint8Array(b));
      b.push(mem[a + k]);
    }
    return max > MAX_TESTO ? new TextDecoder().decode(new Uint8Array(b)) + '…' : null;
  }
  const numero = (t, v) => t.k === 'f' ? String(+v.toPrecision(t.n === 4 ? 7 : 12)) : t.en && t.en.has(v) ? t.en.get(v)
    : t.n === 1 && !t.u ? `${v} '${carattere(v & 255)}'` : String(v);
  const carattere = c => c >= 32 && c < 127 ? String.fromCharCode(c) : { 0: '\\0', 10: '\\n', 9: '\\t', 13: '\\r' }[c] || '·';

  function valore(t, a) {
    if (t.k === 'a') return schiera(t.a, a, t.n);
    if (t.k === 's') return { k: 's', c: t.c.campi.map(c => [c.nome, valore(c.t, a + c.o)]) };
    const r = { k: t.k === 'p' ? 'p' : 'n', v: '', i: a, d: dim(t) };
    if (t.k === 'p') return puntatore(t, a, r);
    r.v = numero(t, grezzo(t)(a));
    if (!ini[a]) r.x = 1;
    return r;
  }
  function schiera(t, a, n) {
    const d = dim(t), r = { k: 'a', n, i: a, d: d * n, e: [] };
    for (let k = 0; k < Math.min(n, MAX_ELEMENTI); k++) r.e.push(valore(t, a + k * d));
    if (t.k === 'i' && t.n === 1) { const s = testoIn(a, n); if (s !== null) r.t = s; }
    return r;
  }
  function puntatore(t, a, r) {
    const v = Number(vista.getBigUint64(a, true));
    r.v = v ? '0x' + v.toString(16) : 'NULL';
    if (!ini[a]) { r.s = 'incerto'; return r; }
    if (!v) { r.s = 'nullo'; return r; }
    r.a = v;
    if (v < NULLI && (v < 2048 ? v % 16 || !funzioni[v / 16 - 1] : v % 8 || !flussi[(v - 2048) / 8])) { r.s = 'casuale'; return r; }
    if (v < NULLI) {
      const f = flussi[(v - 2048) / 8];
      r.s = v < 2048 ? 'funzione' : 'file';
      r.c = v < 2048 ? funzioni[v / 16 - 1]?.nome : f ? f.nome + (f.chiuso ? ' (chiuso)' : '') : '?';
      return r;
    }
    let o = oggettiVivi[own[v]], b;
    if (own[v] < 0) { r.s = 'morto'; return r; }
    if (o) {
      r.s = o.g === 'b' || o.g === 'v' ? 'vivo' : 'costante';
      r.c = o.g === 'b' ? 'b' + o.id : o.g !== 'v' ? 'k' : o.fr === G ? 'g' : 'f' + o.fr.id;
      if (t.a.k === 'i' && t.a.n === 1) { const s = testoIn(v, o.i + o.d - v); if (s !== null) r.t = s; }
    } else if ((b = blocchi.find(x => v >= x.i && v <= x.i + x.d))) { r.s = b.s === 1 ? 'oltre' : 'libero'; r.c = 'b' + b.id; }
    else if ((o = oggettiVivi[own[v - 1]]) && o.g === 'v') { r.s = 'oltre'; r.c = o.fr === G ? 'g' : 'f' + o.fr.id; }
    else r.s = v >= sp && v < cimaPila ? 'morto' : 'ignoto';
    return r;
  }
  const tieni = o => {
    const s = JSON.stringify(o);
    let i = indice.get(s);
    if (i === undefined) { i = oggetti.push(o) - 1; indice.set(s, i); }
    return i;
  };
  const fotoDi = (x, fai) => { if (x.sporco || x.epoca !== epoca) { x.ix = tieni(fai()); x.sporco = 0; x.epoca = epoca; } return x.ix; };
  const fotoVariabili = x => fotoDi(x, () => ({
    id: x.id, f: x.f,
    v: x.vis.filter((o, k) => !x.vis.some((q, j) => j > k && q.nome === o.nome)).map(o => [o.nome, nomeTipo(o.t), valore(o.t, o.i), o.par ? 1 : 0]),
  }));
  const fotoBlocco = b => fotoDi(b, () => {
    const n = b.t && Math.floor(b.d / dim(b.t));
    const o = { id: b.id, nome: nomeBlocco(b), i: b.i, d: b.d, s: b.s, ty: b.t ? nomeTipo(b.t) : '', r: b.r,
      v: !b.t ? { k: 'b', n: b.d, i: b.i, d: b.d, x: 1 } : n === 1 ? valore(b.t, b.i) : schiera(b.t, b.i, n) };
    if (b.s !== 1) o.rf = b.rf;
    if (b.s === 3) o.nuovo = b.nuovo;
    return o;
  });

  /** La riga r sta per essere eseguita. */
  function passo(r) {
    rigaOra = r;
    if (F) F.riga = r;
    if (++giri > maxGiri) throw new Fermo('Il programma continua a girare senza finire: forse un ciclo non si ferma mai.');
    if (uscita.length > MAX_USCITA) throw new Fermo('Il programma scrive senza fermarsi: forse un ciclo non si ferma mai.');
    if (!registra || tagliata) return;
    if (passi.length >= maxPassi) { tagliata = `L'animazione mostra i primi ${maxPassi} passi.`; return; }      // il programma prosegue, senza fotografie
    if (blocchi.length > maxBlocchi) { tagliata = `L'animazione si ferma quando i blocchi di memoria diventano più di ${maxBlocchi}.`; return; }
    const p = { r, p: pila.map(f => [fotoVariabili(f), f.riga]), b: blocchi.map(fotoBlocco), g: G.vis.length ? fotoVariabili(G) : -1, o: uscita.length };
    const prima = passi.at(-1);
    if (prima && prima.r === r && prima.o === p.o && prima.g === p.g && prima.p.length === p.p.length && prima.b.length === p.b.length &&
      prima.p.every((x, i) => x[0] === p.p[i][0]) && prima.b.every((x, i) => x === p.b[i])) {
      if (giri > 2e5 + passi.length) throw new Fermo(`La riga ${r} si ripete senza cambiare nulla: il ciclo non si ferma mai.`);
      return;
    }
    p.e = prima ? prima.r : 0;
    passi.push(p);
  }

  function invoca(def, args) {
    if (pila.length >= MAX_CHIAMATE) guasto(`${def.nome} continua a chiamare se stessa: la ricorsione non si ferma mai`);
    const prima = F, fr = { id: nFrame++, f: def.nome, v: [], vis: [], riga: def.riga, sporco: 1 };
    const par = def.par.map((p, i) => {
      const o = inPila(fr, p.nome, p.t, 1);
      p.scrivi(o.i, args[i]);
      fr.v[i] = o;
      return o;
    });
    fr.vis.push(...par);
    fr.sporco = 1;
    pila.push(fr);
    F = fr;
    R = undefined;
    epoca++;
    def.corpo();
    const v = R;
    if (v === undefined && def.t.r.k !== 'v' && def.nome !== 'main')
      segna('grave', `${def.nome} finisce senza return: chi la chiama riceve un valore a caso`, { riga: def.fine });
    passo(def.fine);
    pila.pop();
    // Le celle di una funzione finita non si riusano subito, cosi' un puntatore rimasto li' si riconosce.
    // Quando meta' pila e' consumata si torna a riusarle.
    if (sp < cimaPila - PILA / 2) {
      sp = cimaPila;
      for (let k = pila.length - 1; k >= 0 && sp === cimaPila; k--) for (const o of pila[k].v) if (o && o.i < sp) sp = o.i;
    }
    for (const o of fr.v) if (o && own[o.i] === o.n) sparisce(o);
    fr.finita = 1;
    epoca++;
    F = prima;
    if (F) rigaOra = F.riga;
    return v === undefined && def.t.r.k !== 'v' ? def.t.r.n === 8 && def.t.r.k === 'i' ? 0n : def.t.r.k === 's' ? { b: new Uint8Array(dim(def.t.r)).fill(VUOTO), s: new Uint8Array(dim(def.t.r)) } : 0 : v;
  }

  // ---- lettura del programma ----

  let P, i = 0, fun = null, nomiMacro;
  const ambiti = [new Map()], etichette = [new Map()];
  const ORA = () => P[i];
  const e = v => P[i].v === v && P[i].k !== 'str' && !P[i].car;
  const mangia = v => e(v) && (i++, true);
  const scritto = p => p.k === 'eof' ? 'la fine del programma' : p.k === 'str' ? 'un testo' : p.car ? 'un carattere' : `"${p.v}"`;
  const errore = (testo, riga = P[i].r) => { throw new ErroreC(riga, testo); };
  function serve(v, dopo = '') {
    if (mangia(v)) return;
    const prima = P[i - 1];
    if (v === ';') errore(`manca ; alla fine della riga${dopo}`, prima?.r);
    if (v === '}') errore('manca } : una graffa aperta non si chiude', prima?.r);
    errore(`qui serve ${v}${dopo}, invece c'è ${scritto(ORA())}`);
  }
  const cerca = n => { for (let k = ambiti.length - 1; k >= 0; k--) if (ambiti[k].has(n)) return ambiti[k].get(n); };
  const PAROLE_TIPO = new Set('void char short int long float double signed unsigned struct union enum const volatile static extern register auto typedef'.split(' '));
  const inizioTipo = (p = ORA()) => p.k === 'id' && (PAROLE_TIPO.has(p.v) || cerca(p.v)?.k === 't' || p.v === 'FILE' && !cerca('FILE'));

  function specie() {
    const basi = [], r = P[i].r;
    let t = null, classe = '', cost = 0;
    for (; P[i].k === 'id'; i++) {
      const v = P[i].v;
      if (v === 'const') cost = 1;
      else if (v === 'volatile') continue;
      else if (['typedef', 'static', 'extern', 'register', 'auto'].includes(v)) classe = v;
      else if (['void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned'].includes(v)) basi.push(v);
      else if (v === 'struct' || v === 'union') { i++; t = struttura(v === 'union'); i--; }
      else if (v === 'enum') { i++; t = enumera(); i--; }
      else if (!t && !basi.length && cerca(v)?.k === 't') t = cerca(v).t;
      else if (!t && !basi.length && v === 'FILE' && !cerca(v)) { libreria('FILE', P[i].r); t = FILE_T; }
      else break;
    }
    if (basi.length) {
      const c = b => basi.filter(x => x === b).length, u = c('unsigned');
      t = c('void') ? VOID : c('char') ? u ? UCHAR : CHAR : c('short') ? u ? USHORT : SHORT : c('float') ? FLOAT : c('double') ? DOUBLE
        : c('long') ? u ? ULONG : LONG : u ? UINT : INT;
    }
    if (t && cost) t = { ...t, cost: 1 };
    return { t, classe, r };
  }

  function struttura(unione) {
    const r = P[i].r, tag = P[i].k === 'id' && !PAROLE.has(P[i].v) ? P[i++].v : '';
    let c;
    if (!e('{')) {
      if (!tag) errore(`dopo ${unione ? 'union' : 'struct'} va un nome o una graffa`);
      for (let k = etichette.length - 1; k >= 0 && !c; k--) c = etichette[k].get(tag);
      if (!c) { c = { tag, unione, campi: null }; etichette.at(-1).set(tag, c); }
      return { k: 's', c };
    }
    c = tag && etichette.at(-1).get(tag);
    if (c?.campi) errore(`struct ${tag} è definita due volte`, r);
    if (!c) { c = { tag, unione, campi: null }; if (tag) etichette.at(-1).set(tag, c); }
    i++;
    const campi = [];
    let o = 0, al = 1, max = 0;
    while (!e('}')) {
      if (ORA().k === 'eof') serve('}');
      const s = specie();
      if (!s.t) errore(`${scritto(ORA())} non è un tipo conosciuto`);
      do {
        const d = dichiaratore(s.t);
        if (!d.nome) errore('qui manca il nome del campo');
        if (e(':')) errore('i campi di bit (con :) qui non sono gestiti');
        if (d.t.k === 's' && !d.t.c.campi) errore(d.t.c === c ? `una struct non può contenere se stessa: serve un puntatore, "struct ${tag} *${d.nome}"` : `struct ${d.t.c.tag} non è ancora definita`, d.r);
        if (campi.some(x => x.nome === d.nome)) errore(`il campo ${d.nome} è ripetuto`, d.r);
        const a = allinea(d.t);
        o = unione ? 0 : su(o, a);
        campi.push({ nome: d.nome, t: d.t, o });
        al = Math.max(al, a);
        max = Math.max(max, o + dim(d.t));
        o += dim(d.t);
      } while (mangia(','));
      serve(';');
    }
    i++;
    Object.assign(c, { campi, al, n: su(max, al) });
    return { k: 's', c };
  }

  function enumera() {
    const tag = P[i].k === 'id' && !PAROLE.has(P[i].v) ? P[i++].v : '';
    if (!e('{')) {
      for (let k = etichette.length - 1; k >= 0; k--) if (etichette[k].has(tag)) return etichette[k].get(tag);
      errore(`enum ${tag} non è definita`);
    }
    i++;
    const en = new Map(), t = { ...INT, en, nome: ('enum ' + tag).trim() };
    let n = 0;
    while (!e('}')) {
      const p = P[i++];
      if (p.k !== 'id') errore('in enum va una lista di nomi', p.r);
      if (mangia('=')) n = Number(costante(condizionale()));
      if (!en.has(n)) en.set(n, p.v);
      ambiti.at(-1).set(p.v, { k: 'e', v: n++ });
      if (!mangia(',')) break;
    }
    serve('}');
    if (tag) etichette.at(-1).set(tag, t);
    return t;
  }

  function dichiaratore(t) {
    while (mangia('*')) { t = punt(t); while (e('const') || e('volatile')) { if (P[i++].v === 'const') t = { ...t, cost: 1 }; } }
    if (e('(') && (P[i + 1].v === '*' || P[i + 1].v === '(')) {
      const da = i;
      let liv = 0;
      do { if (P[i].k === 'eof') serve(')'); if (e('(')) liv++; if (e(')')) liv--; i++; } while (liv);
      t = code(t);
      const fine = i;
      i = da + 1;
      const d = dichiaratore(t);
      serve(')');
      i = fine;
      return d;
    }
    const p = ORA(), d = { r: p.r };
    if (p.k === 'id' && !PAROLE.has(p.v)) { d.nome = p.v; i++; }
    else if (p.k === 'id') errore(`${p.v} è una parola del C: non può essere un nome`);
    else if (p.k === 'num') errore('un nome non può cominciare con una cifra');
    d.t = code(t);
    return d;
  }
  function code(t) {
    if (mangia('[')) {
      let n;
      if (!e(']')) {
        const x = condizionale();
        if (x.c === undefined) errore('in C89 la dimensione di un array deve essere una costante, non una variabile');
        n = Number(x.c);
        if (n <= 0) errore('la dimensione di un array deve essere maggiore di zero');
      }
      serve(']');
      const a = code(t);
      if (a.k === 'fn') errore('un array di funzioni non esiste');
      return arr(a, n);
    }
    if (mangia('(')) {
      const fn = { k: 'fn', r: t, par: [], altri: false };
      if (mangia(')')) fn.ignoti = 1;
      else if (P[i].k === 'id' && !inizioTipo() && (P[i + 1].v === ',' || P[i + 1].v === ')')) {           // parametri alla vecchia maniera
        fn.vecchi = 1;
        do { fn.par.push({ nome: P[i].v, t: INT, r: P[i].r }); i++; } while (mangia(','));
        serve(')');
      } else {
        do {
          if (mangia('...')) { fn.altri = true; break; }
          const s = specie();
          if (!s.t) errore(`${scritto(ORA())} non è un tipo conosciuto`);
          const d = dichiaratore(s.t);
          if (d.t.k === 'v' && !d.nome) break;
          if (d.t.k === 'v') errore(`il parametro ${d.nome} non può essere void`);
          fn.par.push({ nome: d.nome, t: decade(d.t), r: d.r });
        } while (mangia(','));
        serve(')');
      }
      if (t.k === 'a' || t.k === 'fn') errore('una funzione non può restituire un array');
      return fn;
    }
    return t;
  }
  const decade = t => t.k === 'a' ? punt(t.a) : t.k === 'fn' ? punt(t) : t;

  function libreria(nome, riga) {
    const dove = Object.keys(LIBRERIE).filter(h => LIBRERIE[h].split(' ').includes(nome));
    if (dove.length && !dove.some(h => inclusi.has(h))) avviso(riga, `per usare ${nome} serve #include <${dove[0]}>`);
    return dove.length;
  }

  // -- espressioni: ogni nodo ha il tipo t, come si calcola (f), dove sta (a) e, se e' noto, il valore costante (c) --
  const fisso = (t, v) => ({ t, f: () => v, c: v });
  const costante = x => x.c !== undefined ? x.c : errore('qui serve un valore costante');
  function valoreDi(x) {
    if (x.t.k === 'a') return { t: punt(x.t.a), f: x.a, da: x, nome: x.nome, testo: x.testo };
    if (x.t.k === 'fn') return { t: punt(x.t), f: x.f };
    if (x.f) return x;
    if (x.t.k === 's' && !x.t.c.campi) errore(`struct ${x.t.c.tag} non è definita`);
    const l = lettore(x.t), a = x.a;
    return { t: x.t.en ? x.t : x.t, f: () => l(a()), nome: x.nome, lv: x };
  }
  const zero = x => x.c !== undefined && Number(x.c) === 0 && (x.t.k === 'i' || x.t.k === 'p' && x.t.a.k === 'v');

  /** x diventa di tipo t, come in un'assegnazione. */
  function adatta(t, x, dove, riga) {
    x = valoreDi(x);
    const no = () => errore(`${dove}: serve ${nomeTipo(t)}, ma c'è ${nomeTipo(x.t)}`, riga);
    if (x.t.k === 'v') errore(`${dove}: questa funzione non restituisce niente`, riga);
    if (t.k === 's' || x.t.k === 's') { if (t.k !== 's' || x.t.k !== 's' || t.c !== x.t.c) no(); return x.f; }
    if (t.k === 'p' && x.t.k === 'p') {
      if (t.a.k !== 'v' && x.t.a.k !== 'v' && !stesso(t.a, x.t.a)) avviso(riga, `${dove}: serve ${nomeTipo(t)}, ma c'è ${nomeTipo(x.t)}`);
    } else if (t.k === 'p' && !zero(x)) { if (x.t.k === 'f') no(); avviso(riga, dove.startsWith('in ') ? `${dove} serve un indirizzo, ma c'è un numero` : `${dove}: serve un indirizzo, ma c'è un numero`); }
    else if (t.k !== 'p' && x.t.k === 'p') { if (t.k === 'f') no(); avviso(riga, `${dove}: un puntatore finisce in una variabile ${nomeTipo(t)}`); }
    if (x.c !== undefined) { const v = conversione(t, x.t)(x.c); return () => v; }
    if (stesso(t, x.t) && numerico(t)) return x.f;
    const c = conversione(t, x.t), f = x.f;
    return () => c(f());
  }

  function aritmetica(op, t) {
    const dz = b => { if (b == 0) guasto(op === '%' ? 'resto di una divisione per zero' : 'divisione per zero'); };
    if (t.k === 'f') {
      const r = t.n === 4 ? Math.fround : x => x;
      return { '+': (a, b) => r(a + b), '-': (a, b) => r(a - b), '*': (a, b) => r(a * b), '/': (a, b) => r(a / b) }[op];
    }
    if (t.n === 8) {
      const g = v => grande(t, v);
      return { '+': (a, b) => g(a + b), '-': (a, b) => g(a - b), '*': (a, b) => g(a * b), '/': (a, b) => { dz(b); return g(a / b); }, '%': (a, b) => { dz(b); return a % b; },
        '&': (a, b) => a & b, '|': (a, b) => a | b, '^': (a, b) => a ^ b, '<<': (a, b) => g(a << BigInt(b)), '>>': (a, b) => a >> BigInt(b) }[op];
    }
    const c = t.u ? v => v >>> 0 : v => v | 0;
    const stretto = t.u ? f => f : f => (a, b) => {
      const v = f(a, b);
      if (v > 2147483647 || v < -2147483648) { segna('grave', `il risultato ${v} è troppo grande per un int`); return op === '*' ? Math.imul(a, b) : v | 0; }
      return v;
    };
    return { '+': t.u ? (a, b) => c(a + b) : stretto((a, b) => a + b), '-': t.u ? (a, b) => c(a - b) : stretto((a, b) => a - b),
      '*': t.u ? (a, b) => Math.imul(a, b) >>> 0 : stretto((a, b) => a * b), '/': (a, b) => { dz(b); return c(a / b); }, '%': (a, b) => { dz(b); return c(a % b); },
      '&': (a, b) => c(a & b), '|': (a, b) => c(a | b), '^': (a, b) => c(a ^ b), '<<': (a, b) => c(a << Number(b)), '>>': (a, b) => t.u ? a >>> Number(b) : a >> Number(b) }[op];
  }
  const piega = (n, ...da) => { if (da.every(x => x.c !== undefined)) { try { n.c = n.f(); } catch (err) { if (!(err instanceof Guasto)) throw err; } } return n; };

  function binario(op, x, y, r) {
    x = valoreDi(x); y = valoreDi(y);
    const no = () => errore(`${op} non si può fare tra ${nomeTipo(x.t)} e ${nomeTipo(y.t)}`, r);
    if (op === '&&' || op === '||') {
      if (!scalare(x.t) || !scalare(y.t)) no();
      const f = x.f, g = y.f;
      return piega({ t: INT, f: op === '&&' ? () => f() != 0 && g() != 0 ? 1 : 0 : () => f() != 0 || g() != 0 ? 1 : 0, conf: 1 }, x, y);
    }
    if (['==', '!=', '<', '>', '<=', '>='].includes(op)) {
      const C = { '==': (a, b) => +(a === b), '!=': (a, b) => +(a !== b), '<': (a, b) => +(a < b), '>': (a, b) => +(a > b), '<=': (a, b) => +(a <= b), '>=': (a, b) => +(a >= b) }[op];
      let f = x.f, g = y.f;
      if (numerico(x.t) && numerico(y.t)) {
        const t = comune(x.t, y.t), p = conversione(t, x.t), q = conversione(t, y.t);
        if (x.conf && '<><=>='.includes(op) && op !== '==') avviso(r, `${op} confronta con il risultato di un altro confronto, che è 0 o 1: "a < b < c" in C non funziona`);
        return piega({ t: INT, f: () => C(p(f()), q(g())), conf: 1 }, x, y);
      }
      if (x.t.k === 'p' && (y.t.k === 'p' || zero(y)) || y.t.k === 'p' && zero(x)) {
        if (x.testo || y.testo) avviso(r, 'così si confrontano gli indirizzi di due testi, non le lettere: serve strcmp');
        return { t: INT, f: () => C(Number(f()), Number(g())), conf: 1 };
      }
      if (x.t.k === 's' || y.t.k === 's') errore('due struct non si confrontano con un operatore: si confrontano i campi', r);
      if (scalare(x.t) && scalare(y.t)) {
        avviso(r, x.testo || y.testo ? "si confronta un carattere con un testo: per un carattere servono gli apici ''" : 'si confronta un puntatore con un numero');
        return { t: INT, f: () => C(Number(f()), Number(g())), conf: 1 };
      }
      no();
    }
    if (op === '+' || op === '-') {
      if (x.t.k === 'i' && y.t.k === 'p' && op === '+') [x, y] = [y, x];
      if (x.t.k === 'p') {
        const d = x.t.a.k === 'fn' || x.t.a.k === 'v' ? 1 : dim(x.t.a), f = x.f, g = y.f;
        if (x.t.a.k === 's' && !x.t.a.c.campi) errore(`struct ${x.t.a.c.tag} non è definita`, r);
        if (y.t.k === 'i') return { t: x.t, f: op === '+' ? () => f() + Number(g()) * d : () => f() - Number(g()) * d };
        if (op === '-' && y.t.k === 'p') { if (!stesso(x.t.a, y.t.a)) no(); return { t: LONG, f: () => BigInt(Math.trunc((f() - g()) / d)) }; }
        no();
      }
    }
    if (!numerico(x.t) || !numerico(y.t)) no();
    if (op === '%' && (x.t.k === 'f' || y.t.k === 'f')) errore('% funziona solo tra interi', r);
    if (['&', '|', '^', '<<', '>>'].includes(op) && (x.t.k === 'f' || y.t.k === 'f')) no();
    const t = op === '<<' || op === '>>' ? promosso(x.t) : comune(x.t, y.t), p = conversione(t, x.t), f = x.f, g = y.f;
    const q = op === '<<' || op === '>>' ? v => v : conversione(t, y.t), z = aritmetica(op, t);
    return piega({ t, f: () => { const a = p(f()); return z(a, q(g())); } }, x, y);
  }

  const modificabile = (x, r) => {
    if (x.t.k === 'a') errore(`${x.nome || 'questo'} è un array: non si può assegnare tutto insieme${x.t.a.n === 1 ? ', serve strcpy' : ', si copia elemento per elemento'}`, r);
    if (!x.a || x.t.k === 'fn') errore('a sinistra di = serve una variabile', r);
    if (x.t.cost) errore(`${x.nome || 'questa variabile'} è const: non si può cambiare`, r);
  };
  function assegna(x, op, y, r) {
    modificabile(x, r);
    const a = x.a, s = scrittore(x.t);
    if (op === '=') {
      const f = adatta(x.t, y, `in ${x.nome || 'questa assegnazione'}`, r);
      return { t: x.t, f: () => { const v = f(); s(a(), v); return v; }, fa: 1, ass: 1 };
    }
    const l = lettore(x.t);
    let qui;
    const z = binario(op.slice(0, -1), { t: x.t, f: () => l(qui), nome: x.nome }, y, r), c = conversione(x.t, z.t), f = z.f;
    return { t: x.t, f: () => { const b = a(); qui = b; const v = c(f()); s(b, v); return v; }, fa: 1 };
  }
  function incrementa(x, seg, dopo, r) {
    modificabile(x, r);
    if (!scalare(x.t)) errore(`${seg}${seg} vuole un numero o un puntatore`, r);
    const l = lettore(x.t), s = scrittore(x.t), a = x.a, d = x.t.k === 'p' ? dim(x.t.a) : 1;
    const uno = x.t.k === 'p' ? (v => seg === '+' ? v + d : v - d)
      : ((c, z, p) => v => c(z(p(v), x.t.n === 8 && x.t.k === 'i' ? 1n : 1)))(conversione(x.t, promosso(x.t)), aritmetica(seg, promosso(x.t)), conversione(promosso(x.t), x.t));
    return { t: x.t, f: () => { const b = a(), v = l(b), w = uno(v); s(b, w); return dopo ? v : w; }, fa: 1 };
  }

  function espressione() {
    let x = assegnazione();
    while (e(',')) { i++; const y = valoreDi(assegnazione()), f = valoreDi(x).f, g = y.f; x = { t: y.t, f: () => { f(); return g(); }, fa: 1 }; }
    return x;
  }
  function assegnazione() {
    const x = condizionale(), p = ORA();
    if (p.k === 'op' && /^([-+*\/%&|^]|<<|>>)?=$/.test(p.v)) { i++; return assegna(x, p.v, assegnazione(), p.r); }
    return x;
  }
  function condizionale() {
    const x = livello(0), r = ORA().r;
    if (!mangia('?')) return x;
    const a = valoreDi(espressione());
    serve(':');
    const b = valoreDi(condizionale()), c = verita(x, r);
    const t = numerico(a.t) && numerico(b.t) ? comune(a.t, b.t) : a.t.k === 'p' && (b.t.k === 'p' || zero(b)) ? zero(a) ? b.t : a.t : b.t.k === 'p' && zero(a) ? b.t : a.t;
    if (t.k === 'v') { const f = a.f, g = b.f; return { t, f: () => { c() ? f() : g(); }, fa: 1 }; }
    const f = adatta(t, a, 'in ? :', r), g = adatta(t, b, 'in ? :', r);
    return piega({ t, f: () => c() ? f() : g() }, x, a, b);
  }
  const LIVELLI = [['||'], ['&&'], ['|'], ['^'], ['&'], ['==', '!='], ['<', '>', '<=', '>='], ['<<', '>>'], ['+', '-'], ['*', '/', '%']];
  function livello(n) {
    if (n === LIVELLI.length) return unario();
    let x = livello(n + 1);
    while (P[i].k === 'op' && LIVELLI[n].includes(P[i].v)) { const p = P[i++]; x = binario(p.v, x, livello(n + 1), p.r); }
    return x;
  }
  /** Una condizione: vero o falso. */
  function verita(x, r) {
    if (x.ass && !x.tonde) avviso(r, 'qui c\'è = (assegna), non == (confronta)');
    x = valoreDi(x);
    if (!scalare(x.t)) errore('questa condizione non è né vera né falsa', r);
    const f = x.f;
    return () => f() != 0;
  }

  function tipoTraTonde() {
    const s = specie(), d = dichiaratore(s.t);
    if (d.nome) errore('tra le tonde ci va solo un tipo', d.r);
    serve(')');
    return d.t;
  }
  function unario() {
    const p = ORA(), r = p.r;
    if (p.k === 'id' && p.v === 'sizeof') {
      i++;
      let t;
      if (e('(') && inizioTipo(P[i + 1])) { i++; t = tipoTraTonde(); } else t = unario().t;
      if (t.k === 's' && !t.c.campi) errore(`${nomeTipo(t)} non è definita`, r);
      return fisso(ULONG, BigInt(dim(t)));
    }
    if (p.k !== 'op') return dopo(primario());
    if (p.v === '(' && inizioTipo(P[i + 1])) {
      i++;
      const t = tipoTraTonde(), x = valoreDi(unario());
      if (t.k === 'v') return { t, f: () => { x.f(); } };
      if (!scalare(t) || !scalare(x.t) || t.k === 'f' && x.t.k === 'p' || t.k === 'p' && x.t.k === 'f') errore(`non si può trasformare ${nomeTipo(x.t)} in ${nomeTipo(t)}`, r);
      const c = conversione(t, x.t), f = x.f;
      return piega({ t: { ...t, cost: 0 }, f: () => c(f()) }, x);
    }
    if (p.v === '++' || p.v === '--') { i++; return incrementa(unario(), p.v[0], false, r); }
    if (p.v === '&') {
      i++;
      const x = unario();
      if (x.t.k === 'fn') return { t: punt(x.t), f: x.f };
      if (!x.a) errore('& vuole una variabile', r);
      return { t: punt(x.t), f: x.aLargo || x.a, di: x.nome };
    }
    if (p.v === '*') {
      i++;
      const x = valoreDi(unario());
      if (x.t.k !== 'p') errore(`* vuole un puntatore, ma ${x.nome ? x.nome + ' è' : 'questo è'} ${nomeTipo(x.t)}`, r);
      if (x.t.a.k === 'v') errore('un void * non si può seguire con *: prima va convertito', r);
      if (x.t.a.k === 'fn') return { t: x.t.a, f: x.f };
      return { t: x.t.a, a: x.f, nome: x.nome && '*' + x.nome };
    }
    if (['-', '+', '!', '~'].includes(p.v)) {
      i++;
      const x = valoreDi(unario()), f = x.f;
      if (p.v === '!') { if (!scalare(x.t)) errore('! vuole un numero o un puntatore', r); return piega({ t: INT, f: () => f() == 0 ? 1 : 0, conf: 1 }, x); }
      if (!numerico(x.t) || p.v === '~' && x.t.k === 'f') errore(`${p.v} vuole un numero`, r);
      const t = promosso(x.t), c = conversione(t, x.t);
      if (p.v === '+') return piega({ t, f: () => c(f()) }, x);
      const g = t.k === 'f' ? v => v : t.n === 8 ? v => grande(t, v) : v => taglia(t, v);
      return piega({ t, f: p.v === '-' ? () => g(-c(f())) : () => g(~c(f())) }, x);
    }
    return dopo(primario());
  }

  function primario() {
    const p = P[i++];
    if (p.k === 'num') return { ...fisso(p.t, p.n), car: p.car };
    if (p.k === 'str') {
      const b = [...p.b];
      while (P[i].k === 'str') b.push(...P[i++].b);
      const t = arr(CHAR, b.length + 1), a = statici;
      statici = su(statici + b.length + 1 + BORDO, 8);
      avvio.unshift(() => { mem.set(b, a); ini.fill(1, a, a + b.length + 1); registraOggetto({ g: 'l', i: a, d: b.length + 1 }); });
      return { t, a: () => a, testo: b, b };
    }
    if (p.v === '(' && p.k === 'op') { const x = espressione(); serve(')'); return { ...x, tonde: 1 }; }
    if (p.k !== 'id' || PAROLE.has(p.v)) { i--; errore(p.k === 'eof' ? 'il programma finisce a metà' : `qui non ci va ${scritto(p)}`); }
    const s = cerca(p.v);
    if (s?.k === 'e') return fisso(INT, s.v);
    if (s?.k === 'v') return s.i !== undefined ? { t: s.t, a: () => s.i, nome: p.v } : { t: s.t, a: () => F.v[s.loc].i, nome: p.v };
    if (s?.k === 'f') return { t: s.t, f: () => s.ind, sim: s, nome: p.v };
    if (s?.k === 't') errore(`${p.v} è un tipo, non una variabile`, p.r);
    if (COSTANTI[p.v] && libreria(p.v, p.r)) return fisso(...COSTANTI[p.v]);
    if (['stdin', 'stdout', 'stderr'].includes(p.v)) { libreria(p.v, p.r); const v = 2048 + 8 * ['stdin', 'stdout', 'stderr'].indexOf(p.v); return { t: PFILE, f: () => v }; }
    if (FUNZIONI[p.v]) { libreria(p.v, p.r); return { t: { k: 'fn', r: FUNZIONI[p.v][0] }, lib: FUNZIONI[p.v], nome: p.v }; }
    if (e('(')) errore(P.slice(i).some((q, k) => q.v === p.v && q.k === 'id' && P[i + k + 1]?.v === '(' && ['id', 'op'].includes(P[i + k - 1]?.k) && P[i + k - 1].r === q.r && (inizioTipo(P[i + k - 1]) || P[i + k - 1].v === '*'))
      ? `${p.v} è usata prima di essere dichiarata: scrivila più in alto o mettici il prototipo` : `la funzione ${p.v} non esiste`, p.r);
    errore(e(p.v) || P[i].k === 'id' ? `${p.v} non è un tipo conosciuto` : `${p.v} non è dichiarata`, p.r);
  }

  function dopo(x) {
    for (;;) {
      const p = ORA(), r = p.r;
      if (p.k !== 'op') return x;
      if (p.v === '[') {
        i++;
        const y = valoreDi(espressione());
        serve(']');
        const v = valoreDi(x);
        if (v.t.k === 'i' && y.t.k === 'p') { const z = binario('+', y, v, r); x = { t: z.t.a, a: z.f }; continue; }
        if (v.t.k !== 'p') errore(`${x.nome || 'questo'} non è un array`, r);
        if (y.t.k !== 'i') errore('l\'indice di un array deve essere un intero', r);
        if (v.t.a.k === 's' && !v.t.a.c.campi || v.t.a.k === 'v') errore('questo puntatore non ha un tipo completo', r);
        const d = dim(v.t.a), b = v.f, k = y.f, n = x.t.k === 'a' ? x.t.n : undefined, nome = x.nome;
        const dentro = largo => n === undefined ? () => pieno(b()) + Number(k()) * d : () => {
          const j = Number(k());
          if (j < 0 || j >= n + largo) guasto(`l'indice ${j} è fuori da ${nome || "questo array"}, che ha ${n} elementi (da 0 a ${n - 1})`);
          return b() + j * d;
        };
        x = { t: v.t.a, a: dentro(0), aLargo: dentro(1), nome: nome && `${nome}[${y.c !== undefined ? y.c : y.nome || '…'}]` };
      } else if (p.v === '(') { i++; x = chiamata(x, r); }
      else if (p.v === '.' || p.v === '->') {
        i++;
        const c = P[i++], fr = p.v === '->', v = fr ? valoreDi(x) : x, s = fr ? v.t.a : v.t;
        if (fr && v.t.k !== 'p') errore(`-> vuole un puntatore a struct; ${x.nome || 'questa'} ${v.t.k === 's' ? 'è una struct: serve il punto' : 'non lo è'}`, r);
        if (s.k !== 's') errore(!fr && s.k === 'p' && s.a.k === 's' ? `${x.nome || 'questo'} è un puntatore: serve -> invece del punto` : `${x.nome || 'questa variabile'} non è una struct`, r);
        if (!s.c.campi) errore(s.c.opaco ? 'i campi di FILE non si usano' : `${nomeTipo(s)} non è definita`, r);
        const q = s.c.campi.find(z => z.nome === c.v);
        if (!q) errore(`${nomeTipo(s)} non ha un campo ${c.v}`, c.r);
        let a = fr ? (g => () => pieno(g()))(v.f) : v.a;
        if (!a) {                                         // una struct appena restituita: le si da' un posto provvisorio
          const t = statici, f = v.f, n = dim(s);
          statici = su(statici + n + BORDO, 16);
          avvio.push(() => registraOggetto({ g: 't', i: t, d: n, nome: 'la struct restituita' }));
          a = () => { const z = f(); mem.set(z.b, t); ini.set(z.s, t); return t; };
        }
        const o = q.o;
        x = { t: s.cost ? { ...q.t, cost: 1 } : q.t, a: o ? () => a() + o : a, nome: x.nome ? x.nome + p.v + c.v : c.v };
      } else if (p.v === '++' || p.v === '--') { i++; x = incrementa(x, p.v[0], true, r); }
      else return x;
    }
  }

  function chiamata(x, r) {
    const arg = [];
    if (!e(')')) do arg.push(valoreDi(assegnazione())); while (mangia(','));
    serve(')');
    if (x.lib) return diLibreria(x, arg, r);
    let t = x.t;
    if (t.k === 'p' && t.a.k === 'fn') { t = t.a; x = valoreDi(x); }
    if (t.k !== 'fn') errore(`${x.nome || 'questa'} non è una funzione`, r);
    const n = t.par.length, nome = x.nome || 'la funzione';
    if (!t.ignoti && !t.vecchi && (arg.length < n || arg.length > n && !t.altri)) errore(`${nome} vuole ${n} ${n === 1 ? 'argomento' : 'argomenti'}, ma ne riceve ${arg.length}`, r);
    if (x.sim && t.ignoti && x.sim.def && x.sim.def.par.length !== arg.length) errore(`${nome} vuole ${x.sim.def.par.length} argomenti, ma ne riceve ${arg.length}`, r);
    const f = arg.map((y, k) => k < n ? adatta(t.par[k].t, y, `argomento ${k + 1} di ${nome}`, r) : y.f), s = x.sim, ind = x.f;
    return { t: t.r, f: s ? () => invoca(s.def, f.map(g => g())) : () => {
      const a = ind(), d = funzioni[a / 16 - 1];
      if (!a || !d) guasto(a ? 'questo puntatore non indica una funzione' : 'il programma chiama una funzione con un puntatore NULL');
      return invoca(d.def, f.map(g => g()));
    }, fa: 1 };
  }

  // ---- libreria ----

  const bytes = a => { const b = []; for (let k = a; ; k++) { controlla(k, 1); if (!ini[k]) maiScritto(k); if (!mem[k]) return b; b.push(mem[k]); } };
  const testo = a => new TextDecoder().decode(new Uint8Array(bytes(a)));
  const metti = (a, b) => { for (let k = 0; k < b.length; k++) { controlla(a + k, 1, 1); mem[a + k] = b[k]; ini[a + k] = 1; } };
  const vuoto = c => c === 32 || c >= 9 && c <= 13;
  flussi.push({ nome: 'stdin', d: byteDi(ingresso), p: 0, r: 1 }, { nome: 'stdout', d: uscita, w: 1 }, { nome: 'stderr', d: erroreStd, w: 1 });
  for (const n in file) dischi.set(n, typeof file[n] === 'string' ? byteDi(file[n]) : Array.from(file[n]));

  function flusso(a, perche) {
    if (!a) guasto('il file non è aperto: il puntatore vale NULL, quindi fopen non è riuscita');
    const f = flussi[(a - 2048) / 8];
    if (!f) guasto('questo puntatore non indica un file aperto');
    if (f.chiuso) guasto(`${f.nome} è già stato chiuso con fclose`);
    if (perche === 'r' && !f.r) guasto(`${f.nome} è aperto solo per scrivere, non si può leggere`);
    if (perche === 'w' && !f.w) guasto(`${f.nome} è aperto solo per leggere, non si può scrivere`);
    return f;
  }
  const scriviSu = (f, b) => { if (f.p === undefined) { for (const c of b) f.d.push(c); return; } if (f.aggiungi) f.p = f.d.length; for (const c of b) f.d[f.p++] = c; };
  const finito = f => { f.eof = 1; if (f.nome === 'stdin' && !f.detto) { f.detto = 1; segna('mite', 'il programma chiede altri dati da tastiera, ma quelli che hai scritto sono finiti'); } };
  const prendi = f => f.p < f.d.length ? f.d[f.p++] : (finito(f), -1);

  function esponente(v, p) { return v.toExponential(p).replace(/e([-+])(\d)$/, 'e$10$2'); }
  function esatto(v, p) {                                 // toFixed sbaglia oltre 1e21 e arrotonda bene solo fin la'
    if (!Number.isFinite(v)) return Number.isNaN(v) ? 'nan' : v < 0 ? '-inf' : 'inf';
    // il C arrotonda la meta' esatta verso la cifra pari, toFixed sempre in su
    const lungo = Math.abs(v) < 1e21 && p < 40 ? v.toFixed(p + 60) : '', tronco = lungo.slice(0, p ? -60 : -61);
    if (/^50*$/.test(lungo.slice(-60)) && '02468'.includes(tronco.at(-1))) return tronco;
    return Math.abs(v) < 1e21 ? (Object.is(v, -0) || v < 0 && !v.toFixed(p).startsWith('-') ? '-' : '') + v.toFixed(p) : BigInt(v) + (p ? '.' + '0'.repeat(p) : '');
  }
  function componi(fmt, arg) {
    const out = [];
    let n = 0;
    for (let k = 0; k < fmt.length; k++) {
      if (fmt[k] !== 37) { out.push(fmt[k]); continue; }
      const m = /^([-+ 0#]*)(\*|\d+)?(?:\.(\*|\d*))?([hlL]*)(.)/s.exec(String.fromCharCode(...fmt.slice(k + 1, k + 24)));
      if (!m) break;
      k += m[0].length;
      if (m[5] === '%') { out.push(37); continue; }
      const prossimo = () => { if (n >= arg.length) guasto(`printf: nel testo ci sono più % che valori`); return arg[n++].f(); };
      let larg = m[2] === '*' ? Number(prossimo()) : +(m[2] || 0), prec = m[3] === undefined ? -1 : m[3] === '*' ? Number(prossimo()) : +m[3];
      const sin = m[1].includes('-') || larg < 0, v = prossimo(), c = m[5];
      larg = Math.abs(larg);
      let s, b;
      const l8 = m[4].includes('l');
      if (c === 'd' || c === 'i') s = String(l8 ? BigInt.asIntN(64, BigInt(v)) : BigInt.asIntN(32, BigInt(v)));
      else if ('uxXo'.includes(c)) { s = BigInt.asUintN(l8 ? 64 : 32, BigInt(v)).toString({ u: 10, x: 16, X: 16, o: 8 }[c]); if (c === 'X') s = s.toUpperCase(); if (m[1].includes('#') && v) s = { x: '0x', X: '0X', o: '0', u: '' }[c] + s; }
      else if (c === 'c') b = [Number(v) & 255];
      else if (c === 's') { if (!v) guasto('printf con %s ha ricevuto NULL'); b = bytes(v); if (prec >= 0) b = b.slice(0, prec); }
      else if (c === 'p') s = v ? '0x' + v.toString(16) : '(nil)';
      else if (c === 'f') s = esatto(v, prec < 0 ? 6 : prec);
      else if (c === 'e' || c === 'E') { s = Number.isFinite(v) ? esponente(v, prec < 0 ? 6 : prec) : esatto(v); if (c === 'E') s = s.toUpperCase(); }
      else if (c === 'g' || c === 'G') {
        const p = prec < 0 ? 6 : prec || 1, x = v && Number.isFinite(v) ? +v.toExponential(p - 1).split('e')[1] : 0;
        s = !Number.isFinite(v) ? esatto(v) : x < -4 || x >= p ? esponente(v, p - 1).replace(/\.?0+e/, 'e') : esatto(v, p - 1 - x).replace(/(\.\d*?)0+$/, '$1').replace(/\.$/, '');
        if (c === 'G') s = s.toUpperCase();
      } else guasto(`%${c} non esiste`);
      if (s !== undefined) {
        if ('diuxXo'.includes(c) && prec >= 0) s = s.replace(/\d.*/, z => z.padStart(prec, '0'));
        if ('dieEfgG'.includes(c) && s[0] !== '-') s = (m[1].includes('+') ? '+' : m[1].includes(' ') ? ' ' : '') + s;
        if (m[1].includes('0') && !sin && !('diuxXo'.includes(c) && prec >= 0)) { const g = /^[-+ ]/.test(s) ? 1 : 0; s = s.slice(0, g) + s.slice(g).padStart(larg - g, '0'); }
        b = byteDi(s);
      }
      const buco = Array(Math.max(0, larg - b.length)).fill(32);
      out.push(...(sin ? [...b, ...buco] : [...buco, ...b]));
    }
    return out;
  }
  const decimale = /^[-+]?(\d+\.?\d*([eE][-+]?\d+)?|\.\d+([eE][-+]?\d+)?)/;

  function leggiFormato(f, fmt, arg) {
    let fatti = 0, n = 0;
    const salta = () => { while (f.p < f.d.length && vuoto(f.d[f.p])) f.p++; };
    const dove = () => { if (n >= arg.length) guasto('scanf: nel testo ci sono più % che variabili'); return arg[n++].f(); };
    const finita = () => { if (f.p < f.d.length) return false; finito(f); return true; };
    for (let k = 0; k < fmt.length; k++) {
      const c = fmt[k];
      if (vuoto(c)) { salta(); continue; }
      if (c !== 37) { if (finita()) return fatti || -1; if (f.d[f.p] !== c) return fatti; f.p++; continue; }
      const m = /^(\*)?(\d+)?([hlL]*)(\[\^?\]?[^\]]*\]|.)/s.exec(String.fromCharCode(...fmt.slice(k + 1)));
      if (!m) break;
      k += m[0].length;
      const larg = +(m[2] || 0), q = m[4], l8 = m[3].includes('l');
      if (q === '%') { salta(); if (finita()) return fatti || -1; if (f.d[f.p] !== 37) return fatti; f.p++; continue; }
      if (q === 'n') { const a = dove(); scrittore(INT)(a, f.p); continue; }
      if (q !== 'c' && q[0] !== '[') salta();
      if (finita()) return fatti || -1;
      if (q === 'c') {
        const b = f.d.slice(f.p, f.p + (larg || 1));
        f.p += b.length;
        if (!m[1]) { metti(dove(), b); fatti++; }
      } else if (q === 's' || q[0] === '[') {
        let ok = x => !vuoto(x);
        if (q[0] === '[') {
          const neg = q[1] === '^', z = q.slice(neg ? 2 : 1, -1), set = new Set();
          for (let j = 0; j < z.length; j++)
            if (z[j + 1] === '-' && j + 2 < z.length) { for (let x = z.charCodeAt(j); x <= z.charCodeAt(j + 2); x++) set.add(x); j += 2; } else set.add(z.charCodeAt(j));
          ok = x => set.has(x) !== neg;
        }
        const b = [];
        while (f.p < f.d.length && ok(f.d[f.p]) && (!larg || b.length < larg)) b.push(f.d[f.p++]);
        if (f.p >= f.d.length) f.eof = 1;
        if (!b.length) return fatti;
        if (!m[1]) { metti(dove(), [...b, 0]); fatti++; }
      } else {
        const s = String.fromCharCode(...f.d.slice(f.p, f.p + (larg || 60)));
        const z = ('dui'.includes(q) ? q === 'i' ? /^[-+]?(0[xX][0-9a-fA-F]+|\d+)/ : /^[-+]?\d+/ : 'xX'.includes(q) ? /^[-+]?(0[xX])?[0-9a-fA-F]+/ : q === 'o' ? /^[-+]?[0-7]+/ : 'feEgG'.includes(q) ? decimale : guasto(`scanf: %${q} non esiste`)).exec(s);
        if (!z) return fatti;
        f.p += z[0].length;
        if (f.p >= f.d.length) f.eof = 1;
        if (m[1]) continue;
        const a = dove();
        if ('feEgG'.includes(q)) { const t = l8 ? DOUBLE : FLOAT; scrittore(t)(a, conversione(t, DOUBLE)(parseFloat(z[0]))); }
        else {
          const neg = z[0][0] === '-', cif = z[0].replace(/^[-+]/, ''), base = 'xX'.includes(q) ? '0x' : q === 'o' ? '0o' : '';
          let v = BigInt(/^0[xX]/.test(cif) ? cif : q === 'i' && /^0\d/.test(cif) ? '0o' + cif.slice(1) : base + cif);
          if (neg) v = -v;
          const t = l8 ? LONG : m[3].includes('h') ? SHORT : INT;
          scrittore(t)(a, conversione(t, LONG)(v));
        }
        fatti++;
      }
    }
    return fatti;
  }

  /** Con un testo scritto tra virgolette si controlla gia' prima di partire che % e valori vadano d'accordo. */
  function controllaFormato(nome, fmt, arg, legge, r) {
    const re = /%([-+ 0#]*)(\*|\d+)?(?:\.(\*|\d*))?([hlL]*)(\[\^?\]?[^\]]*\]|.)/gs, s = String.fromCharCode(...fmt);
    let m, n = 0;
    while ((m = re.exec(s))) {
      const c = m[5];
      if (c === '%') continue;
      if (legge && m[2] === '*') continue;
      if (!legge) for (const z of [m[2], m[3]]) if (z === '*') n++;
      const y = arg[n++], segno = `%${m[4]}${c}`;
      if (!y) errore(`${nome}: manca il valore per ${segno}`, r);
      const t = y.t, l = m[4].includes('l');
      if (legge) {
        if (t.k !== 'p') errore(y.nome ? `${nome}: davanti a ${y.nome} manca &` : `${nome}: qui serve l'indirizzo di una variabile`, r);
        const q = t.a, vuole = 'diuxXo'.includes(c) ? l ? 'i8' : m[4].includes('h') ? 'i2' : 'i4' : 'feEgG'.includes(c) ? l ? 'f8' : 'f4' : 'i1';
        if (q.k + q.n !== vuole) errore(`${nome}: ${segno} non va bene per ${nomeTipo(q)}` + (q.k === 'f' && q.n === 8 ? ': per un double serve %lf' : q.k === 'f' ? ': per un float serve %f' : q.k === 'i' && q.n === 4 ? ': per un int serve %d' : q.k === 'i' && q.n === 1 ? ': per un char serve %c, per un testo %s' : ''), r);
      } else {
        const ok = 'diuxXo'.includes(c) ? t.k === 'i' : 'feEgG'.includes(c) ? t.k === 'f' : c === 'c' ? t.k === 'i' : c === 's' ? t.k === 'p' && t.a.k === 'i' && t.a.n === 1 : c === 'p' ? t.k === 'p' : errore(`${nome}: ${segno} non esiste`, r);
        if (!ok) errore(`${nome}: ${segno} non va bene per ${y.nome || 'questo valore'}, che è ${nomeTipo(t)}`, r);
        if ('diuxXo'.includes(c) && l !== (t.n === 8)) avviso(r, `${nome}: ${segno} non corrisponde a ${nomeTipo(t)}${t.n === 8 ? ': serve %l' + c : ''}`);
      }
    }
    if (arg.length > n) avviso(r, `${nome}: ci sono più valori che %`);
  }

  const cmp = (a, b, n = Infinity) => {
    for (let k = 0; k < n; k++) {
      controlla(a + k, 1); controlla(b + k, 1);
      if (!ini[a + k]) maiScritto(a + k);
      if (!ini[b + k]) maiScritto(b + k);
      if (mem[a + k] !== mem[b + k]) return mem[a + k] < mem[b + k] ? -1 : 1;
      if (!mem[a + k]) return 0;
    }
    return 0;
  };
  const copia = (a, b, n) => { if (!n) return a; for (let k = 0; k < n; k++) { controlla(b + k, 1); controlla(a + k, 1, 1); } mem.copyWithin(a, b, b + n); ini.copyWithin(a, b, b + n); return a; };
  const trova = (a, c, ultimo) => { const b = [...bytes(a), 0]; const k = ultimo ? b.lastIndexOf(c & 255) : b.indexOf(c & 255); return k < 0 ? 0 : a + k; };
  let seme = 1;
  const lettera = f => [INT, [INT], c => f(String.fromCharCode(c & 255)) ? 1 : 0], mate = f => [DOUBLE, [DOUBLE], f];
  const leggiBlocco = (a, d, n, f) => {                   // fread e fwrite lavorano a elementi interi
    d = Number(d); n = Number(n);
    let fatti = 0;
    for (; d && fatti < n; fatti++) {
      if (f.d.length - f.p < d) { const r = f.d.slice(f.p); metti(a + fatti * d, r); f.p = f.d.length; f.eof = 1; break; }
      metti(a + fatti * d, f.d.slice(f.p, f.p + d));
      f.p += d;
    }
    return BigInt(fatti);
  };
  // nome: [tipo restituito, parametri, funzione]; 'f' = testo con i %, '...' = altri argomenti
  const FUNZIONI = {
    printf: [INT, ['f', '...'], (s, x) => { const b = componi(s, x); for (const c of b) uscita.push(c); return b.length; }],
    fprintf: [INT, [PFILE, 'f', '...'], (p, s, x) => { const b = componi(s, x); scriviSu(flusso(p, 'w'), b); return b.length; }],
    sprintf: [INT, [PCHAR, 'f', '...'], (a, s, x) => { const b = componi(s, x); metti(a, [...b, 0]); return b.length; }],
    scanf: [INT, ['f', '...'], (s, x) => leggiFormato(flussi[0], s, x)],
    fscanf: [INT, [PFILE, 'f', '...'], (p, s, x) => leggiFormato(flusso(p, 'r'), s, x)],
    sscanf: [INT, [PCHAR, 'f', '...'], (a, s, x) => leggiFormato({ d: bytes(a), p: 0 }, s, x)],
    puts: [INT, [PCHAR], a => { uscita.push(...bytes(a), 10); return 1; }],
    putchar: [INT, [INT], c => { uscita.push(c & 255); return c & 255; }],
    getchar: [INT, [], () => prendi(flussi[0])],
    gets: [PCHAR, [PCHAR], a => { const f = flussi[0], b = []; let c; while ((c = prendi(f)) >= 0 && c !== 10) b.push(c); if (c < 0 && !b.length) return 0; metti(a, [...b, 0]); return a; }],
    fopen: [PFILE, [PCHAR, PCHAR], (n, m) => {
      const nome = testo(n), modo = testo(m), l = modo[0], piu = modo.includes('+');
      if (!'rwa'.includes(l) || !l) guasto(`fopen: il modo "${modo}" non esiste`);
      if (l === 'r' && !dischi.has(nome)) return 0;
      if (l === 'w' || !dischi.has(nome)) dischi.set(nome, []);
      return 2048 + 8 * (flussi.push({ nome, d: dischi.get(nome), p: 0, r: l === 'r' || piu, w: l !== 'r' || piu, aggiungi: l === 'a' }) - 1);
    }],
    fclose: [INT, [PFILE], p => { flusso(p).chiuso = 1; epoca++; return 0; }],
    fgetc: [INT, [PFILE], p => prendi(flusso(p, 'r'))],
    fputc: [INT, [INT, PFILE], (c, p) => { scriviSu(flusso(p, 'w'), [c & 255]); return c & 255; }],
    fgets: [PCHAR, [PCHAR, INT, PFILE], (a, n, p) => {
      const f = flusso(p, 'r'), b = [];
      while (b.length < n - 1 && b.at(-1) !== 10) { if (f.p >= f.d.length) { f.eof = 1; break; } b.push(f.d[f.p++]); }
      if (!b.length && n > 1) { finito(f); return 0; }
      metti(a, [...b, 0]);
      return a;
    }],
    fputs: [INT, [PCHAR, PFILE], (a, p) => { scriviSu(flusso(p, 'w'), bytes(a)); return 1; }],
    fread: [ULONG, [PVOID, ULONG, ULONG, PFILE], (a, d, n, p) => leggiBlocco(a, d, n, flusso(p, 'r'))],
    fwrite: [ULONG, [PVOID, ULONG, ULONG, PFILE], (a, d, n, p) => { const t = Number(d * n), f = flusso(p, 'w'); if (t) { controlla(a, 1); controlla(a + t - 1, 1); scriviSu(f, mem.slice(a, a + t)); } return n; }],
    fseek: [INT, [PFILE, LONG, INT], (p, o, da) => { const f = flusso(p), x = Number(o) + (da === 1 ? f.p : da === 2 ? f.d.length : 0); if (x < 0) return -1; f.p = x; f.eof = 0; return 0; }],
    ftell: [LONG, [PFILE], p => BigInt(flusso(p).p ?? 0)],
    rewind: [VOID, [PFILE], p => { const f = flusso(p); f.p = 0; f.eof = 0; }],
    feof: [INT, [PFILE], p => flusso(p).eof ? 1 : 0], ferror: [INT, [PFILE], p => (flusso(p), 0)], fflush: [INT, [PFILE], () => 0],
    ungetc: [INT, [INT, PFILE], (c, p) => { const f = flusso(p, 'r'); if (c < 0) return -1; if (f.p > 0) f.p--; else f.d.unshift(c & 255); f.eof = 0; return c; }],
    remove: [INT, [PCHAR], n => dischi.delete(testo(n)) ? 0 : -1],
    malloc: [PVOID, [ULONG], d => malloc(d)], calloc: [PVOID, [ULONG, ULONG], (n, d) => malloc(n * d, 1)], free: [VOID, [PVOID], a => { free(a); }],
    realloc: [PVOID, [PVOID, ULONG], (a, d) => {
      if (!a) return malloc(d);
      const v = blocchi.find(b => b.i === a);
      if (!v || v.s !== 1) free(a);
      const n = malloc(d), q = Math.min(v.d, Number(d));
      if (!n) return 0;
      mem.copyWithin(n, a, a + q); ini.copyWithin(n, a, a + q);
      const nuovo = blocchi.at(-1);
      nuovo.t = v.t;
      free(a, 3).nuovo = nuovo.id;
      return n;
    }],
    exit: [VOID, [INT], s => { throw new Fine(s); }], abs: [INT, [INT], v => Math.abs(v) | 0], labs: [LONG, [LONG], v => v < 0n ? -v : v],
    atoi: [INT, [PCHAR], a => parseInt(testo(a), 10) | 0], atol: [LONG, [PCHAR], a => BigInt(parseInt(testo(a), 10) || 0)], atof: [DOUBLE, [PCHAR], a => parseFloat(testo(a)) || 0],
    rand: [INT, [], () => (seme = (Math.imul(seme, 1103515245) + 12345) >>> 0) >>> 1], srand: [VOID, [UINT], s => { seme = s; }], time: [LONG, [PVOID], () => BigInt(Math.floor(Date.now() / 1000))],
    assert: [VOID, [INT], v => { if (!v) guasto('assert: la condizione è falsa'); }],
    strlen: [ULONG, [PCHAR], a => BigInt(bytes(a).length)], strcpy: [PCHAR, [PCHAR, PCHAR], (a, b) => { metti(a, [...bytes(b), 0]); return a; }],
    strncpy: [PCHAR, [PCHAR, PCHAR, ULONG], (a, b, n) => { const s = bytes(b).slice(0, Number(n)); while (s.length < n) s.push(0); metti(a, s); return a; }],
    strcat: [PCHAR, [PCHAR, PCHAR], (a, b) => { metti(a + bytes(a).length, [...bytes(b), 0]); return a; }],
    strncat: [PCHAR, [PCHAR, PCHAR, ULONG], (a, b, n) => { metti(a + bytes(a).length, [...bytes(b).slice(0, Number(n)), 0]); return a; }],
    strcmp: [INT, [PCHAR, PCHAR], (a, b) => cmp(a, b)], strncmp: [INT, [PCHAR, PCHAR, ULONG], (a, b, n) => cmp(a, b, Number(n))],
    strchr: [PCHAR, [PCHAR, INT], (a, c) => trova(a, c)], strrchr: [PCHAR, [PCHAR, INT], (a, c) => trova(a, c, 1)],
    strstr: [PCHAR, [PCHAR, PCHAR], (a, b) => { const x = String.fromCharCode(...bytes(a)).indexOf(String.fromCharCode(...bytes(b))); return x < 0 ? 0 : a + x; }],
    memset: [PVOID, [PVOID, INT, ULONG], (a, c, n) => { metti(a, Array(Number(n)).fill(c & 255)); return a; }],
    memcpy: [PVOID, [PVOID, PVOID, ULONG], (a, b, n) => copia(a, b, Number(n))], memmove: [PVOID, [PVOID, PVOID, ULONG], (a, b, n) => copia(a, b, Number(n))],
    memcmp: [INT, [PVOID, PVOID, ULONG], (a, b, n) => { for (let k = 0; k < n; k++) { controlla(a + k, 1); controlla(b + k, 1); if (mem[a + k] !== mem[b + k]) return mem[a + k] < mem[b + k] ? -1 : 1; } return 0; }],
    sqrt: mate(Math.sqrt), fabs: mate(Math.abs), floor: mate(Math.floor), ceil: mate(Math.ceil), sin: mate(Math.sin), cos: mate(Math.cos), tan: mate(Math.tan),
    asin: mate(Math.asin), acos: mate(Math.acos), atan: mate(Math.atan), exp: mate(Math.exp), log: mate(Math.log), log10: mate(Math.log10),
    pow: [DOUBLE, [DOUBLE, DOUBLE], Math.pow], atan2: [DOUBLE, [DOUBLE, DOUBLE], Math.atan2], fmod: [DOUBLE, [DOUBLE, DOUBLE], (a, b) => a % b],
    isalpha: lettera(c => /[A-Za-z]/.test(c)), isdigit: lettera(c => /[0-9]/.test(c)), isalnum: lettera(c => /[A-Za-z0-9]/.test(c)), isspace: lettera(c => /[ \t-\r]/.test(c)),
    isupper: lettera(c => /[A-Z]/.test(c)), islower: lettera(c => /[a-z]/.test(c)), ispunct: lettera(c => /[!-\/:-@[-`{-~]/.test(c)),
    toupper: [INT, [INT], c => c >= 97 && c <= 122 ? c - 32 : c], tolower: [INT, [INT], c => c >= 65 && c <= 90 ? c + 32 : c],
  };
  FUNZIONI.getc = FUNZIONI.fgetc;
  FUNZIONI.putc = FUNZIONI.fputc;

  function diLibreria(x, arg, r) {
    const [t, par, fa] = x.lib, nome = x.nome, pf = par.indexOf('f'), fissi = par.filter(p => p !== '...').length;
    if (arg.length < fissi || arg.length > fissi && !par.includes('...')) errore(`${nome} vuole ${fissi} ${fissi === 1 ? 'argomento' : 'argomenti'}${pf >= 0 ? ' almeno' : ''}, ma ne riceve ${arg.length}`, r);
    const f = par.map((p, k) => {
      if (p === '...') return null;
      if (p === 'f') {
        const y = arg[k];
        if (y.t.k !== 'p' || y.t.a.k !== 'i' || y.t.a.n !== 1) errore(`${nome}: il primo argomento deve essere un testo tra virgolette`, r);
        if (y.testo) { const b = [...y.testo]; return () => b; }
        return () => bytes(y.f());
      }
      return adatta(p, arg[k], `argomento ${k + 1} di ${nome}`, r);
    });
    if (pf < 0) return { t, f: () => fa(...f.map(g => g())), fa: 1 };
    const altri = arg.slice(fissi), legge = nome.includes('scan');
    if (arg[pf].testo) controllaFormato(nome, arg[pf].testo, altri, legge, r);
    for (const y of altri) if (y.t.k === 's' || y.t.k === 'v') errore(`${nome}: non si può ${legge ? 'leggere' : 'scrivere'} ${nomeTipo(y.t)} tutta insieme`, r);
    const testa = f.filter(Boolean);
    return { t, f: () => fa(...testa.map(g => g()), altri), fa: 1 };
  }

  // ---- dichiarazioni e istruzioni ----

  /** Valori iniziali: una lista di cose da scrivere, ciascuna con la sua distanza dall'inizio. */
  function iniziali(t, out, riga) {
    let sospeso = null;
    const prendiVal = () => { const x = sospeso || assegnazione(); sospeso = null; return x; };
    const uno = (t, o, sotto) => {
      if (t.k === 'a') {
        const g = t.a.k === 'i' && t.a.n === 1 && e('{') && P[i + 1].k === 'str';
        if (t.a.k === 'i' && t.a.n === 1 && (P[i].k === 'str' || g)) {
          if (g) i++;
          const b = primario().b;
          if (g) serve('}');
          if (t.n !== undefined && b.length > t.n) avviso(riga, `il testo ha ${b.length} caratteri più lo '\\0', ma l'array è di ${t.n}`);
          out.push({ o, testo: t.n === undefined ? [...b, 0] : [...b, 0].slice(0, t.n) });
          return b.length + 1;
        }
        const graffa = mangia('{');
        if (!graffa && !sotto) errore('i valori di un array vanno tra graffe { }', riga);
        let n = 0;
        while (!e('}') && (t.n === undefined || n < t.n)) {
          uno(t.a, o + n++ * dim(t.a), true);
          if (!e(',') || !graffa && t.n !== undefined && n >= t.n) break;
          if (P[i + 1].v === '}' && P[i + 1].k === 'op') { if (graffa) i++; break; }
          i++;
        }
        if (graffa) { if (!e('}') && t.n !== undefined && n >= t.n) errore(`troppi valori: l'array ha ${t.n} elementi`, riga); serve('}'); }
        return n;
      }
      if (t.k === 's') {
        const graffa = mangia('{');
        if (!t.c.campi) errore(`${nomeTipo(t)} non è definita`, riga);
        if (!graffa) {
          sospeso ||= assegnazione();
          if (valoreDi(sospeso).t.k === 's') { const x = sospeso; sospeso = null; out.push({ o, f: adatta(t, x, 'valore iniziale', riga), s: scrittore(t) }); return; }
          if (!sotto) errore('i valori di una struct vanno tra graffe { }', riga);
        }
        const c = t.c.unione ? t.c.campi.slice(0, 1) : t.c.campi;
        for (let n = 0; n < c.length && !e('}'); n++) {
          uno(c[n].t, o + c[n].o, true);
          if (!e(',') || n === c.length - 1 && !graffa) break;
          if (P[i + 1].v === '}' && P[i + 1].k === 'op') { if (graffa) i++; break; }
          if (n === c.length - 1) errore(`troppi valori per ${nomeTipo(t)}`, riga);
          i++;
        }
        if (graffa) serve('}');
        return;
      }
      const graffa = !sospeso && mangia('{');
      out.push({ o, f: adatta(t, prendiVal(), 'valore iniziale', riga), s: scrittore({ ...t, cost: 0 }) });
      if (graffa) serve('}');
    };
    return uno(t, 0, false);
  }
  const scriviIniziali = (lista, t) => a => {
    if (t.k === 'a' || t.k === 's' && !(lista.length === 1 && lista[0].o === 0)) { controlla(a, dim(t), 1); mem.fill(0, a, a + dim(t)); ini.fill(1, a, a + dim(t)); }
    for (const x of lista) if (x.testo) metti(a + x.o, x.testo); else x.s(a + x.o, x.f());
  };

  /** Una dichiarazione; restituisce le istruzioni che danno i valori iniziali. */
  function dichiarazione(globale, variabili) {
    const s = specie(), fatte = [];
    if (!s.t) {
      const p = ORA();
      if (globale && p.k === 'id' && P[i + 1].v === '(') { avviso(p.r, `manca il tipo restituito da ${p.v}: il C89 intende int`); s.t = INT; }
      else if (s.classe && p.k === 'id') s.t = INT;
      else errore(p.k === 'id' ? `${p.v} non è un tipo conosciuto` : `qui serve una dichiarazione, invece c'è ${scritto(p)}`);
    }
    if (mangia(';')) return fatte;
    do {
      const d = dichiaratore(s.t);
      if (!d.nome) errore(`qui serve il nome della variabile, invece c'è ${scritto(ORA())}`);
      const qui = ambiti.at(-1), gia = qui.get(d.nome);
      if (s.classe === 'typedef') {
        if (gia) errore(`${d.nome} è già stato usato`, d.r);
        if (d.t.k === 's' && !d.t.c.alias) d.t.c.alias = d.nome;
        qui.set(d.nome, { k: 't', t: { ...d.t, alias: d.nome } });
        continue;
      }
      if (d.t.k === 'fn') {
        if (gia && gia.k !== 'f') errore(`${d.nome} è già il nome di una variabile`, d.r);
        const sim = gia || cerca(d.nome)?.k === 'f' && cerca(d.nome) || { k: 'f', nome: d.nome, r: d.r };
        if (gia && !gia.t.ignoti && !d.t.ignoti && !gia.t.vecchi && !d.t.vecchi && (gia.t.par.length !== d.t.par.length || !stesso(gia.t.r, d.t.r) || gia.t.par.some((p, k) => !stesso(p.t, d.t.par[k].t))))
          errore(`${d.nome} qui è diversa dal suo prototipo alla riga ${gia.r}`, d.r);
        if (!sim.ind) sim.ind = 16 * funzioni.push(sim);
        sim.t = d.t;
        qui.set(d.nome, sim);
        if (globale && (e('{') || d.t.vecchi)) {
          if (sim.def) errore(`${d.nome} è definita due volte`, d.r);
          definizione(sim, d);
          return fatte;
        }
        continue;
      }
      if (d.t.k === 'v') errore(`una variabile non può essere void`, d.r);
      if (d.t.k === 's' && !d.t.c.campi) errore(d.t.c.opaco ? 'un file si usa con un puntatore: FILE *' : `${nomeTipo(d.t)} non è definita`, d.r);
      if (gia && !(globale && gia.k === 'v')) errore(`${d.nome} è dichiarata due volte`, d.r);
      const sim = { k: 'v', t: d.t, nome: d.nome };
      qui.set(d.nome, sim);
      let lista = null;
      if (mangia('=')) {
        lista = [];
        const n = iniziali(d.t, lista, d.r);
        if (d.t.k === 'a' && d.t.n === undefined) sim.t = d.t = { ...d.t, n };
      }
      if (d.t.k === 'a' && d.t.n === undefined) errore(`manca la dimensione dell'array ${d.nome}`, d.r);
      const daScrivere = lista && scriviIniziali(lista, d.t);
      if (globale || s.classe === 'static') {
        if (gia) { sim.i = gia.i; } else { statici = su(statici, 16); sim.i = statici; statici += dim(d.t) + BORDO; }
        const nome = globale ? d.nome : `${d.nome} (${fun.nome})`;
        if (!gia) avvio.push(() => { ini.fill(1, sim.i, sim.i + dim(d.t)); G.vis.push(registraOggetto({ g: 'v', i: sim.i, d: dim(d.t), nome, t: d.t, fr: G })); });
        if (daScrivere) avvio.push(() => { rigaOra = d.r; daScrivere(sim.i); });
        continue;
      }
      sim.loc = fun.nvar++;
      variabili.push({ loc: sim.loc, nome: d.nome, t: d.t });
      if (daScrivere) { const loc = sim.loc, r = d.r; fatte.push(() => { passo(r); daScrivere(F.v[loc].i); return 0; }); }
    } while (mangia(','));
    if (e('=')) errore('qui = non ci va');
    serve(';');
    return fatte;
  }

  function definizione(sim, d) {
    const t = d.t;
    if (t.vecchi) {
      avviso(d.r, 'parametri dichiarati alla vecchia maniera: meglio scrivere il tipo tra le tonde');
      while (!e('{')) {
        const s = specie();
        if (!s.t) errore('qui serve il tipo di un parametro');
        do { const x = dichiaratore(s.t), p = t.par.find(q => q.nome === x.nome); if (!p) errore(`${x.nome} non è un parametro di ${d.nome}`, x.r); p.t = decade(x.t); } while (mangia(','));
        serve(';');
      }
    }
    const def = sim.def = { nome: d.nome, t, par: t.par, riga: d.r, nvar: t.par.length };
    fun = def;
    ambiti.push(new Map());
    etichette.push(new Map());
    t.par.forEach((p, k) => {
      if (!p.nome) errore(`il parametro ${k + 1} di ${d.nome} non ha nome`, d.r);
      if (ambiti.at(-1).has(p.nome)) errore(`il parametro ${p.nome} è ripetuto`, p.r);
      ambiti.at(-1).set(p.nome, { k: 'v', t: p.t, nome: p.nome, loc: k });
      p.scrivi = scrittore({ ...p.t, cost: 0 });
    });
    def.corpo = blocco(true);
    def.fine = P[i - 1].r;
    ambiti.pop();
    etichette.pop();
    fun = null;
  }

  let cicli = 0, scelte = null;
  function blocco(intera, scelta) {
    serve('{');
    if (!intera) { ambiti.push(new Map()); etichette.push(new Map()); }
    const variabili = [], lista = [], prima = scelte;
    scelte = scelta || (prima && { annidato: 1 });
    let iniziate = false;
    while (!e('}')) {
      if (P[i].k === 'eof') serve('}');
      if (e('case') || e('default')) {
        const p = P[i++];
        if (!scelte || scelte.annidato) errore(`${p.v} va direttamente dentro uno switch`, p.r);
        const v = p.v === 'case' ? Number(costante(condizionale())) : 'default';
        serve(':');
        if (scelte.dove.has(v)) errore(`${v === 'default' ? v : 'case ' + v} è ripetuto`, p.r);
        scelte.dove.set(v, lista.length);
        iniziate = true;
      } else if (inizioTipo() && !(P[i + 1].v === ':' && P[i + 1].k === 'op')) {
        if (iniziate) avviso(P[i].r, 'in C89 le variabili si dichiarano in cima al blocco, prima delle istruzioni');
        lista.push(...dichiarazione(false, variabili));
      } else { iniziate = true; const s = istruzione(); if (s) lista.push(s); }
    }
    i++;
    scelte = prima;
    if (!intera) { ambiti.pop(); etichette.pop(); }
    return (da = 0) => {
      const fr = F, n0 = fr.vis.length;
      for (const x of variabili) {
        let o = fr.v[x.loc];
        if (!o) o = fr.v[x.loc] = inPila(fr, x.nome, x.t);
        else { oggettiVivi[o.n] = o; o.detto = 0; own.fill(o.n, o.i, o.i + o.d); mem.fill(VUOTO, o.i, o.i + o.d); ini.fill(0, o.i, o.i + o.d); }
        fr.vis.push(o);
      }
      if (variabili.length) fr.sporco = 1;
      let esito = 0;
      for (let k = da; k < lista.length; k++) if ((esito = lista[k]())) break;
      if (!intera && variabili.length) {
        for (const x of variabili) sparisce(fr.v[x.loc]);
        fr.vis.length = n0;
        fr.sporco = 1;
        epoca++;
      }
      return esito;
    };
  }
  const nessuna = () => 0;
  const corpo = (cosa, r) => {
    if (e(';') && cosa !== 'while') { if (cosa === 'if' || P[i + 1].v === '{') avviso(r, `il ; subito dopo ${cosa}(...) chiude già l'istruzione: quello che segue si esegue comunque`); }
    else if (e(';') && P[i + 1].v === '{') avviso(r, 'il ; subito dopo while(...) chiude già il ciclo: quello che segue non ne fa parte');
    const prima = scelte;
    if (scelte) scelte = { annidato: 1 };
    const s = istruzione() || nessuna;
    scelte = prima;
    return s;
  };
  const traTonde = cosa => { serve('(', ` dopo ${cosa}`); const r = P[i].r, x = espressione(); serve(')'); return verita(x, r); };

  // esito di un'istruzione: 0 avanti, 1 break, 2 continue, 3 return
  function istruzione() {
    const p = ORA(), r = p.r;
    if (mangia(';')) return null;
    if (p.k === 'op' && p.v === '{') return blocco(false);
    if (p.k === 'id') switch (p.v) {
      case 'if': {
        i++;
        const c = traTonde('if'), a = corpo('if', r), b = mangia('else') ? corpo('else', r) : nessuna;
        return () => { passo(r); return c() ? a() : b(); };
      }
      case 'while': {
        i++;
        const c = traTonde('while');
        cicli++;
        const s = corpo('while', r);
        cicli--;
        return () => { for (;;) { passo(r); if (!c()) return 0; const z = s(); if (z === 1) return 0; if (z === 3) return 3; } };
      }
      case 'do': {
        i++;
        cicli++;
        const s = corpo('do', r);
        cicli--;
        const rw = P[i].r;
        if (!mangia('while')) errore('dopo do { ... } serve while (...);');
        const c = traTonde('while');
        serve(';');
        return () => { for (;;) { const z = s(); if (z === 1) return 0; if (z === 3) return 3; passo(rw); if (!c()) return 0; } };
      }
      case 'for': {
        i++;
        serve('(', ' dopo for');
        let a = nessuna, vars = null;
        if (inizioTipo()) {
          avviso(r, 'in C89 la variabile del for si dichiara prima, in cima al blocco');
          ambiti.push(new Map());
          vars = [];
          const l = dichiarazione(false, vars);
          a = () => { for (const x of l) x(); };
        } else { if (!e(';')) { const x = valoreDi(espressione()).f; a = x; } serve(';', ' tra le parti del for'); }
        const c = e(';') ? () => true : verita(espressione(), r);
        serve(';', ' tra le parti del for');
        const b = e(')') ? nessuna : valoreDi(espressione()).f;
        serve(')');
        cicli++;
        const s = corpo('for', r);
        cicli--;
        if (vars) ambiti.pop();
        return () => {
          if (vars) { for (const x of vars) { F.v[x.loc] ||= inPila(F, x.nome, x.t); const o = F.v[x.loc]; oggettiVivi[o.n] = o; own.fill(o.n, o.i, o.i + o.d); F.vis.push(o); } F.sporco = 1; }
          passo(r);
          a();
          let esito = 0;
          while (c()) { const z = s(); if (z === 1) break; if (z === 3) { esito = 3; break; } passo(r); b(); }
          if (vars) { for (const x of vars) { const o = F.v[x.loc]; sparisce(o); F.vis.splice(F.vis.indexOf(o), 1); } F.sporco = 1; epoca++; }
          return esito;
        };
      }
      case 'switch': {
        i++;
        serve('(', ' dopo switch');
        const x = valoreDi(espressione());
        serve(')');
        if (x.t.k !== 'i') errore('switch vuole un intero o un carattere', r);
        if (!e('{')) errore('dopo switch (...) servono le graffe');
        const dove = new Map();
        cicli++;
        const b = blocco(false, { dove });
        cicli--;
        return () => { passo(r); const v = Number(x.f()), da = dove.get(v) ?? dove.get('default'); if (da === undefined) return 0; const z = b(da); return z === 1 ? 0 : z; };
      }
      case 'return': {
        i++;
        const t = fun.t.r;
        if (mangia(';')) { if (t.k !== 'v') avviso(r, `${fun.nome} deve restituire ${nomeTipo(t)}, ma questo return è vuoto`); return () => { passo(r); R = undefined; return 3; }; }
        const x = espressione();
        serve(';');
        if (t.k === 'v') errore(`${fun.nome} è void: non può restituire un valore`, r);
        if (x.t.k === 'a' && x.nome && !x.testo) avviso(r, `${x.nome} sparisce quando la funzione finisce: il puntatore restituito non vale più`);
        const f = adatta(t, x, 'return', r);
        return () => { passo(r); const v = f(); R = v; return 3; };
      }
      case 'break': case 'continue':
        i++;
        serve(';');
        if (!cicli) errore(`${p.v} va dentro un ciclo${p.v === 'break' ? ' o uno switch' : ''}`, r);
        return p.v === 'break' ? () => { passo(r); return 1; } : () => { passo(r); return 2; };
      case 'goto': errore('goto qui non è gestito: usa un ciclo o una funzione'); break;
      case 'else': errore('questo else non ha un if: forse prima manca una graffa, o c\'è un ; di troppo'); break;
    }
    if (p.k === 'id' && !cerca(p.v) && P[i + 1].k === 'id' && !PAROLE.has(p.v)) errore(`${p.v} non è un tipo conosciuto`);
    const x = espressione();
    serve(';');
    if (!x.fa) avviso(r, 'questa riga calcola qualcosa ma non la usa' + (x.conf ? ': volevi = al posto di ==?' : x.sim ? ': per chiamare la funzione servono le tonde ()' : ''));
    const f = valoreDi(x).f;
    return () => { passo(r); f(); return 0; };
  }

  // ---- si parte ----

  try {
    const { out, macro } = precompila(parole(sorgente, avviso), inclusi);
    nomiMacro = macro;
    P = [...out, { k: 'eof', v: '', r: out.at(-1)?.r || 1 }, { k: 'eof', v: '', r: out.at(-1)?.r || 1 }];
    while (P[i].k !== 'eof') { if (mangia(';')) continue; if (e('}')) errore('questa } chiude qualcosa che non è aperto'); dichiarazione(true, []); }
    const m = ambiti[0].get('main');
    if (!m?.def) throw new ErroreC(1, 'manca la funzione main: il programma parte da lì');
    for (const f of funzioni) if (!f.def) throw new ErroreC(f.r, `${f.nome} è dichiarata, ma il suo corpo { } non c'è`);
  } catch (err) {
    if (err instanceof RangeError) return vuota([{ riga: P?.[i]?.r || 1, testo: 'il programma è troppo annidato' }]);
    if (!(err instanceof ErroreC)) throw err;
    return vuota([{ riga: err.riga, testo: err.message }]);
  }

  const principale = ambiti[0].get('main').def, argv = ['programma', ...argomenti].map(byteDi);
  const spazioArgv = statici = su(statici, 16);
  statici = su(statici + 8 * (argv.length + 1) + argv.reduce((s, b) => s + b.length + 1 + BORDO, 0) + BORDO, 16);
  hp = su(statici, 4096);
  fondoPila = hp + HEAP;
  cimaPila = sp = fondoPila + PILA;
  mem = new Uint8Array(cimaPila + 16);
  vista = new DataView(mem.buffer);
  ini = new Uint8Array(cimaPila + 16);
  own = new Int32Array(cimaPila + 32);

  let fine = { motivo: 'fine', testo: 'Il programma è arrivato in fondo.' };
  try {
    for (const f of avvio) f();
    const par = principale.par, args = [];
    if (par.length) {
      G.vis.push(registraOggetto({ g: 'v', i: spazioArgv, d: 8 * argv.length, nome: 'argomenti', t: arr(PCHAR, argv.length), fr: G }));
      let a = spazioArgv + 8 * (argv.length + 1) + BORDO;
      argv.forEach((b, k) => { registraOggetto({ g: 'l', i: a, d: b.length + 1 }); mem.set(b, a); ini.fill(1, a, a + b.length + 1); SCRIVI.p(spazioArgv + 8 * k, a); a += b.length + 1 + BORDO; });
      ini.fill(1, spazioArgv, spazioArgv + 8 * (argv.length + 1));
      args.push(argv.length, spazioArgv);
    }
    invoca(principale, args);
  } catch (err) {
    if (err instanceof Guasto) { segna('grave', err.message); fine = { motivo: 'guasto', testo: `Il programma si è fermato alla riga ${rigaOra}: ${err.message}.` }; }
    else if (err instanceof Fermo) fine = { motivo: 'limite', testo: err.message };
    else if (err instanceof Fine) { fine = { motivo: 'fine', testo: `Il programma è uscito con exit(${err.stato}).` }; pila.length = 0; epoca++; }
    else if (err instanceof RangeError) fine = { motivo: 'guasto', testo: 'Il programma si è fermato: troppe chiamate una dentro l\'altra.' };
    else throw err;
  }
  if (fine.motivo === 'fine') {
    F = null;
    maxGiri = Infinity;
    for (const b of blocchi) if (b.s === 1) problemi.push({ passo: passi.length, riga: b.r, tipo: 'perso', blocco: b.id, testo: `${nomeBlocco(b)} (${b.d} byte, nato alla riga ${b.r}) non viene mai liberato` });
    if (blocchi.some(b => b.s === 1)) passo(0);            // in memoria resta qualcosa: si fa vedere che cosa
  }
  if (registra) racconta(passi, oggetti);
  const testoDi = b => new TextDecoder().decode(new Uint8Array(b));
  return { errori: [], avvisi, passi, oggetti, problemi, uscita: testoDi(uscita), byteUscita: new Uint8Array(uscita), erroreStd: testoDi(erroreStd), tagliata,
    file: Object.fromEntries([...dischi].map(([n, b]) => [n, new Uint8Array(b)])), fine };
}

// ---- che cosa e' successo a ogni passo, a parole ----

function* foglie(nome, v) {
  if (v.k === 's') for (const [n, x] of v.c) yield* foglie(nome && n ? `${nome}.${n}` : nome || n, x);
  else if (v.k === 'a') for (let k = 0; k < v.e.length; k++) yield* foglie(`${nome}[${k}]`, v.e[k]);
  else yield [nome, v];
}

function racconta(passi, oggetti) {
  const perId = p => new Map([...p.p.map(([x]) => ['f' + oggetti[x].id, oggetti[x]]), ...p.b.map(x => ['b' + oggetti[x].id, oggetti[x]]), ...(p.g >= 0 ? [['g', oggetti[p.g]]] : [])]);
  let prima = null;
  for (const p of passi) {
    const ora = perId(p), f = [];
    p.n = f;
    if (!prima) { f.push('si parte da main'); prima = ora; continue; }
    if (!p.p.length) { f.push('il programma è finito'); continue; }
    const dice = x => x.k !== 'p' ? x.x ? 'non inizializzato' : x.v : {
      nullo: 'NULL', incerto: 'non inizializzato', libero: 'memoria liberata', morto: 'una variabile che non esiste più', ignoto: 'un punto sconosciuto',
      oltre: 'subito dopo la fine', funzione: x.c, file: x.c, casuale: `${x.v}, che non è l'indirizzo di niente`, costante: `"${x.t ?? ''}"`, vivo: x.c?.[0] === 'b' ? ora.get(x.c)?.nome : x.c === 'g' ? 'una variabile globale' : 'una variabile',
    }[x.s];
    for (const [id, o] of prima) if (id[0] === 'f' && !ora.has(id)) f.push(`${o.f} finisce, le sue variabili spariscono`);
    for (const [id, o] of ora) {
      const v = prima.get(id);
      if (v === o) continue;
      if (id[0] === 'f' && !v) { f.push(`si entra in ${o.f}`); continue; }
      if (id[0] === 'b') {
        if (!v) f.push(`nasce ${o.nome}, ${o.d} byte`);
        else if (v.s === 1 && o.s !== 1) { f.push(o.s === 2 ? `${o.nome} viene liberato` : `${o.nome} si trasferisce in ${ora.get('b' + o.nuovo)?.nome}`); continue; }
        if (o.s !== 1) continue;
      }
      const righe = x => !x ? [] : id[0] === 'b' ? [...foglie('', x.v)] : x.v.flatMap(q => [...foglie(q[0], q[2])]);
      const vecchie = new Map(righe(v));
      for (const [n, x] of righe(o)) {
        const y = vecchie.get(n), nome = id[0] === 'b' ? n ? `${o.nome}: ${n}` : o.nome : n, ignoto = x.x || x.s === 'incerto';
        if (y && y.v === x.v && !y.x === !x.x && y.s === x.s || ignoto || !y && id[0] === 'b' || x.k === 'b') continue;
        f.push(x.k === 'p' && !['nullo', 'funzione', 'file', 'casuale'].includes(x.s) ? `${nome} ora punta a ${dice(x)}` : `${nome} diventa ${dice(x)}`);
      }
    }
    if (f.length > 5) f.splice(4, f.length, `e altri ${f.length - 4} cambiamenti`);
    prima = ora;
  }
}

// ---- la stessa fotografia, nel formato della vista classica (site/post.py) ----

/** {n, passo(k)}: ogni passo si prepara solo quando serve. */
export function classica(r) {
  const testo = new TextDecoder();
  const passo = k => {
    const p = r.passi[k], heap = {}, nomi = new Map(), blocchi = new Map(p.b.map(x => [r.oggetti[x].id, r.oggetti[x]]));
    const registra = (nome, v) => {
      if (v.k === 's') { const i = primo(v); if (i !== undefined && !nomi.has(i)) nomi.set(i, nome); v.c.forEach(([n, x]) => registra(`${nome}.${n}`, x)); }
      else if (v.k === 'a') v.e.forEach((x, i) => registra(`${nome}[${i}]`, x));
      else if (!nomi.has(v.i)) nomi.set(v.i, nome);
    };
    const primo = v => v.k === 's' ? v.c.length ? primo(v.c[0][1]) : undefined : v.i;
    const pila = p.p.map(([x]) => r.oggetti[x]), globali = p.g >= 0 ? r.oggetti[p.g] : null;
    for (const o of [...pila, ...(globali ? [globali] : [])]) for (const [n, , v] of o.v) registra(n, v);
    const dato = v => {
      if (v.k === 'a') return v.t !== undefined && !v.t.endsWith('…') ? { s: [...v.t, '\\0'] } : { a: v.e.map(dato) };
      if (v.k === 's') return { st: Object.fromEntries(v.c.map(([n, x]) => [n, dato(x)])) };
      if (v.k === 'p') return v.s === 'incerto' ? null : { p: v.s === 'nullo' ? 'NULL' : v.s === 'vivo' ? v.c[0] === 'b' ? blocchi.get(+v.c.slice(1)).nome : nomi.get(v.a) || 'una variabile'
        : { libero: 'memoria liberata', morto: 'una variabile che non esiste più', oltre: 'subito dopo la fine', casuale: v.v, costante: `"${v.t ?? ''}"` }[v.s] || v.c || 'un punto sconosciuto' };
      if (v.k !== 'n' || v.x) return null;
      const c = /^-?\d+ '(.*)'$/s.exec(v.v);
      return c ? { c: c[1] } : Number.isFinite(+v.v) ? +v.v : { t: v.v };
    };
    for (const o of blocchi.values()) heap[o.nome] = o.s !== 1 ? [['liberato', 1]] : o.v.k === 's' ? o.v.c.map(([n, v]) => [n, dato(v)]) : [['', dato(o.v)]];
    const f = [...pila].reverse().map(o => ({ fn: o.f, v: o.v.map(([n, , v]) => [n, dato(v)]) }));
    if (globali) f.push({ fn: 'variabili globali', g: 1, v: globali.v.map(([n, , v]) => [n, dato(v)]) });
    return { l: p.r, o: testo.decode(r.byteUscita.subarray(0, p.o)), f, h: heap };
  };
  return { n: r.passi.length, passo };
}
