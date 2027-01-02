// netz.mjs: eigenen Server und Clients der Diag-Ausgabe starten und beenden, ihre Logs lesen, beide Seiten nebeneinanderstellen.
// Beendet wird nur, was hier gestartet wurde: Prozessnummer UND Profilordner müssen passen. Parameter: Wiki "Startup Parameters".
import fs from 'fs'; import path from 'path'; import os from 'os'; import { spawn, spawnSync } from 'child_process';
import { WURZEL, WZ, MODTEST, SPIEL, SERVER, ADDONDIRS } from './pfade.mjs'; import { lies, werteAus, workbenches } from './workbench.mjs';

const EXE = path.join(SPIEL, 'ArmaReforgerSteamDiag.exe'), SERVEREXE = path.join(SERVER, 'ArmaReforgerServerDiag.exe'), MERK = path.join(os.tmpdir(), 'ev_casualty/netz.json'), PROFILE = path.join(WZ, 'netz');
const TEST_GUID = '48D416197568017A', WELT = 'Worlds/EV/EV_Netzwelt.ent', KOPF = { normal: '{F81242593FC0A3B6}Missions/EV_Netzwelt.conf', herz: '{B92BCCB75A295A40}Missions/EV_Netzwelt_Herz.conf', marker: '{F3BC0495EAF77DCC}Missions/EV_Markerwelt.conf', fern: '{26D0B95A7B3E92B6}Missions/EV_Fernwelt.conf' };
export const LAEUFE = ['probe', 'netz', 'hand', 'spielstand', 'leistung', 'nachhol', 'herz', 'erste', 'lage', 'dauer', 'fern', 'meister', 'griff', 'koerper', 'zonen'], ROLLEN = ['server', 'client1', 'client2'];
const MINUTEN = { leistung: 30, dauer: 40, hand: 45, meister: 45 }, KOPFVON = { herz: 'herz', spielstand: 'marker', fern: 'fern' }, OHNE_GRENZE = ['leistung', 'erste', 'lage', 'meister']; // Läufe mit eigener Mission; Läufe, die Bildzeiten messen
const BEREIT = /EV_MESS NETZ_BEREIT/, KOMM = /EV_MESS NETZ_KOMM/, ENDE = /EV_MESS NETZ_ENDE/, FEHLER = /EV_MESS FEHLER .*/g, KURZ = 8; // so viele Zeilen (2 s) darf eine Spielerfigur beim Client noch als fremd gelten
export const profil = rolle => path.join(PROFILE, rolle);
const warte = ms => new Promise(r => setTimeout(r, ms)), merke = () => { try { return JSON.parse(fs.readFileSync(MERK, 'utf8')); } catch { return {}; } };

/** Mit Clients oder mit --rein läuft der reine Server. Sonst ist das Spiel selbst Gastgeber mit eigener Figur, ein Client mit demselben Steam-Konto käme dort nicht hinein (V37) */
export const programm = ({ rolle, clients = 1, rein = false }) => rolle === 'server' && (clients > 0 || rein) ? SERVEREXE : EXE;
/** Startparameter. Erprobt 01.01.2027: Der Kopf muss mit GUID hinter -server stehen, -bindIP wirkt nicht, der Server ist im eigenen Netz erreichbar (V38). -evLauf liest der Messhelfer in mod-test/ */
export function parameter({ rolle, lauf, kopf = 'normal', laden = false, clients = 1, rein = false, fall = '', dazu = '', projekt = MODTEST, guid = TEST_GUID }) {
  const server = rolle === 'server', p = ['-gproj', path.join(projekt, 'addon.gproj')];
  p.push(...(server ? ['-server', KOPF[kopf], '-logStats', '10000'] : ['-client', '127.0.0.1']));
  if (programm({ rolle, clients, rein }) === EXE) p.push('-window', '-noFocus', '-forceUpdate');
  if (server && laden) p.push('-loadSessionSave');
  if (!OHNE_GRENZE.includes(lauf)) p.push('-maxFPS', server ? '30' : '60');
  if (fall) p.push('-evFall', fall);
  const [schalter, orte] = ADDONDIRS; // .wz/ dazu, dort liegen kleine Mods nur zum Testen
  return [...p, schalter, dazu ? [orte, path.resolve(WZ)].join(',') : orte, '-addons', [guid, ...(dazu ? dazu.split(',') : [])].join(','), '-profile', profil(rolle), '-evLauf', lauf, '-evClients', String(clients)];
}

