#!/usr/bin/env node
/* L'interprete della pagina (site/tre_d/c89.js) contro tutte le soluzioni del sito: stessa uscita e stessi file.
   Uso: make test-interprete */
import { readFileSync } from 'node:fs';
import { esegui } from '../../site/tre_d/c89.js';

const dir = new URL('../../', import.meta.url);
const testo = b => new TextDecoder().decode(b);
let ok = 0, male = 0;
const avvisi = new Map();
for (const c of JSON.parse(readFileSync(process.argv[2], 'utf8'))) {
  const src = readFileSync(new URL(c.programma, dir), 'utf8');
  let r, perche = [];
  try {
    r = esegui(src, { ingresso: c.inp + '\n', file: c.fin, argomenti: c.args.split(/\s+/).filter(Boolean), registra: false, maxGiri: 1e8 });
    for (const e of r.errori) perche.push(`riga ${e.riga}: ${e.testo}`);
    if (r.fine && r.fine.motivo !== 'fine') perche.push(r.fine.testo);
    for (const p of r.problemi) if (p.tipo === 'grave') perche.push(`problema, riga ${p.riga}: ${p.testo}`);
    for (const a of r.avvisi) avvisi.set(`${c.programma}:${a.riga} ${a.testo}`, 1);
    if (!perche.length && r.uscita.replace(/\n+$/, '') !== c.out.replace(/\n+$/, '')) perche.push(`atteso ${JSON.stringify(c.out)}, ottenuto ${JSON.stringify(r.uscita)}`);
    for (const n in c.fout) if (!perche.length && (!r.file[n] || testo(r.file[n]) !== c.fout[n])) perche.push(`file ${n}: atteso ${JSON.stringify(c.fout[n])}, ottenuto ${r.file[n] ? JSON.stringify(testo(r.file[n])) : 'niente'}`);
  } catch (e) { perche.push(e.stack.split('\n').slice(0, 3).join(' | ')); }
  if (perche.length) { male++; console.log(`FALLITO ${c.programma} [${JSON.stringify(c.inp)} ${c.args}]\n   ${perche.join('\n   ')}`); } else ok++;
}

// Errori tipici: ognuno deve essere riconosciuto, con la riga giusta e una frase che lo spieghi.
const NODO = 'typedef struct n { int info; struct n *prox; } Nodo;';
const ERRORI = [
  ['int v[3], i; for (i = 0; i <= 3; i++) v[i] = i;', /^7 l'indice 3 è fuori da v/],
  ['int x = 3 return 0;', /^7 manca ;/],
  ['y = 4;', /^7 y non è dichiarata/],
  ['int x; scanf("%d", x);', /^7 scanf: davanti a x manca &/],
  ['double d; scanf("%f", &d);', /per un double serve %lf/],
  ['int *p; *p = 3;', /puntatore mai inizializzato/],
  ['int *p = NULL; *p = 3;', /vale NULL/],
  ['int a, *p = &a, **n = &p; *n = 4; *p = 1;', /in \*n serve un indirizzo, ma c'è un numero/],
  ['int *p = (int *)4; *p = 1;', /vale 0x4, che non è l'indirizzo di niente/],
  ['Nodo *p = NULL; p->prox = NULL;', /vale NULL/, NODO],
  ['Nodo *p = malloc(sizeof(Nodo)); free(p); p->info = 3;', /scrive dentro Nodo 1, già liberato/, NODO],
  ['Nodo *p = malloc(sizeof(Nodo)); free(p); free(p);', /free ripetuta/, NODO],
  ['Nodo *p = malloc(sizeof(Nodo)); p = NULL;', /Nodo 1 .*non viene mai liberato/, NODO],
  ['Nodo *p; p.info = 3;', /serve -> invece del punto/, NODO],
  ['char s[4]; strcpy(s, "ciao");', /oltre la fine di s/],
  ['char *s = "ciao"; s[0] = 65;', /testo fisso/],
  ['printf("%d", *f());', /legge x, che non esiste più: f è finita/, 'int *f(void) { int x = 3; return &x; }'],
  ['f(1);', /la ricorsione non si ferma mai/, 'int f(int n) { return f(n + 1); }'],
  ['int x; if (x > 3) x = 1;', /x viene usata prima di ricevere un valore/],
  ['int x = 1; if (x = 3) x = 2;', /= \(assegna\), non ==/],
  ['while (1) ;', /non si ferma mai/],
  ['int i = 0; while (i < 10) i = 0;', /non si ferma mai/],
  ['{ int a = 5; a = a / (a - 5); }', /divisione per zero/],
];
for (const [corpo, atteso, prima = ''] of ERRORI) {
  const r = esegui(`#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n${prima}\nint main()\n{\n${corpo}\nreturn 0;\n}\n`);
  const detti = [...r.errori, ...r.avvisi, ...r.problemi].map(e => `${e.riga} ${e.testo}`).concat(r.fine ? r.fine.testo : []);
  if (detti.some(d => atteso.test(d))) ok++; else { male++; console.log(`FALLITO errore non riconosciuto: ${corpo}\n   ${detti.join(' | ')}`); }
}
for (const a of avvisi.keys()) console.log('avviso ' + a);
console.log(`${ok} casi giusti, ${male} falliti`);
process.exit(male ? 1 : 0);
