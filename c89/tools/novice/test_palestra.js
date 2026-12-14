#!/usr/bin/env node
/* Test della palestra (Playwright).
   Uso: node tools/novice/test_palestra.js dist/C89_piramide.html [schermata375.png]
   Esce con 0 solo se tutti i casi passano. */
const path = require('path');
const { chromium } = require('playwright');

const file = process.argv[2];
const shot = process.argv[3];
if (!file) { console.error('uso: node test_palestra.js dist/C89_piramide.html [schermata.png]'); process.exit(2); }
const URL = 'file://' + path.resolve(file);

let fail = 0;
function ok(cond, nome, extra) {
  if (cond) console.log('ok     ' + nome);
  else { console.log('FALLITO ' + nome + (extra ? ' -> ' + extra : '')); fail = 1; }
}

async function pagina(browser, hash, opts) {
  opts = opts || {};
  const ctx = await browser.newContext({ viewport: opts.viewport || { width: 1000, height: 800 } });
  const page = await ctx.newPage();
  page.errori = [];
  page.on('pageerror', e => page.errori.push('pageerror: ' + e.message));
  page.on('console', m => { if (m.type() === 'error') page.errori.push('console: ' + m.text()); });
  if (opts.init) await page.addInitScript(opts.init);
  await page.goto(URL + (hash || ''));
  return page;
}

/* visibile: attende fino a 1,5 s; per i controlli negativi si usa nascosto (nessuna attesa) */
const visibile = (page, sel) => page.locator(sel).first().waitFor({ state: 'visible', timeout: 1500 }).then(() => true, () => false);
const nascosto = async (page, sel) => !(await page.locator(sel).first().isVisible());
const btn = (page, nome) => page.getByRole('button', { name: nome, exact: true });