/** Ausgabe von Get-CimInstance (JSON) -> laufende Diag-Programme; eigen nur, wenn Nummer und Profilordner zur Merkdatei passen */
export function ausProzessen(json, merk) {
  let L = []; try { L = [JSON.parse(json || '[]')].flat(); } catch { return null; }
  return L.map(p => { const zeile = String(p.CommandLine || '').replaceAll('/', '\\').toLowerCase(), rolle = ROLLEN.find(r => merk[r] === p.ProcessId && zeile.includes(profil(r).toLowerCase())); return { name: p.Name, pid: p.ProcessId, rolle: rolle || null }; });
}
function spiele() {
  const r = spawnSync('powershell', ['-NoProfile', '-Command', `Get-CimInstance Win32_Process -Filter "Name LIKE 'ArmaReforgerSteam%' OR Name LIKE 'ArmaReforgerServer%'" | Select-Object Name,ProcessId,CommandLine | ConvertTo-Json -Compress`], { encoding: 'utf8', windowsHide: true });
  return r.status === 0 ? ausProzessen(r.stdout.trim(), merke()) : null;
}

/** Darf gestartet werden? null = ja, sonst der Grund */
export function netzGrund({ lauf, kopf = 'normal', laufende, wb = 0, ruhig = false, daneben = false, welt = true }) {
  if (!LAEUFE.includes(lauf)) return `Welcher Lauf? ${LAEUFE.join(', ')}`;
  if (!KOPF[kopf]) return `Diesen Missionskopf gibt es nicht: ${kopf} (${Object.keys(KOPF).join(', ')})`;
  if (!welt) return 'Die Netzwelt fehlt in mod-test/.';
  if (!laufende) return 'Die laufenden Programme sind nicht lesbar, deshalb kein Start.';
  if (laufende.some(p => !p.rolle)) return 'Das Spiel läuft schon, und nicht von hier gestartet (Nutzer?). Nicht daneben starten, sondern fragen.';
  if (laufende.length) return `Es läuft noch: ${laufende.map(p => p.rolle).join(', ')}. Erst: ev netz stop`;
  if (!ruhig) return 'Messungen brauchen einen ruhigen PC. Hat der Nutzer ihn freigegeben, dann --ruhig';
  if (wb && !daneben) return 'Es läuft eine Workbench, sie verfälscht die Messung. Schließen, oder mit dem Ja des Nutzers --daneben'; return null;
}

const logVon = rolle => { const d = path.join(profil(rolle), 'logs'), L = fs.existsSync(d) ? fs.readdirSync(d).filter(n => /^logs_/.test(n)).sort() : []; return L.length ? path.join(d, L.at(-1), 'console.log') : null; };
function starte(rolle, o) {
  const alt = logVon(rolle); fs.mkdirSync(profil(rolle), { recursive: true }); fs.mkdirSync(path.dirname(MERK), { recursive: true });
  const p = spawn(programm({ rolle, ...o }), parameter({ rolle, ...o }), { cwd: path.dirname(programm({ rolle, ...o })), stdio: 'ignore' }), s = { rolle, p, aus: false, neuesLog: () => { const l = logVon(rolle); return l && l !== alt ? lies(l) : ''; } };
  p.on('exit', c => { s.aus = true; console.log(`${rolle} beendet, Code ${c}`); }); p.on('error', e => { s.aus = true; console.log(`${rolle}: Start fehlgeschlagen: ${e.message}`); });
  if (p.pid) { fs.writeFileSync(MERK, JSON.stringify({ ...merke(), [rolle]: p.pid })); console.log(`${rolle} gestartet, PID ${p.pid}`); } return s;
}
function beende() {
  const L = spiele(); if (!L) { console.log('Die laufenden Programme sind nicht lesbar, nichts beendet.'); return 1; }
  for (const p of L.filter(p => p.rolle)) { spawnSync('taskkill', ['/PID', String(p.pid), '/T', '/F'], { windowsHide: true }); console.log(`${p.rolle} beendet (PID ${p.pid})`); }
  const fremd = L.filter(p => !p.rolle).length; if (fremd) console.log(`${fremd} fremde nicht angefasst.`); if (!L.length) console.log('Es läuft keines.'); fs.rmSync(MERK, { force: true }); return 0;
}

