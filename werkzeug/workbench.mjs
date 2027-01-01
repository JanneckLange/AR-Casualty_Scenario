// workbench.mjs: eigene Workbench starten und beenden, Log auswerten, Mod packen. Fremde Instanzen (Nutzer, Schilder-Projekt) werden nie angefasst.
import fs from 'fs'; import path from 'path'; import { spawn, spawnSync } from 'child_process';
import { WURZEL, WZ, MOD, MODTEST, SPIEL, WBEXE, LOGS, PIDDATEI, ADDONDIRS } from './pfade.mjs'; import { paketInhalt } from './paket.mjs';
const NUTZER = path.join(WZ, 'wb_nutzer'); // liegt da, solange die eigene Workbench für den Nutzer offen steht
export const lies = p => { try { return fs.readFileSync(p, 'utf8'); } catch { return ''; } };
const lauf = (exe, a, o = {}) => spawnSync(exe, a, { encoding: 'utf8', maxBuffer: 1 << 28, windowsHide: true, ...o });

/** aus der Ausgabe von tasklist /FO CSV: [{ name, pid, eigen }] */
export function ausListe(text, eigenePid) { return text.split('\n').map(z => /^"([^"]*Workbench[^"]*)","(\d+)"/i.exec(z)).filter(Boolean).map(m => ({ name: m[1], pid: m[2], eigen: m[2] === eigenePid })); }
export const workbenches = () => ausListe(lauf('tasklist', ['/FO', 'CSV', '/NH']).stdout || '', lies(PIDDATEI).trim());
export const beschreibe = L => L.length ? L.map(w => `läuft, PID ${w.pid}, ${!w.eigen ? 'fremd (Nutzer oder anderes Projekt)' : fs.existsSync(NUTZER) ? 'für den Nutzer offen (nicht beenden)' : 'eigene Instanz'}`).join('; ') : 'läuft nicht';

/** Darf gestartet werden? null = ja, sonst der Grund. Getrennt, damit die Gegenprobe jeden Fall prüfen kann. */
export function startGrund({ laufende, projekt, nutzer = false, neu = false, ja = false }) {
  if (!projekt) return 'Es gibt noch kein mod/addon.gproj. Die Mod entsteht in Schritt 1 (schritte/1_kern).';
  if (laufende.some(w => !w.eigen)) return 'Es läuft eine fremde Workbench (Nutzer oder Schilder-Projekt, beide brauchen Port 5775). Nicht daneben starten, sondern fragen.';
  if (laufende.length && !neu) return `Die eigene Workbench läuft schon (PID ${laufende[0].pid}). Neustart: --neu`;
  if (laufende.length && nutzer && !ja) return 'Diese Workbench ist für den Nutzer offen. Erst fragen, dann --neu --ja'; return null;
}
// Nach einem Absturz hält der CrashReporter der eigenen Instanz den Port 5775 fest, die nächste antwortet dann nie (F97)
function absturzrest() { const p = +lies(PIDDATEI); if (p) lauf('powershell', ['-NoProfile', '-Command', `Get-CimInstance Win32_Process -Filter "Name='CrashReporter.exe' AND ParentProcessId=${p}" | ForEach-Object { Stop-Process -Id $_.ProcessId -Force; 'CrashReporter der eigenen Instanz beendet' }`], { stdio: 'inherit' }); }
function beendeEigene() { for (const w of workbenches().filter(w => w.eigen)) { lauf('taskkill', ['/PID', w.pid, '/F']); console.log(`beendet (PID ${w.pid})`); } fs.rmSync(PIDDATEI, { force: true }); fs.rmSync(NUTZER, { force: true }); }

export async function wb([was], o) {
  const laufende = workbenches();
  if (was === 'stop') { absturzrest(); if (!laufende.some(w => w.eigen)) { fs.rmSync(PIDDATEI, { force: true }); console.log(laufende.length ? 'Die laufende Workbench ist fremd: nicht beendet.' : 'Es läuft keine.'); return 0; }
    if (fs.existsSync(NUTZER) && !o.ja) { console.log('Diese Workbench ist für den Nutzer offen. Erst fragen, dann --ja'); return 1; } beendeEigene(); return 0; }
  if (was !== 'start') { console.log('wb start [--mod] [--neu] [--nutzer] | wb stop'); return 2; }
  // Zum Testen das Test-Addon öffnen, es zieht die Mod als Abhängigkeit nach; --mod öffnet nur die Mod
  const projekt = [...(o.mod ? [] : [MODTEST]), MOD].map(d => path.join(d, 'addon.gproj')).find(p => fs.existsSync(p));
  const grund = startGrund({ laufende, projekt, nutzer: fs.existsSync(NUTZER), neu: !!o.neu, ja: !!o.ja }); if (grund) { console.log(grund); return 1; }
  absturzrest(); if (laufende.length) { beendeEigene(); await new Promise(r => setTimeout(r, 2000)); }
  fs.mkdirSync(path.dirname(PIDDATEI), { recursive: true }); if (o.nutzer) fs.writeFileSync(NUTZER, new Date().toISOString()); else fs.rmSync(NUTZER, { force: true });
  // Arbeitsordner muss der Spielordner sein, sonst "Game addon not found" (F43)
  const p = spawn(WBEXE, ['-gproj', path.resolve(projekt), ...ADDONDIRS], { cwd: SPIEL, stdio: 'ignore' }); if (p.pid) fs.writeFileSync(PIDDATEI, String(p.pid));
  console.log(`gestartet: ${path.relative(WURZEL, projekt)}, PID ${p.pid}. Der Aufruf endet erst mit der Workbench (F115).`);
  return new Promise(r => { p.on('exit', c => { console.log('Workbench beendet, Code ' + c); r(0); }); p.on('error', e => { console.log('Start fehlgeschlagen: ' + e.message); r(1); }); });
}

