// release.mjs: Vor- und Nachprüfung einer Version (Skill veroeffentlichen). Legt keinen Commit und keinen Tag an. Nur "hochladen" veröffentlicht etwas.
// Ende: 0 = bereit, 1 = etwas fehlt, 2 = nur noch offene Punkte
import fs from 'fs'; import path from 'path'; import { spawn, spawnSync } from 'child_process';
import { WURZEL, WZ, MOD, SPIEL, WBEXE, PIDDATEI, ADDONDIRS, REPO, SEITE } from './pfade.mjs'; import { lies as roh, workbenches, packeNach } from './workbench.mjs'; import { paketInhalt } from './paket.mjs'; import { schritte } from './schritte.mjs';

const lies = p => roh(path.join(WURZEL, p)).replace(/\r\n/g, '\n'), lauf = (p, a) => { const r = spawnSync(p, a, { encoding: 'utf8', windowsHide: true }); return r.status === 0 ? r.stdout.trim() : null; }, git = (...a) => lauf('git', ['-C', WURZEL, ...a]);
export const nummer = v => /^\d+\.\d+\.\d+$/.test(v || '') ? v.split('.').map(Number) : null;
export const groesser = (a, b) => { for (let i = 0; i < 3; i++) if (a[i] !== b[i]) return a[i] > b[i]; return false; };
export const GRENZEN = { name: 30, summary: 200 /* so der Dialog am 30.12.2026 (F111), das Wiki nennt 1024 */, description: 5000, changelog: 30000, bild: 2 * 1024 * 1024 };
const letzte = () => (git('tag', '--list', 'v*') || '').split('\n').map(t => t.slice(1)).filter(nummer).sort((a, b) => groesser(nummer(a), nummer(b)) ? 1 : -1).pop() || null;