/** Messzeilen eines Logs: [{ t (Sekunden), art, felder }]. Die Uhr der Logs ist auf einem PC dieselbe, nach Mitternacht läuft t weiter */
export function messzeilen(text) {
  let tage = 0, zuletzt = 0; const aus = [];
  for (const z of text.split(/\r?\n/)) {
    const m = /^(\d+):(\d+):([\d.]+)\s.*?EV_MESS (\S+)\s*(.*)$/.exec(z); if (!m) continue;
    let t = m[1] * 3600 + m[2] * 60 + +m[3] + tage * 86400; if (t < zuletzt - 43200) { tage++; t += 86400; } zuletzt = t;
    aus.push({ t, art: m[4], felder: Object.fromEntries([...m[5].matchAll(/(\S+?)=(\S*)/g)].map(f => [f[1], f[2]])) });
  } return aus;
}

// Blut: Das Spiel schickt es dem Client nur in Schritten von 0,05, auch bei der Kontrollfigur (gemessen 01.01.2027)
const ERLAUBT = { blut: 0.055, x: 0.5, y: 0.5, z: 0.5 }, NICHT = new Set(['rolle', 'id', 'figur', 'zeit']);
const gleich = (name, a, b) => a === b || a !== '' && b !== '' && isFinite(a) && isFinite(b) && Math.abs(a - b) <= (ERLAUBT[name] ?? 0.001) + 1e-9;
/** NETZ-Zeilen beider Seiten je Netzkennung und Feld. Kurz verschieden ist beim Übertragen normal, erst länger als dulde Sekunden zählt als Abweichung */
export function vergleiche(server, client, { dulde = 3, takt = 1.5 } = {}) {
  const nach = L => { const m = new Map(); for (const z of L) if (z.art === 'NETZ' && z.felder.id) { if (!m.has(z.felder.id)) m.set(z.felder.id, []); m.get(z.felder.id).push(z); } return m; }, S = nach(server), C = nach(client), zeilen = [];
  for (const [id, s] of S) {
    const c = C.get(id), figur = s[0].felder.figur || id; if (!c) { zeilen.push({ figur, feld: '-', art: 'nie beim Client' }); continue; }
    const paare = s.map(z => { const n = c.reduce((a, b) => Math.abs(b.t - z.t) < Math.abs(a.t - z.t) ? b : a); return Math.abs(n.t - z.t) <= takt ? [z, n] : null; }).filter(Boolean);
    if (!paare.length) { zeilen.push({ figur, feld: '-', art: 'nie zur selben Zeit' }); continue; }
    for (const feld of new Set(paare.flatMap(([a, b]) => [...Object.keys(a.felder), ...Object.keys(b.felder)]))) {
      if (NICHT.has(feld)) continue; let seit = null, laengste = 0, beispiel = null, anders = 0;
      for (const [a, b] of paare) { if (gleich(feld, a.felder[feld], b.felder[feld])) { seit = null; continue; } anders++; seit ??= a.t; if (!beispiel || a.t - seit > laengste) beispiel = `${a.felder[feld] ?? 'fehlt'} / ${b.felder[feld] ?? 'fehlt'}`; laengste = Math.max(laengste, a.t - seit); }
      const dauernd = anders === paare.length; zeilen.push({ figur, feld, paare: paare.length, anders, laengste, beispiel, art: dauernd || laengste > dulde ? 'ABWEICHUNG' : anders ? 'kurz verschieden' : 'gleich' });
    }
  }
  for (const [id, c] of C) if (!S.has(id) && c.length > KURZ) zeilen.push({ figur: id, feld: '-', art: 'nur beim Client' }); return zeilen;
}

