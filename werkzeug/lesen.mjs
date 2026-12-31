// lesen.mjs: Spieldateien und installierte Mods ansehen, nur lesend. Aufruf über ev.mjs: lies | ordner | suche | mods
import path from 'path'; import { spiel, mods } from './pak.mjs';
const P = path.posix;
const TEXT = /\.(c|et|conf|layout|emat|ent|layer|meta|st|gproj|xml|json|txt)$/i;

/** Eingabe vereinheitlichen: Anführungszeichen, Kennung, "$ArmaReforger:", Rückstriche und Schrägstriche am Rand weg */
export const sauber = s => String(s).trim().replace(/^["']|["']$/g, '').replace(/^\{[0-9A-Fa-f]{16}\}/, '').replace(/^\$?\w+:(?=\w)/, '').replace(/\\/g, '/').replace(/^\.?\/+|\/+$/g, '');
/** Dateien zu einer Eingabe: genauer Pfad, sonst Pfadende, sonst Name ohne Endung, sonst Namensteil. Immer die genaueste Stufe mit Treffern. */
export function finde(pfade, eingabe) {
  const q = sauber(eingabe).toLowerCase(); if (!q) return { stufe: null, treffer: [] }; const K = pfade.map(p => [p, p.toLowerCase()]);
  for (const [stufe, f] of [['genau', k => k === q], ['pfadende', k => k.endsWith('/' + q)], ['name', k => k.slice(0, k.length - P.extname(k).length).endsWith('/' + q)], ['namensteil', k => (q.includes('/') ? k : P.basename(k)).includes(q)]]) {
    const t = K.filter(([, k]) => f(k)).map(([p]) => p); if (t.length) return { stufe, treffer: t.sort((a, b) => a.length - b.length || (a < b ? -1 : 1)) }; }
  return { stufe: null, treffer: [] };
}
/** Ausschnitt aus einem Text; sagt immer, wenn etwas fehlt */
export function ausschnitt(text, von = 1, zeilen = 150, breite = 300) {
  const z = text.replace(/\r\n?/g, '\n').replace(/\n$/, '').split('\n'); von = Math.max(1, Math.min(von, z.length)); const t = z.slice(von - 1, von - 1 + zeilen), rest = z.length - (von - 1 + t.length);
  const aus = t.map((x, i) => `${von + i}: ` + (x.length <= breite ? x : x.slice(0, breite) + ` ...[+${x.length - breite} Zeichen]`));
  if (von > 1) aus.unshift(`... Zeilen 1 bis ${von - 1} ausgelassen`); if (rest > 0) aus.push(`... ${rest} weitere Zeilen, weiter mit --von=${von + t.length}`); return aus.join('\n');
}
function zeige(q, p, o) {
  const b = q.lies(p), g = q.kennung?.(p); console.log(`== ${p}${g ? `  {${g}}` : ''}  ${b.length} Bytes`);
  console.log(!b.length ? 'leer' : b.includes(0) ? 'binär, kein Text' : ausschnitt(b.toString('utf8'), +o.von || 1, +o.zeilen || 150, +o.breite || 300));
}
function liesAus(q, e, o) { // 0 = gezeigt, 1 = nichts oder nicht eindeutig
  const f = finde(q.pfade(), e); if (!f.treffer.length) { console.log('nicht gefunden: ' + e); return 1; }
  if (f.treffer.length > 1 && f.stufe !== 'genau') { console.log(`${f.treffer.length} Dateien passen auf "${e}" (${f.stufe}), bitte genauer:`); for (const p of f.treffer.slice(0, 25)) console.log('  ' + p); if (f.treffer.length > 25) console.log(`  ... ${f.treffer.length - 25} weitere`); return 1; }
  zeige(q, f.treffer[0], o); return 0;
}
function sucheIn(q, muster, filter, max) {
  const re = new RegExp(muster), fi = new RegExp(filter, 'i'); let n = 0, dateien = 0;
  for (const p of q.pfade()) { if (!TEXT.test(p) || !fi.test(p)) continue; const t = q.lies(p).toString('utf8'); if (!re.test(t)) continue; dateien++;
    t.split(/\r?\n/).forEach((z, i) => { if (re.test(z) && ++n <= max) console.log(`${p}:${i + 1}: ${z.trim().slice(0, 170)}`); }); }
  console.log(n ? `${n} Stellen in ${dateien} Dateien${n > max ? `, gezeigt ${max} (--max=)` : ''}` : 'nichts gefunden'); return n ? 0 : 1;
}

/** "Datei.c:70-130" oder "Datei.c:70" -> eigener Ausschnitt je Datei. Ohne Angabe gelten --von und --zeilen */
export function stelle(eingabe, o = {}) { const m = /^(.+?):(\d+)(?:-(\d+))?$/.exec(eingabe); if (!m) return [eingabe, o]; return [m[1], { ...o, von: +m[2], ...(m[3] ? { zeilen: Math.max(1, m[3] - m[2] + 1) } : {}) }]; }
/** Mehrere Fragen in einem Aufruf, getrennt durch ein einzelnes "+" */
export function fragen(arg) { const L = [[]]; for (const a of arg) if (a === '+') L.push([]); else L[L.length - 1].push(a); return L.filter(f => f.length); }

export async function lies(eingaben, o) { eingaben = eingaben.filter(e => e !== '+'); if (!eingaben.length) { console.log('lies <Pfad oder Name>[:von-bis] ... [--von=1] [--zeilen=150] [--breite=300]'); return 2; } const s = await spiel(); return Math.max(...eingaben.map(e => liesAus(s, ...stelle(e, o)))); }
export async function suche(arg, o) {
  const L = fragen(arg); if (!L.length) { console.log('suche "<Regex>" ["<Pfadfilter>"] [+ "<Regex>" ["<Pfadfilter>"] ...] [--max=40]'); return 2; }
  const s = await spiel(); return Math.max(...L.map(([muster, filter = '\\.c$']) => { if (L.length > 1) console.log('## ' + muster); return sucheIn(s, muster, filter, +o.max || 40); }));
}
export async function ordner([eingabe = ''], o) {
  const alle = (await spiel()).pfade(), q = sauber(eingabe).toLowerCase(), D = new Map(); // Ordner -> Zahl der Dateien darunter
  for (const p of alle) for (let d = P.dirname(p); d !== '.'; d = P.dirname(d)) D.set(d, (D.get(d) || 0) + 1);
  const max = +o.max || 60, K = [...D.keys()], ende = K.filter(d => d.toLowerCase().endsWith('/' + q)), genau = K.find(d => d.toLowerCase() === q) || (q.includes('/') && ende.length === 1 ? ende[0] : undefined), t = genau ? [...D.keys()].filter(d => P.dirname(d) === genau) : [...D.keys()].filter(d => !q ? !d.includes('/') : q.includes('/') ? d.toLowerCase().endsWith('/' + q) : P.basename(d).toLowerCase().includes(q));
  if (genau) console.log(`== ${genau}/  ${D.get(genau)} Dateien`); for (const d of t.sort().slice(0, max)) console.log(`  ${d}/  ${D.get(d)}`); if (t.length > max) console.log(`  ... ${t.length - max} weitere (--max=)`);
  const f = alle.filter(p => genau ? P.dirname(p) === genau : q && P.basename(p).toLowerCase().includes(q)).sort(); for (const p of f.slice(0, max)) console.log('  ' + (genau ? P.basename(p) : p)); if (f.length > max) console.log(`  ... ${f.length - max} weitere Dateien (--max=)`);
  if (!t.length && !f.length) { console.log('nichts gefunden: ' + eingabe); return 1; } return 0;
}
export async function modLesen([muster, was = 'version', arg, filter = '.'], o) {
  if (!muster || !['version', 'liste', 'suche', 'lies'].includes(was) || (was === 'suche' || was === 'lies') && !arg) { console.log('mods <Mod-Teil> [version | liste ["<Regex>"] | suche "<Regex>" ["<Pfadfilter>"] | lies <Pfad oder Name>]'); return 2; }
  const L = mods(muster); if (!L.length) { console.log('nicht installiert: ' + muster); return 1; } let gut = false;
  for (const m of L) { console.log(`## ${m.ordner}  Version ${m.version || '?'}`); if (was === 'version') { gut = true; continue; } const q = await m.oeffnen(); if (!q) { console.log('kein Paket'); continue; }
    if (was === 'liste') { const t = q.pfade().filter(p => new RegExp(arg || '.', 'i').test(p)), max = +o.max || 200; for (const p of t.slice(0, max)) console.log('  ' + p); if (t.length > max) console.log(`  ... ${t.length - max} weitere (--max=)`); gut ||= t.length > 0; }
    else if ((was === 'suche' ? sucheIn(q, arg, filter, +o.max || 40) : liesAus(q, arg, o)) === 0) gut = true; }
  return gut ? 0 : 1;
}