export const frisch = url => url + (url.includes('?') ? '&' : '?') + 't=' + Date.now(); // sonst kommt eine Stunden alte Kopie aus dem Zwischenspeicher (F113)
async function hole(url) { try { const r = await fetch(frisch(url), { signal: AbortSignal.timeout(25000), cache: 'no-store' }); return r.ok ? await r.text() : null; } catch { return null; } }
/** Öffentliche Seite des Workshops; null = nicht erreichbar oder noch nie hochgeladen */
async function workshop() { const guid = /GUID "([0-9A-F]{16})"/.exec(lies('mod/addon.gproj'))?.[1]; if (!guid) return null;
  try { const a = JSON.parse(/__NEXT_DATA__" type="application\/json">([\s\S]*?)<\/script>/.exec(await hole('https://reforger.armaplatform.com/workshop/' + guid))[1]).props.pageProps.asset; return { nummer: a.currentVersionNumber, summary: a.summary || '', description: a.description || '' }; } catch { return null; } }

/** workshop/TEXTE.md: Angaben, Texte in Codeblöcken, Bildertabelle */
export function zerlege(t) {
  const block = n => new RegExp(`^## ${n}[^\\n]*\\n+\`\`\`text\\n([\\s\\S]*?)\\n\`\`\``, 'm').exec(t)?.[1] || '', feld = n => new RegExp(`^\\| ${n} \\| ([^|]*) \\|`, 'm').exec(t)?.[1].trim() || '';
  return { version: feld('Version'), name: feld('Project Name'), summary: block('Summary'), description: block('Description'), changelog: block('Changelog'), changelogNummer: /^## Changelog (\S+)/m.exec(t)?.[1] || '', bilder: [...t.matchAll(/^\| `([^`]+\.(?:jpg|png))` \|/gm)].map(m => m[1]) };
}
export const abschnitt = (changelog, v) => new RegExp(`^## ${String(v).replaceAll('.', '\\.')}[^\\n]*\\n([\\s\\S]*?)(?=^## |$(?![\\s\\S]))`, 'm').exec(changelog)?.[1].trim() || '';

/** alles, was die Vorprüfung braucht; getrennt, damit die Gegenprobe Fehler einbauen kann */
export function sammle(version) {
  const doku = d => fs.readdirSync(path.join(WURZEL, d), { withFileTypes: true }).flatMap(e => e.isDirectory() ? doku(d + '/' + e.name) : /\.md$/.test(e.name) ? [{ datei: (d + '/' + e.name).replace(/^docs\//, ''), text: lies(d + '/' + e.name) }] : []);
  const W = path.join(WURZEL, 'workshop');
  return { version, letzte: letzte(), modDa: fs.existsSync(path.join(MOD, 'addon.gproj')), helfer: fs.existsSync(path.join(MOD, 'Scripts/WorkbenchGame')), schritte: schritte(), changelog: lies('CHANGELOG.md'), versionJson: (() => { try { return JSON.parse(lies('version.json')).version; } catch { return null; } })(),
    texte: lies('workshop/TEXTE.md'), bilder: fs.existsSync(W) ? fs.readdirSync(W).filter(f => /\.(jpe?g|png)$/i.test(f)).map(f => ({ datei: f, groesse: fs.statSync(path.join(W, f)).size })) : [], doku: doku('docs'), nav: [...lies('zensical.toml').matchAll(/"([^"]+\.md)"/g)].map(m => m[1]),
    workbench: workbenches().length, offen: (git('status', '--porcelain') || '').split('\n').filter(Boolean).length, ungesendet: +(git('rev-list', '--count', '@{u}..HEAD') ?? 1) };
}
export const PUNKTE = ['Nummer', 'Schritte', 'Änderungsliste', 'Beschreibung', 'Doku', 'Zustand'];
/** [{ art: FEHLT | OFFEN, punkt, text }]; FEHLT = beheben, OFFEN = nur mit dem Ja des Nutzers so lassen */
export function vorpruefung(k) {
  const r = [], F = (punkt, text) => r.push({ art: 'FEHLT', punkt, text }), O = (punkt, text) => r.push({ art: 'OFFEN', punkt, text }), n = nummer(k.version), t = zerlege(k.texte);
  if (!n) F('Nummer', 'als x.y.z angeben'); else { if (k.letzte && k.letzte !== k.version && !groesser(n, nummer(k.letzte))) F('Nummer', `${k.version} ist nicht größer als ${k.letzte} im Repo`); if (nummer(k.workshop?.nummer) && !groesser(n, nummer(k.workshop.nummer))) F('Nummer', `${k.version} ist nicht größer als ${k.workshop.nummer} im Workshop`); }
  if (!k.workshop) O('Nummer', 'Workshop-Seite nicht erreichbar oder erste Version: Die erste lädt der Nutzer im Dialog hoch');
  if (k.versionJson !== k.version) F('Nummer', `version.json nennt ${k.versionJson || 'nichts'}`);
  if (!k.modDa) F('Schritte', 'es gibt noch keine Mod'); const drin = k.schritte.filter(s => s.nr >= 2); if (k.modDa && !drin.length) F('Schritte', 'kein Schritt ist über die Planung hinaus');
  for (const s of drin) if (!s.frei.includes(2)) F('Schritte', `${s.name}: Code ist in der Mod, Stopp 2 (Test) nicht freigegeben`); else if (s.nr < 6) O('Schritte', `${s.name}: nicht abgeschlossen (${s.naechster})`);
  if (n && !abschnitt(k.changelog, k.version)) F('Änderungsliste', `CHANGELOG.md hat keinen Text unter "## ${k.version}"`); if (/^## Unveröffentlicht/m.test(k.changelog) && abschnitt(k.changelog, 'Unveröffentlicht')) F('Änderungsliste', 'CHANGELOG.md: unter "Unveröffentlicht" steht noch Text');
  if (t.changelogNummer !== k.version || !t.changelog) F('Änderungsliste', `workshop/TEXTE.md: "## Changelog ${t.changelogNummer || '-'}" statt ${k.version}, oder leer`);
  if (t.version !== k.version) F('Beschreibung', `TEXTE.md nennt Version ${t.version || '-'} statt ${k.version}`); if (!t.summary || !t.description) F('Beschreibung', 'TEXTE.md: Summary oder Description fehlt');
  for (const f of ['name', 'summary', 'description', 'changelog']) if (t[f].length > GRENZEN[f]) F('Beschreibung', `TEXTE.md: ${f} hat ${t[f].length} Zeichen, erlaubt sind ${GRENZEN[f]}`); for (const w of ['ACE', 'GPL', SEITE]) if (!t.description.includes(w)) F('Beschreibung', `Description nennt "${w}" nicht`);
  for (const b of t.bilder) { const d = k.bilder.find(x => x.datei === b); if (!d) F('Beschreibung', `Bild ${b} fehlt in workshop/`); else if (d.groesse > GRENZEN.bild) F('Beschreibung', `Bild ${b} ist größer als 2 MB`); } if (!t.bilder.length) O('Beschreibung', 'kein Bild für den Workshop');
  if (!k.doku.find(d => d.datei === 'index.md')?.text.includes('Version ' + k.version)) F('Doku', `docs/index.md nennt nicht "Version ${k.version}"`);
  for (const p of k.nav) if (!k.doku.some(d => d.datei === p)) F('Doku', `zensical.toml verweist auf ${p}, die Seite fehlt`); for (const d of k.doku) { if (!k.nav.includes(d.datei)) F('Doku', `${d.datei} steht nicht in der Navigation`); if (/\bTODO\b|noch nicht geschrieben|folgt mit Schritt/i.test(d.text)) F('Doku', `${d.datei} ist noch nicht fertig`); }
  if (k.workbench) F('Zustand', 'eine Workbench läuft'); if (k.helfer) F('Zustand', 'Scripts/WorkbenchGame liegt in mod/, gehört nach mod-test/'); if (k.offen) F('Zustand', `${k.offen} Dateien nicht gesichert`); if (k.ungesendet) F('Zustand', `${k.ungesendet} Commits nicht hochgeladen`);
  return r;
}

const glatt = t => t.replace(/\r\n/g, '\n').trim();
/** Gründe, die den Upload verbieten. Das Ja des Nutzers gehört dazu: ohne seinen Wortlaut immer gesperrt */
export function sperren(k) {
  const m = [], w = k.workshop; if (!nummer(k.version)) m.push('Version als x.y.z angeben'); if (!k.freigabe) m.push('das Ja des Nutzers für genau diese Version fehlt (--freigabe="<Wortlaut>")'); if (!k.tagOben) m.push(`v${k.version} liegt nicht auf GitHub, erst dort veröffentlichen`);
  if (!k.stimmt) m.push(`der Ordner steht nicht sauber auf v${k.version}`); if (k.workbench) m.push('eine Workbench läuft'); if (k.fehlt) m.push(`Vorprüfung: ${k.fehlt} Punkte fehlen`);
  if (!w) { m.push('Workshop-Seite nicht erreichbar oder erste Version: Die lädt der Nutzer im Dialog hoch'); return m; }
  if (!nummer(w.nummer) || nummer(k.version) && !groesser(nummer(k.version), nummer(w.nummer))) m.push(`im Workshop steht schon ${w.nummer}`); for (const f of ['summary', 'description']) if (glatt(w[f]) !== glatt(k[f])) m.push(`${f} ist neu: Diese Version lädt der Nutzer im Dialog hoch, die Befehlszeile kann den Text nicht ändern`); return m;
}
export const befehl = (n, z) => ['-wbModule=ResourceManager', '-gproj', path.join(MOD, 'addon.gproj'), ...ADDONDIRS, '-publishAddon', '-publishAddonDir', path.join(z, 'paket'), '-publishAddonVersion', n, '-publishAddonChangeNoteFile', path.join(z, 'changelog.txt'), ...(fs.existsSync(path.join(z, 'bilder')) ? ['-publishAddonScreenshots', path.join(z, 'bilder')] : [])];
const tagOben = n => { const fern = git('ls-remote', 'origin', 'refs/tags/v' + n); return !!fern && fern.split(/\s/)[0] === git('rev-parse', 'v' + n); };
const stimmt = n => !git('status', '--porcelain') && git('rev-parse', `v${n}^{commit}`) === git('rev-parse', 'HEAD');

async function pruefen(n) {
  const k = sammle(n); k.workshop = await workshop(); const r = vorpruefung(k); for (const p of PUNKTE) { const m = r.filter(x => x.punkt === p); if (!m.length) console.log(`ok     ${p}`); for (const x of m) console.log(`${x.art.padEnd(6)} ${p}: ${x.text}`); }
  const f = r.filter(x => x.art === 'FEHLT').length, o = r.length - f; console.log(f ? `NICHT bereit: ${f} Punkte fehlen${o ? `, ${o} offen` : ''}` : o ? `bereit, wenn der Nutzer die ${o} offenen Punkte so lassen will` : 'bereit'); return f ? 1 : o ? 2 : 0;
}
async function material(n) { // Texte und Bilder für "Publish Project" bereitlegen
  if (!nummer(n) || !git('tag', '--list', 'v' + n)) { console.log(`Version ${n || '-'} hat keinen Tag. Erst GitHub, dann Workshop.`); return 1; } if (!stimmt(n)) { console.log(`Der Ordner steht nicht sauber auf v${n}.`); return 1; }
  const t = zerlege(lies('workshop/TEXTE.md')), z = path.join(WZ, 'workshop', n); fs.rmSync(z, { recursive: true, force: true }); fs.mkdirSync(z, { recursive: true }); for (const f of ['summary', 'description', 'changelog']) fs.writeFileSync(path.join(z, f + '.txt'), t[f]);
  for (const b of t.bilder) { fs.mkdirSync(path.join(z, 'bilder'), { recursive: true }); fs.copyFileSync(path.join(WURZEL, 'workshop', b), path.join(z, 'bilder', b)); }
  const w = await workshop(); console.log(`bereit: .wz/workshop/${n}/ | Workshop jetzt: ${w ? w.nummer : 'nicht erreichbar oder erste Version'}`); for (const f of ['summary', 'description']) console.log(`${f}: ${w && glatt(w[f]) === glatt(t[f]) ? 'unverändert' : 'NEU, der Nutzer setzt es im Dialog ein'}`); return 0;
}
async function hochladen(n, o) {
  const t = zerlege(lies('workshop/TEXTE.md')), k = sammle(n); k.workshop = await workshop(); const fehlt = vorpruefung(k).filter(x => x.art === 'FEHLT').length;
  const m = sperren({ version: n, freigabe: typeof o.freigabe === 'string' ? o.freigabe.trim() : '', tagOben: nummer(n) && tagOben(n), stimmt: nummer(n) && stimmt(n), workbench: workbenches().length, fehlt, workshop: k.workshop, summary: t.summary, description: t.description }); if (m.length) { console.log(m.map(x => 'GESPERRT ' + x).join('\n')); return 1; }
  if (await material(n)) return 1; const z = path.join(WZ, 'workshop', n); fs.writeFileSync(path.join(z, 'freigabe.txt'), `${new Date().toISOString()} ${n}: ${o.freigabe}\n`);
  const pak = packeNach(path.join(z, 'paket')); if (!pak) return 1; const i = paketInhalt(pak, MOD); console.log(i.text); if (i.entwicklung.length || i.fehlt.length || !i.lizenz) { console.log('Paket nicht in Ordnung, nichts hochgeladen'); return 1; }
  const p = spawn(WBEXE, befehl(n, z), { cwd: SPIEL, stdio: 'ignore' }); fs.mkdirSync(path.dirname(PIDDATEI), { recursive: true }); fs.writeFileSync(PIDDATEI, String(p.pid)); let ende = null; p.on('exit', c => { ende = c ?? -1; }); p.on('error', () => { ende = -1; });
  // Die Workbench gibt nach 30 Minuten auf, der Server arbeitet trotzdem weiter: Die öffentliche Seite entscheidet (F113)
  for (let i = 0; i < 120; i++) { await new Promise(r => setTimeout(r, 20000)); if ((await workshop())?.nummer === n) { console.log(`Workshop zeigt ${n}${ende === null ? '. Die Workbench läuft noch: ev wb stop' : ''}`); return 0; } if (ende !== null && i > 15) break; }
  console.log(`Workshop zeigt ${n} noch nicht (Workbench: ${ende === null ? 'läuft noch' : 'beendet, Code ' + ende}). Steht "Project uploaded successfully" im Log, nur warten und mit "release nachher ${n}" nachsehen, nicht noch einmal hochladen.`); return 1;
}
async function nachher(n) {
  if (!nummer(n)) { console.log('release nachher <x.y.z>'); return 1; } const s = await hole(SEITE), w = await workshop(); let l = null; try { l = JSON.parse(lauf('gh', ['run', 'list', '-R', REPO, '-w', 'Doku', '-L', '20', '--json', 'headSha,status,conclusion']) || 'null')?.find(x => x.headSha === git('rev-parse', `v${n}^{commit}`)); } catch { /* die Seite selbst zählt */ }
  const z = [[`Tag v${n} auf GitHub`, tagOben(n)], [`Doku-Lauf (${l ? l.conclusion || l.status : 'nicht gefunden'})`, l?.conclusion === 'success'], [`Doku-Seite zeigt ${n}`, !!s?.includes('Version ' + n)], [`Workshop (${w ? w.nummer : 'nicht erreichbar'})`, w?.nummer === n]]; for (const [t, gut] of z) console.log((gut ? 'ok     ' : 'OFFEN  ') + t); return z.every(x => x[1]) ? 0 : 2;
}
async function stand() { const l = letzte(), w = await workshop(); console.log(`Repo: ${l || 'keine Version'} | Workshop: ${w ? w.nummer : 'nicht erreichbar oder nie hochgeladen'}`); console.log(l ? `mod/ seit v${l}: ${(git('diff', '--name-only', 'v' + l, '--', 'mod') || '').split('\n').filter(Boolean).length} Dateien anders` : 'CHANGELOG, Unveröffentlicht: ' + (abschnitt(lies('CHANGELOG.md'), 'Unveröffentlicht') || 'leer')); return 0; }
export async function release([was, n], o) { const B = { stand, pruefen, workshop: material, hochladen, nachher }[was]; if (!B) { console.log('release stand | pruefen <x.y.z> | workshop <x.y.z> | hochladen <x.y.z> --freigabe="<Wortlaut>" | nachher <x.y.z>'); return 2; } return B(n, o); }