/** PRUEF-Zeilen: { gut, schlecht: [Text] } */
export function pruefungen(text) { const L = messzeilen(text).filter(z => z.art === 'PRUEF').map(z => z.felder), s = L.filter(f => f.gut !== '1'); return { gut: L.length - s.length, schlecht: s.map(f => `${f.fall} ${f.was}: ${f.ist}, erwartet ${f.soll}${+f.erlaubt ? ' ± ' + f.erlaubt : ''}`) }; }

const ABSTURZ = /Virtual Machine Exception\s+Reason:([^\r\n]*)/; // danach steht der Diag-Server still (V39)

/** Ging beim Messen der Bildschirm aus oder an? Dann gibt es dort lange Bilder, die nicht von der Mod kommen (V40). zeilen: Uhrzeiten aus dem Windows-Protokoll */
export const stoerung = zeilen => { const z = zeilen.split(/\r?\n/).map(x => x.trim()).filter(x => /^\d\d:\d\d:\d\d$/.test(x)); return z.length ? `Achtung: Bildschirm ging aus oder an um ${z.join(', ')}. Lange Bilder rundherum zählen nicht` : null; };
const bildschirm = seit => spawnSync('powershell', ['-NoProfile', '-Command', `Get-WinEvent -FilterHashtable @{LogName='System';ProviderName='Microsoft-Windows-Kernel-Power';Id=566;StartTime=(Get-Date).AddSeconds(-${Math.ceil((Date.now() - seit) / 1000)})} -ErrorAction SilentlyContinue | ForEach-Object { $_.TimeCreated.ToString('HH:mm:ss') }`], { encoding: 'utf8', windowsHide: true }).stdout || '';

/** Ist der Lauf gelungen? null = ja, sonst der Grund. Das Ende allein genügt nicht, es kommt auch nach einem Fehler */
export function urteil(text) {
  const a = ABSTURZ.exec(text); if (a) return 'Skriptfehler, der Lauf zählt nicht: ' + a[1].trim(); const f = text.match(FEHLER); if (f) return 'Der Lauf meldet: ' + f.map(z => z.slice(8)).join(' | ');
  if (!BEREIT.test(text)) return 'Der Server hat sich nie bereit gemeldet: ev netz log'; return ENDE.test(text) ? null : 'Der Lauf kam nicht bis zum Ende: ev netz log';
}

/** --projekt=<Ordner>: eine Abwandlung von mod-test/ mit eigener GUID, sonst fände das Spiel zwei Mods mit derselben */
export function anderes(ordner) { if (!ordner) return {}; const projekt = path.resolve(ordner), guid = /GUID "([0-9A-F]{16})"/.exec(fs.readFileSync(path.join(projekt, 'addon.gproj'), 'utf8'))?.[1]; if (!guid || guid === TEST_GUID) throw new Error('Das Projekt braucht eine eigene GUID: ' + projekt); return { projekt, guid }; }