(async () => {
  const browser = await chromium.launch();
  try {
    /* 1. #palestra aperto da zero: almeno una voce, contatore, tasto in testata */
    let p = await pagina(browser, '#palestra');
    const voci = await p.locator('.pli').count();
    ok(voci >= 1, '#palestra mostra almeno una voce', 'voci=' + voci);
    const cont = (await p.locator('#pl-cnt').textContent()).trim();
    ok(/^\d+ esercizi[o]?$/.test(cont), 'contatore "N esercizi"', cont);
    ok(await visibile(p, '.top [data-go="palestra"]'), 'pulsante Palestra in testata');
    ok(await visibile(p, '.pli .chip'), 'chip di lezione/schema nella lista');

    /* 2. filtro che non trova nulla */
    await p.selectOption('#f-lez', 'bit');
    await p.selectOption('#f-g', '3');
    ok((await p.locator('#pl-list').textContent()).includes('nessun esercizio con questi filtri'),
       'filtro senza risultati (lezione 3, difficoltà 3): messaggio');
    ok(await p.locator('.pli').count() === 0, 'nessuna voce con il filtro vuoto');
    /* Azzera filtri: link visibile, rimette tutto a posto */
    ok(await visibile(p, '#f-reset'), '"Azzera filtri" visibile');
    await btn(p, 'Azzera filtri').click();
    ok(await p.locator('.pli').count() === voci, 'Azzera filtri: tornano tutte le voci');
    ok(await p.locator('#f-lez').inputValue() === '' && await p.locator('#f-g').inputValue() === '' &&
       await p.locator('#f-sch').inputValue() === '' && await p.locator('#f-st').inputValue() === '',
       'Azzera filtri: i quattro filtri tornano su "tutti"');
    await p.selectOption('#f-g', '');
    ok(await p.locator('.pli').count() === voci, 'azzerato il filtro tornano le voci');
    await p.selectOption('#f-st', 'fatti');
    ok(await p.locator('.pli').count() === 0, 'filtro "fatti" vuoto all\'inizio');
    await p.selectOption('#f-st', 'dafare');
    ok(await p.locator('.pli').count() === voci, 'filtro "da fare" mostra tutto all\'inizio');
    await p.selectOption('#f-st', '');
    await p.selectOption('#f-lez', 'cicli');
    const atteso = (campo, v) => p.evaluate(([c, x]) => PALESTRA.filter(e => c === 'g' ? e.g === x : e[c].indexOf(x) >= 0).length, [campo, v]);
    ok(await p.locator('.pli').count() === await atteso('lez', 'cicli'), 'filtro per lezione (cicli)');
    ok(await p.locator('#f-lez option').count() >= 7, 'il filtro lezione offre le lezioni 2-7 (tutti + almeno 6)');
    await p.selectOption('#f-lez', '');
    await p.selectOption('#f-sch', 'contatore');
    ok(await p.locator('.pli').count() === await atteso('schemi', 'contatore'), 'filtro per schema (contatore)');
    await p.selectOption('#f-sch', '');
    await p.selectOption('#f-g', '1');
    ok(await p.locator('.pli').count() === await atteso('g', '1'), 'filtro difficoltà 1');
    ok(await p.locator('.pli').count() < voci, 'il filtro difficoltà 1 restringe la lista');
    await p.selectOption('#f-g', '');
    ok(p.errori.length === 0, 'nessun errore in console (lista)', p.errori.join(' | '));
    await p.context().close();

    /* 3. #P.013 aperto direttamente */
    p = await pagina(browser, '#P.013');
    ok(await visibile(p, '#pex h1'), '#P.013 diretto: titolo visibile');
    const h1 = (await p.locator('#pex h1').textContent()) || '';
    ok(h1.trim().length > 0, '#P.013: titolo non vuoto', h1);
    ok(await visibile(p, '#pex .prova'), '#P.013: riquadro Prova con visibile');

    /* 4. indizi in sequenza */
    ok(await btn(p, 'Indizio 1').isVisible(), 'Indizio 1 subito disponibile');
    ok(!(await btn(p, 'Indizio 2').isVisible()), 'Indizio 2 non visibile prima di Indizio 1');
    ok(!(await btn(p, 'Soluzione').isVisible()), 'Soluzione non visibile prima di Indizio 2');
    ok(await nascosto(p, '#pex .ind1'), 'testo di Indizio 1 nascosto');
    await btn(p, 'Indizio 1').click();
    ok(await visibile(p, '#pex .ind1'), 'dopo il clic Indizio 1 è visibile');
    ok(await btn(p, 'Indizio 2').isVisible(), 'ora compare Indizio 2');
    ok(!(await btn(p, 'Soluzione').isVisible()), 'Soluzione ancora nascosta');
    ok(await p.locator('#pex .ind1 a[href^="#schema-"]').count() >= 1, 'Indizio 1 ha il link alla scheda');
    await btn(p, 'Indizio 2').click();
    ok(await visibile(p, '#pex .ind2'), 'Indizio 2 visibile');
    await btn(p, 'Soluzione').click();
    ok(await visibile(p, '#pex details.sol > :not(summary)'), 'soluzione visibile');
    ok(await p.evaluate(() => localStorage.getItem('c89p:aiuto:P.013')) === '3', 'aiuto salvato = 3');
    await p.reload();
    ok(await visibile(p, '#pex .ind1') && await visibile(p, '#pex .ind2'), 'dopo ricarica gli indizi aperti restano');
    ok(await visibile(p, '#pex details.sol > :not(summary)'), 'dopo la ricarica anche la soluzione resta aperta');

    /* 5. segna come fatto + ricarica */
    await btn(p, 'Segna come fatto').click();
    ok(await p.evaluate(() => localStorage.getItem('c89p:fatto:P.013')) === '1', 'chiave c89p:fatto:P.013 = 1');
    await p.reload();
    ok(await visibile(p, '#pex .done-b'), 'dopo la ricarica resta fatto');
    await p.goto(URL + '#palestra');
    ok(await visibile(p, '.pli.fatto'), 'la lista segna l\'esercizio come fatto');
    await p.selectOption('#f-st', 'fatti');
    ok(await p.locator('.pli').count() >= 1, 'filtro "fatti" lo trova');
    await p.selectOption('#f-st', 'dafare');
    ok(await p.locator('.pli.fatto').count() === 0 && await p.locator('.pli').count() === (await p.evaluate(() => PALESTRA.length)) - 1,
       'fatto: il filtro "da fare" non lo mostra più');
    ok(p.errori.length === 0, 'nessun errore in console (esercizio)', p.errori.join(' | '));

    /* 6. collegamenti: chip e schede */
    await p.goto(URL + '#palestra');
    await p.selectOption('#f-st', '');
    await p.locator('.pli:has(.chip[data-go^="schema-"]) a.t').first().click();
    ok(/#P\.\d+$/.test(p.url()), 'clic su una voce apre #P.NNN', p.url());
    ok(await p.locator('#pex .meta .chip').count() >= 2, 'chip di lezione e schema come link');
    await p.locator('#pex .meta .chip[data-go^="schema-"]').first().click();
    ok(await visibile(p, '#sch h1') && /#schema-/.test(p.url()), 'chip schema apre la scheda');
    ok(await p.locator('#sch a[href^="#P."]').count() >= 1, 'la scheda elenca l\'esercizio della palestra');
    await p.locator('#sch a[href^="#P."]').first().click();
    ok(await visibile(p, '#pex h1'), 'dalla scheda si torna all\'esercizio');
    await p.locator('#pex .meta .chip[data-go="cicli"]').first().click();
    ok(await visibile(p, '#les h1'), 'chip lezione apre la lezione');
    await p.goto(URL + '#schema-contatore');
    ok(await visibile(p, '#sch h1'), '#schema-ID aperto da zero');
    await p.context().close();

    /* 6b. precedente / successivo seguono la lista filtrata */
    p = await pagina(browser, '#palestra');
    await p.selectOption('#f-lez', 'decisioni');
    const ids = await p.locator('.pli a.t').evaluateAll(a => a.map(x => x.getAttribute('data-go')));
    ok(ids.length >= 3, 'lezione 4: almeno 3 esercizi nella lista filtrata', ids.join(','));
    await p.locator('.pli a.t').first().click();
    ok(await p.locator('#pex .nav2 .pv').count() === 0, 'il primo della lista non ha "Precedente"');
    await p.getByRole('button', { name: /^Successivo/ }).click();
    ok(p.url().endsWith('#' + ids[1]), '"Successivo" porta al secondo della lista filtrata', p.url() + ' vs ' + ids[1]);
    await p.getByRole('button', { name: /^Successivo/ }).click();
    ok(p.url().endsWith('#' + ids[2]), '"Successivo" porta al terzo della lista filtrata', p.url());
    await p.getByRole('button', { name: /^Precedente/ }).click();
    ok(p.url().endsWith('#' + ids[1]), '"Precedente" torna al secondo', p.url());
    await p.goto(URL + '#' + ids[ids.length - 1]);
    ok(await p.locator('#pex .nav2 .nx').count() === 0 && await p.locator('#pex .nav2 .pv').count() === 1, 'l\'ultimo della lista filtrata non ha "Successivo"');
    await p.context().close();

    /* 6c. hash "pericolosi" non rompono la pagina */
    for (const h of ['#constructor', '#__proto__', '#toString', '#schema-constructor', '#hasOwnProperty/x']) {
      p = await pagina(browser, h);
      await p.waitForTimeout(100);
      ok(await visibile(p, '#v-map.on') && p.errori.length === 0, 'hash ' + h + ' apre la mappa senza errori', p.errori.join(' | '));
      await p.context().close();
    }

    /* 7. localStorage che lancia eccezioni */
    const rotto = () => {
      Storage.prototype.getItem = function () { throw new Error('storage rotto'); };
      Storage.prototype.setItem = function () { throw new Error('storage rotto'); };
    };
    p = await pagina(browser, '#palestra', { init: rotto });
    ok(await p.locator('.pli').count() >= 1, 'storage rotto: la lista si apre');
    await p.locator('.pli a.t').first().click();
    ok(await visibile(p, '#pex h1'), 'storage rotto: l\'esercizio si apre');
    await btn(p, 'Indizio 1').click();
    ok(await visibile(p, '#pex .ind1'), 'storage rotto: gli indizi funzionano nella sessione');
    await btn(p, 'Segna come fatto').click();
    await p.goto(URL + '#programma');
    ok(await visibile(p, '#les h1'), 'storage rotto: le lezioni si aprono');
    ok(p.errori.length === 0, 'storage rotto: nessun errore in console', p.errori.join(' | '));
    await p.context().close();

    /* 9. percorso a tappe */
    const tappa = page => page.locator('#les section[data-tappa]').evaluateAll(a => a.map(x => x.dataset.tappa));
    p = await pagina(browser, '#array/vedere');
    ok(JSON.stringify(await tappa(p)) === '["vedere"]', '#array/vedere mostra solo la tappa vedere', JSON.stringify(await tappa(p)));
    ok(await visibile(p, '#les section[data-tappa=vedere] .trace'), '#array/vedere: la traccia è visibile');
    await p.goto(URL + '#array/capire');
    ok(JSON.stringify(await tappa(p)) === '["capire"]', '#array/capire mostra solo capire');
    await p.goto(URL + '#array/allenarsi');
    ok(JSON.stringify(await tappa(p)) === '["allenarsi"]' && await visibile(p, '#les details.gr'), '#array/allenarsi mostra i gradini');
    await p.context().close();

    /* prima visita: capire; Avanti, Avanti, Lezione completata */
    p = await pagina(browser, '#array');
    ok(JSON.stringify(await tappa(p)) === '["capire"]', '#array alla prima visita apre capire', JSON.stringify(await tappa(p)));
    ok(await visibile(p, '.tsb'), 'barra delle tappe visibile');
    ok(await p.locator('.tsb .tp').count() === 3, 'barra delle tappe: 3 tappe per la lezione 8');
    await p.getByRole('button', { name: /^Avanti/ }).click();
    await p.waitForSelector('#les section[data-tappa=vedere]');
    ok(p.url().endsWith('#array/vedere') && JSON.stringify(await tappa(p)) === '["vedere"]', '"Avanti" porta a vedere', p.url());
    await p.getByRole('button', { name: /^Avanti/ }).click();
    await p.waitForSelector('#les section[data-tappa=allenarsi]');
    ok(p.url().endsWith('#array/allenarsi') && JSON.stringify(await tappa(p)) === '["allenarsi"]', 'secondo "Avanti" porta ad allenarsi', p.url());
    ok(await p.getByRole('button', { name: /^Avanti/ }).count() === 0, 'nell\'ultima tappa non c\'è "Avanti"');
    ok(await p.locator('#ptx').textContent().then(t => /^0 di \d+ lezioni/.test(t.trim())), 'contatore a 0', await p.locator('#ptx').textContent());
    await p.getByRole('button', { name: /^Lezione completata/ }).click();
    await p.waitForFunction(() => !location.hash.startsWith('#array'));
    const dopo = p.url().split('#')[1];
    ok(/^[a-z0-9]+\/capire$/.test(dopo) && dopo.split('/')[0] !== 'array', '"Lezione completata" porta a un\'altra lezione, tappa 1', p.url());
    ok(await p.locator('#ptx').textContent().then(t => /^1 di \d+ lezioni/.test(t.trim())), 'contatore a 1', await p.locator('#ptx').textContent());
    ok(await p.evaluate(() => localStorage.getItem('c89v2:array')) === '1', 'chiave c89v2:array = 1');
    ok(await p.evaluate(() => localStorage.getItem('c89v2:tappa:array')) === 'allenarsi', 'tappa ricordata: allenarsi');
    await p.context().close();

    /* home: Continua da qui */
    p = await pagina(browser, '');
    ok(await visibile(p, '#go') && /Continua da qui/.test(await p.locator('#go').textContent()), 'home: pulsante "Continua da qui"');
    ok(await p.locator('#go').getAttribute('data-go') === 'macchina', 'home: parte dalla lezione 1');
    ok(await p.locator('.line .st').count() === await p.evaluate(() => META.length), 'home: una tappa per lezione nel percorso');
    ok(await p.locator('.trio .tile').count() === 3, 'home: tre riquadri Schemi, Palestra, Esame');
    await p.evaluate(() => localStorage.setItem('c89v2:macchina', '1'));
    await p.reload();
    ok(await p.locator('#go').getAttribute('data-go') === 'programma', 'home: dopo la lezione 1 propone la 2');
    ok(await p.locator('.st.ok').count() === 1 && await p.locator('.st.now').count() === 1, 'home: una tappa fatta, una attuale');
    await p.goto(URL + '#programma/vedere');
    await p.goto(URL + '#mappa');
    await p.locator('#go').click();
    await p.waitForSelector('#les section[data-tappa]');
    ok(JSON.stringify(await tappa(p)) === '["vedere"]', '"Continua da qui" riapre la tappa ricordata', JSON.stringify(await tappa(p)));
    await p.context().close();

    /* tutte le lezioni fatte */
    p = await pagina(browser, '', { init: () => { try { ['macchina','programma','lab','bit','decisioni','cicli','metodo','algoritmi','array','algarray','stringhe','matrici','funzioni','puntatori','parametri','struct','ricorsione','progric','dinamica','liste','file','esame'].forEach(i => localStorage.setItem('c89v2:' + i, '1')); } catch (e) {} } });
    ok(await visibile(p, '#go') && await p.locator('#go').getAttribute('data-go') === 'esame', 'tutte fatte: "Continua da qui" propone l\'esame', await p.locator('#go').getAttribute('data-go'));
    ok(await p.locator('.st.now').count() === 0 && p.errori.length === 0, 'tutte fatte: nessuna tappa attuale, nessun errore', p.errori.join(' | '));
    await p.context().close();

    /* deep link a un esercizio */
    p = await pagina(browser, '#array/ex-08.2.1');
    ok(JSON.stringify(await tappa(p)) === '["allenarsi"]', 'deep link a un esercizio apre allenarsi', JSON.stringify(await tappa(p)));
    ok(await p.evaluate(() => { const e = document.getElementById('ex-08.2.1'); return !!e && !!e.closest('details.gr') && e.closest('details.gr').open; }), 'deep link: il gradino che contiene l\'esercizio è aperto');
    await p.waitForTimeout(300);
    ok(await p.evaluate(() => { const r = document.getElementById('ex-08.2.1').getBoundingClientRect(); return r.top < innerHeight && r.bottom > 0 && r.top >= 0; }), 'deep link: l\'esercizio è nel viewport');
    ok(p.errori.length === 0, 'deep link: nessun errore', p.errori.join(' | '));
    await p.context().close();

    /* lezione senza scala */
    p = await pagina(browser, '#esame');
    ok(JSON.stringify(await tappa(p)) === '["capire"]', '#esame ha solo la tappa capire', JSON.stringify(await tappa(p)));
    ok(await p.locator('.tsb .tp').count() === 1, '#esame: la barra elenca solo le tappe presenti');
    ok(await p.getByRole('button', { name: /^Avanti/ }).count() === 0, '#esame: nessun "Avanti"');
    ok(await visibile(p, '#les .fin'), '#esame: "Lezione completata" in fondo');
    await p.context().close();

    /* storage rotto: home e tappe */
    p = await pagina(browser, '', { init: rotto });
    ok(await visibile(p, '#go'), 'storage rotto: la home si apre');
    await p.goto(URL + '#array/vedere');
    await p.getByRole('button', { name: /^Avanti/ }).click();
    await p.waitForSelector('#les section[data-tappa=allenarsi]');
    ok(JSON.stringify(await tappa(p)) === '["allenarsi"]', 'storage rotto: le tappe funzionano');
    await p.getByRole('button', { name: /^Lezione completata/ }).click();
    ok(await p.locator('#ptx').textContent().then(t => /^1 di/.test(t.trim())), 'storage rotto: il progresso resta in memoria');
    ok(p.errori.length === 0, 'storage rotto (tappe): nessun errore in console', p.errori.join(' | '));
    await p.context().close();

    /* schemi e palestra */
    p = await pagina(browser, '#schemi');
    ok(await visibile(p, '#sch .why'), 'schemi: riquadro "A cosa servono"');
    ok(await p.locator('#sch .sr').count() === await p.evaluate(() => SCHEMI.length), 'schemi: una riga per scheda');
    ok(await p.locator('#sch .sr .d').evaluateAll(a => a.every(x => x.textContent.trim().length > 5)), 'schemi: ogni riga ha la frase "cosa"');
    ok(await p.locator('#sch h3').count() >= 5, 'schemi: righe raggruppate per lezione');
    await p.goto(URL + '#palestra');
    ok(await visibile(p, '#pal details.how > summary') && (await p.locator('#pal details.how > summary').textContent()).includes('Come funziona'), 'palestra: istruzioni in "Come funziona"');
    ok(await p.locator('#pal details.how').evaluate(d => !d.open), 'palestra: "Come funziona" chiuso all\'inizio');
    await p.context().close();

    /* scansione dei link interni */
    p = await pagina(browser, '');
    const rotti = await p.evaluate(() => {
      const ids = new Set(META.map(m => m.id)), sc = new Set(SCHEMI.map(s => s.id)), pa = new Set(PALESTRA.map(e => e.id));
      const tappe = ['capire', 'vedere', 'allenarsi'];
      const bad = [];
      const ctrl = (t, dove) => {
        if (!t || t === 'mappa' || t === 'schemi' || t === 'palestra') return;
        if (ids.has(t) || pa.has(t)) return;
        if (t.startsWith('schema-') && sc.has(t.slice(7))) return;
        const k = t.indexOf('/');
        if (k > 0 && ids.has(t.slice(0, k))) {
          const r = t.slice(k + 1), tp = document.getElementById('L-' + t.slice(0, k));
          if (tappe.includes(r) && tp.content.querySelector('section[data-tappa=' + r + ']')) return;
          if (r.startsWith('ex-') && tp.content.querySelector('[id="' + r + '"]')) return;
        }
        bad.push(dove + ' -> ' + t);
      };
      document.querySelectorAll('template').forEach(tp => {
        tp.content.querySelectorAll('a[href^="#"]').forEach(a => ctrl(a.getAttribute('href').slice(1), tp.id));
        tp.content.querySelectorAll('[data-go]').forEach(a => ctrl(a.dataset.go, tp.id));
      });
      return bad;
    });
    ok(rotti.length === 0, 'link interni: 0 rotti (anche dentro le tappe)', rotti.slice(0, 5).join(' ; '));
    await p.context().close();

    /* 8. 375 px: niente scorrimento orizzontale */
    for (const h of ['#palestra', '#P.013', '', '#array/capire', '#array/vedere', '#array/allenarsi', '#schemi', '#schema-contatore', '#esame']) {
      p = await pagina(browser, h, { viewport: { width: 375, height: 700 } });
      await p.waitForTimeout(100);
      const d = await p.evaluate(() => [document.documentElement.scrollWidth, window.innerWidth]);
      ok(d[0] <= d[1], '375px senza scorrimento orizzontale (' + (h || 'mappa') + ')', d.join('>'));
      if (shot && h === '#P.013') {
        await btn(p, 'Indizio 1').click();
        await p.screenshot({ path: shot.replace(/(\.png)?$/, '-esercizio.png'), fullPage: true });
      }
      if (shot && h === '#palestra') await p.screenshot({ path: shot.replace(/(\.png)?$/, '-lista.png'), fullPage: true });
      await p.context().close();
    }
  } catch (e) {
    console.log('ERRORE nel test: ' + e.message);
    fail = 1;
  }
  await browser.close();
  console.log(fail ? 'TEST FALLITI' : 'TUTTI I TEST PASSATI');
  process.exit(fail);
})();