/** Fehlerzeilen eines console.log zusammenfassen. bekannt = Muster von Zeilen, die das Spiel ohne uns schreibt */
export function werteAus(text, bekannt = []) {
  const z = text.split(/\r?\n/), m = new Map(); let fehler = 0, egal = 0;
  z.forEach((t, i) => { if (!/\(E\)|\(F\)|Can't compile|Virtual Machine Exception|NULL pointer|Assertion|Resources are leaking/i.test(t)) return; if (bekannt.some(r => r.test(t))) { egal++; return; } fehler++;
    const k = t.replace(/^\S+\s+/, '').replace(/0x[0-9A-F]+|\b\d{3,}\b/gi, '#').trim().slice(0, 200); const e = m.get(k) || { n: 0, zeile: i + 1 }; e.n++; m.set(k, e); });
  return { zeilen: z.length, fehler, egal, arten: [...m].map(([text, e]) => ({ text, ...e })) };
}
/** Gehört das Log zu diesem Projekt? Der Projektpfad steht in der Zeile "CLI Params" */
export const unseres = (text, wurzel = WURZEL) => { const z = /CLI Params:.*/i.exec(text)?.[0] || ''; return z.replaceAll('\\', '/').toLowerCase().includes(wurzel.replaceAll('\\', '/').toLowerCase() + '/'); };
export function log(_, o) {
  // Alle Projekte schreiben in denselben Ordner: das neueste Log nehmen, das zu diesem Projekt gehört
  const alle = fs.existsSync(LOGS) ? fs.readdirSync(LOGS).filter(n => /^logs_/.test(n)).sort().reverse().map(n => path.join(LOGS, n, 'console.log')) : [], p = o.datei || alle.find(q => unseres(lies(q)));
  if (!p || !fs.existsSync(p)) { console.log(`kein Log dieses Projekts gefunden (${alle.length} von anderen Projekten; eines davon mit --datei=)`); return 2; }
  const bekannt = lies(path.join(WURZEL, 'werkzeug/log_bekannt.txt')).split(/\r?\n/).filter(x => x && !x.startsWith('#')).map(x => new RegExp(x)), r = werteAus(lies(p), bekannt), max = +o.max || 15;
  console.log(`${path.basename(path.dirname(p))}: ${r.zeilen} Zeilen, ${r.fehler} Fehlerzeilen, ${r.arten.length} verschiedene${r.egal ? `; dazu ${r.egal} bekannte des Spiels` : ''}`);
  for (const a of r.arten.slice(0, max)) console.log(`${a.n}x Zeile ${a.zeile}: ${a.text}`); if (r.arten.length > max) console.log(`... ${r.arten.length - max} weitere (--max=)`);
  if (o.suche) { const re = new RegExp(o.suche); lies(p).split(/\r?\n/).forEach((t, i) => { if (re.test(t)) console.log(`${i + 1}: ${t.slice(0, 900)}`); }); } return r.fehler ? 1 : 0;
}

/** Mod nach ziel packen. Liefert den Pfad der .pak oder null */
export function packeNach(ziel) {
  fs.rmSync(ziel, { recursive: true, force: true }); fs.mkdirSync(ziel, { recursive: true });
  const r = lauf(WBEXE, ['-wbModule=ResourceManager', '-gproj', path.join(MOD, 'addon.gproj'), ...ADDONDIRS, '-packAddon', '-packAddonDir', ziel], { cwd: SPIEL, timeout: 180000 });
  const alle = d => fs.readdirSync(d, { withFileTypes: true }).flatMap(e => e.isDirectory() ? alle(path.join(d, e.name)) : [path.join(d, e.name)]), pak = alle(ziel).find(f => /\.pak$/.test(f)); if (!pak) console.log(`Packen fehlgeschlagen (Code ${r.status}); Einzelheiten: ev log`); return pak || null;
}
export function packen() {
  if (!fs.existsSync(path.join(MOD, 'addon.gproj'))) { console.log('Es gibt noch kein mod/addon.gproj.'); return 1; } if (workbenches().length) { console.log('Es läuft eine Workbench: Packen startet eine zweite. Erst schließen.'); return 1; }
  const pak = packeNach(path.join(WZ, 'paket')); if (!pak) return 1; const i = paketInhalt(pak, MOD); console.log(i.text); return i.entwicklung.length || i.fehlt.length ? 1 : 0;
}
