// ev.mjs: ein Befehl für alle Abläufe des Projekts. Kurze Ausgabe, damit wenig Kontext verbraucht wird.
// Aufruf aus der Projektwurzel: node werkzeug/ev.mjs <Befehl> ... ; ohne Befehl kommt die Hilfe.
import fs from 'fs'; import path from 'path'; import { spawnSync } from 'child_process'; import { WURZEL, WZ, MOD } from './pfade.mjs'; import { schritte } from './schritte.mjs';

async function stand() {
  const { workbenches, beschreibe } = await import('./workbench.mjs'), { version, mods } = await import('./pak.mjs');
  const L = schritte(), offen = L.find(s => s.nr < 6); for (const s of L) console.log(s === offen ? `-> Schritt ${s.name}: Phase ${s.phase} | als Nächstes: ${s.naechster}` : `   Schritt ${s.name}: ${/^wartet/.test(s.naechster) ? s.naechster : s.phase}`);
  if (L.length && !offen) console.log('-> Alle Schritte fertig | neue Version: Skill `veroeffentlichen`, Korrektur: Skill `bauen`, neue Funktion: Skill `planen`');
  console.log('Mod: ' + (fs.existsSync(path.join(MOD, 'addon.gproj')) ? 'mod/ vorhanden' : 'noch nicht angelegt') + ' | Workbench: ' + beschreibe(workbenches()));
  const soll = JSON.parse(fs.readFileSync(path.join(WURZEL, 'werkzeug/ace_stand.json'), 'utf8')).gelesen, ab = Object.entries(soll).map(([o, v]) => [o, v, version(o)]).filter(([, v, ist]) => v !== ist);
  console.log(ab.length ? 'ACE HAT SICH GEÄNDERT, die Klassen aus Abschnitt 11 des Mod-Plans neu ansehen: ' + ab.map(([o, v, ist]) => `${o.split('_')[0]} ${v} -> ${ist || 'fehlt'}`).join(', ') : 'ACE: wie gelesen');
  const g = (spawnSync('git', ['-C', WURZEL, 'status', '--porcelain'], { encoding: 'utf8' }).stdout || '').split('\n').filter(Boolean).length; console.log('Git: ' + (g ? g + ' Dateien nicht gesichert' : 'alles gesichert')); return 0;
}

const HILFE = `node werkzeug/ev.mjs <Befehl>
  stand                          Schritte mit Phase, Mod, Workbench, ACE-Version, Git
  wb start [--mod] [--neu] [--nutzer]   eigene Workbench (Hintergrundaufgabe); --nutzer = für den Nutzer offen lassen
  wb stop [--ja]                 nur die eigene beenden; --ja nach dem Ja des Nutzers, wenn sie für ihn offen ist
  log [--max=15] [--suche=<Regex>] [--datei=<console.log>]   Fehlerzeilen der letzten Workbench-Sitzung, zusammengefasst
  netz start <Lauf> --ruhig | stop | log | vergleich      eigener Server und Clients zum Messen (Hintergrundaufgabe); --ruhig erst nach dem Ja des Nutzers
  packen                         Mod packen und Inhalt prüfen
  lies <Pfad oder Name>[:von-bis] ... [--von=] [--zeilen=]     Spieldateien zeigen, mehrere auf einmal
  ordner [Pfad oder Wort]        Spielordner, findet auch Namensteile
  suche "<Regex>" ["<Pfadfilter>"] [+ "<Regex>" ...]      Spielskripte durchsuchen, mehrere Fragen mit + getrennt
  mods <Mod> [version | liste | suche "<Regex>" | lies <Name>]   installierte Mods ansehen, auch ACE
  verlauf                        erwartete Zeiten der Vorlagen aus dem Rechenmodell
  release stand | pruefen | workshop | hochladen | nachher <x.y.z>    Veröffentlichen (Skill veroeffentlichen); hochladen braucht --freigabe="<Wortlaut>"
  test                           alle Gegenproben des Werkzeugs`;

export function zerlegeAufruf(roh) { const opt = {}, arg = []; for (const a of roh) { const m = /^--([a-z-]+)(?:=([\s\S]*))?$/.exec(a); if (m) opt[m[1]] = m[2] ?? true; else arg.push(a); } return { befehl: arg.shift(), arg, opt }; }
if (process.argv[1] && path.resolve(process.argv[1]) === path.join(WURZEL, 'werkzeug', 'ev.mjs')) {
  const { befehl, arg, opt } = zerlegeAufruf(process.argv.slice(2)); fs.mkdirSync(WZ, { recursive: true }); process.removeAllListeners('warning');
  const B = { stand, wb: async () => (await import('./workbench.mjs')).wb(arg, opt), log: async () => (await import('./workbench.mjs')).log(arg, opt), packen: async () => (await import('./workbench.mjs')).packen(), netz: async () => (await import('./netz.mjs')).netz(arg, opt),
    lies: async () => (await import('./lesen.mjs')).lies(arg, opt), ordner: async () => (await import('./lesen.mjs')).ordner(arg, opt), suche: async () => (await import('./lesen.mjs')).suche(arg, opt), mods: async () => (await import('./lesen.mjs')).modLesen(arg, opt),
    verlauf: async () => { (await import('./modell/vorlagen.mjs')).zeige(); return 0; }, release: async () => (await import('./release.mjs')).release(arg, opt),
    test: () => spawnSync(process.execPath, ['--test', path.join(WURZEL, 'werkzeug/test')], { stdio: 'inherit' }).status };
  if (B[befehl]) process.exitCode = await B[befehl](); else { console.log(HILFE); if (befehl) process.exitCode = 2; }
}