async function start([lauf], o) {
  o.kopf ||= KOPFVON[lauf]; const grund = netzGrund({ lauf, kopf: o.kopf, laufende: spiele(), wb: workbenches().length, ruhig: !!o.ruhig, daneben: !!o.daneben, welt: fs.existsSync(path.join(MODTEST, WELT)) }); if (grund) { console.log(grund); return 1; }
  const clients = Math.min(2, +(o.clients ?? 1)), minuten = +(o.minuten || MINUTEN[lauf] || 15), seit = Date.now(), bis = seit + minuten * 60000, angaben = { lauf, kopf: o.kopf, laden: !!o.laden, clients, rein: !!o.rein, fall: o.fall, dazu: o.dazu, ...anderes(o.projekt) }, laufen = [starte('server', angaben)], server = laufen[0]; let bereit = false, gerufen = false;
  while (!server.aus && Date.now() < bis) {
    await warte(1000); const t = server.neuesLog();
    if (!bereit && BEREIT.test(t)) { bereit = true; console.log('Server ist bereit'); } if (!gerufen && KOMM.test(t)) { gerufen = true; for (let i = 1; i <= clients; i++) laufen.push(starte('client' + i, angaben)); }
    if (ABSTURZ.test(t) || ENDE.test(t) && !o.offen) { await warte(3000); break; }
  }
  const text = server.neuesLog(), schlecht = urteil(text), p = pruefungen(text); console.log(schlecht || 'Lauf ist fertig'); if (p.gut || p.schlecht.length) console.log(`${p.gut} Prüfungen gut, ${p.schlecht.length} nicht`); for (const z of p.schlecht) console.log('  ' + z); if (Date.now() >= bis) console.log(`Zeit abgelaufen nach ${minuten} min`); const st = OHNE_GRENZE.includes(lauf) && stoerung(bildschirm(seit)); if (st) console.log(st); return beende() || (schlecht ? 1 : 0);
}
function log(o) {
  const bekannt = lies(path.join(WURZEL, 'werkzeug/log_bekannt.txt')).split(/\r?\n/).filter(x => x && !x.startsWith('#')).map(x => new RegExp(x)); let schlecht = 0, da = 0;
  for (const rolle of ROLLEN) { const p = logVon(rolle); if (!p) continue; da++; const t = lies(p), r = werteAus(t, bekannt); schlecht += r.fehler;
    console.log(`${rolle} ${path.basename(path.dirname(p))}: ${r.zeilen} Zeilen, ${r.fehler} Fehlerzeilen, ${messzeilen(t).length} Messzeilen${r.egal ? `; dazu ${r.egal} bekannte des Spiels` : ''}`);
    for (const a of r.arten.slice(0, +o.max || 10)) console.log(`  ${a.n}x Zeile ${a.zeile}: ${a.text}`); if (o.suche) { const re = new RegExp(o.suche); t.split(/\r?\n/).forEach((z, i) => { if (re.test(z)) console.log(`  ${i + 1}: ${z.slice(0, 600)}`); }); } }
  if (!da) { console.log('Noch kein Log: Es lief noch kein Server.'); return 2; } return schlecht ? 1 : 0;
}
function vergleich(o) {
  const s = logVon('server'), c = logVon(o.client === '2' ? 'client2' : 'client1'); if (!s || !c) { console.log('Es fehlt ein Log: ' + (!s ? 'Server' : 'Client')); return 2; }
  const L = vergleiche(messzeilen(lies(s)), messzeilen(lies(c)), { dulde: +(o.dulde || 3) }); if (!L.length) { console.log('Keine NETZ-Zeilen im Log des Servers.'); return 2; }
  const auffaellig = L.filter(z => z.art !== 'gleich'); console.log(`${new Set(L.map(z => z.figur)).size} Figuren, ${L.length} Vergleiche, ${L.length - auffaellig.length} gleich`);
  for (const z of auffaellig) console.log(`${z.art}: ${z.figur} ${z.feld}${z.paare ? `, ${z.anders} von ${z.paare}, längstens ${z.laengste.toFixed(1)} s, Server / Client ${z.beispiel}` : ''}`); return auffaellig.some(z => z.art !== 'kurz verschieden') ? 1 : 0;
}
export async function netz([was, ...rest], o) {
  if (was === 'start') return start(rest, o); if (was === 'stop') return beende(); if (was === 'log') return log(o); if (was === 'vergleich') return vergleich(o);
  console.log(`netz start <${LAEUFE.join('|')}> --ruhig [--clients=0..2] [--kopf=herz|marker|fern] [--fall=<Variante>] [--rein] [--dazu=<Mod-GUID,...>] [--projekt=<Ordner>] [--laden] [--minuten=15] [--offen] [--daneben] | stop | log [--suche=] [--max=] | vergleich [--client=2] [--dulde=3]`); return 2;
}
