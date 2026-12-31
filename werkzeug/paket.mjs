// paket.mjs: Inhalt eines gepackten Addons, Entwicklungsreste, fehlende Verweise auf eigene Dateien
import fs from 'fs'; import path from 'path';

/** Dateiliste aus dem FILE-Block einer .pak: [{ name, groesse }] */
export function dateien(b) {
  let o = 12; const F = [];
  while (o + 8 <= b.length) { const id = b.toString('latin1', o, o + 4), n = b.readUInt32BE(o + 4), s = o + 8;
    if (id === 'FILE') { let p = s; const lies = vor => { const art = b[p++], l = b[p++], name = b.toString('utf8', p, p + l); p += l; const voll = vor ? vor + '/' + name : name;
        if (art === 0) { let k = b.readUInt32LE(p); p += 4; while (k--) lies(voll); } else { F.push({ name: voll.replace(/^\/+/, ''), groesse: b.readUInt32LE(p + 4) }); p += 24; } }; lies(''); }
    o = s + n; }
  return F;
}
/** Verweise {KENNUNG}Pfad auf eigene Dateien (EV im Pfad), die nicht im Paket sind. Die .st packt auch das Spiel nicht mit. */
export function fehlendeVerweise(texte, namen) {
  const da = new Set(namen.map(n => n.toLowerCase())), fehlt = new Set();
  for (const [datei, t] of texte) for (const m of t.matchAll(/\{[0-9A-F]{16}\}([^"\s]+)/g)) if (/(^|\/)EV(_|\/)/.test(m[1]) && !/\.st$/.test(m[1]) && !da.has(m[1].toLowerCase())) fehlt.add(`${m[1]} <- ${datei}`); return [...fehlt];
}
export function paketInhalt(pak, quelle) {
  const F = dateien(fs.readFileSync(pak)), namen = F.map(f => f.name), kb = n => Math.round(n / 1024) + ' KB', art = {}; for (const f of F) { const e = path.extname(f.name) || '?'; (art[e] ??= [0, 0])[0]++; art[e][1] += f.groesse; }
  const alle = d => fs.readdirSync(d, { withFileTypes: true }).flatMap(e => e.isDirectory() ? alle(path.join(d, e.name)) : [path.join(d, e.name)]);
  const texte = alle(quelle).filter(p => /\.(et|conf|layout|c|gproj|ent|layer)$/.test(p)).map(p => [path.basename(p), fs.readFileSync(p, 'utf8')]);
  const entwicklung = namen.filter(n => /WorkbenchGame|EV_Test|\.meta$/i.test(n)), fehlt = fehlendeVerweise(texte, namen), lizenz = texte.some(([n, t]) => n.endsWith('.c') && /General Public License/i.test(t)); // .txt kommt nicht ins Paket (F80)
  return { entwicklung, fehlt, lizenz, text: [`Paket ${kb(fs.statSync(pak).size)}, ${F.length} Dateien: ` + Object.entries(art).map(([e, [n, g]]) => `${e} ${n}x ${kb(g)}`).join(' | '), 'Entwicklungsteile: ' + (entwicklung.join(', ') || 'keine'), 'fehlende Verweise: ' + (fehlt.join(', ') || 'keine'), 'Lizenzhinweis in einer .c: ' + (lizenz ? 'ja' : 'FEHLT')].join('\n') };
}
