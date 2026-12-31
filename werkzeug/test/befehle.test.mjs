// Ruft die Befehle wirklich über die Befehlszeile auf (V03). Nichts davon startet oder beendet eine Workbench oder veröffentlicht etwas:
// geprüft werden nur lesende Befehle und Ablehnungen.
import test from 'node:test'; import assert from 'node:assert/strict'; import { spawn } from 'child_process'; import fs from 'fs'; import path from 'path'; import { WURZEL, MOD } from '../pfade.mjs';
const ev = (...a) => new Promise(r => { const p = spawn(process.execPath, [path.join(WURZEL, 'werkzeug/ev.mjs'), ...a], { cwd: WURZEL }); let t = ''; p.stdout.on('data', d => { t += d; }); p.stderr.on('data', d => { t += d; }); p.on('exit', code => r({ code, t })); });
const F = [
  ['Hilfe', [], 0, /release stand/], ['unbekannter Befehl', ['gibtsnicht'], 2, /node werkzeug/], ['stand', ['stand'], 0, /^(?=[\s\S]*-> Schritt [1-5]_)[\s\S]*Schritt 1_kern[\s\S]*Schritt 5_mehrspieler[\s\S]*ACE/], ['verlauf', ['verlauf'], 0, /Oberschenkel schwer, Blut 75\s+1:22\s+13:19/],
  ['lies', ['lies', 'DotDamageEffect', '--zeilen=20'], 0, /class DotDamageEffect/], ['suche', ['suche', 'class SCR_ScenarioFrameworkMedicalAction\\b'], 0, /SCR_ScenarioFrameworkMedicalAction/], ['ordner', ['ordner', 'Editor/ActionLists/Context'], 0, /TempEdit/],
  ['mods', ['mods', '^ACEMedicalCirculation', 'suche', 'class ACE_Medical_VitalStateMachine\\b'], 0, /ACE_Medical_VitalStateMachine\.c:\d+/], ['mods: nicht installiert', ['mods', 'gibtsnichtxyz'], 1, /nicht installiert/],
  ['release stand', ['release', 'stand'], 0, /Repo: /], ['release pruefen ohne Version', ['release', 'pruefen', '1.x'], 1, /NICHT bereit/], ['release workshop ohne Tag', ['release', 'workshop', '99.0.0'], 1, /keinen Tag/], ['Upload ohne Ja', ['release', 'hochladen', '99.0.0'], 1, /GESPERRT das Ja des Nutzers/], ['Upload mit Ja, aber ohne Tag', ['release', 'hochladen', '99.0.0', '--freigabe=Probe'], 1, /GESPERRT v99\.0\.0 liegt nicht auf GitHub/],
];
// gleichzeitig starten, damit die Gegenprobe kurz bleibt
const lauf = F.map(([, a]) => ev(...a)); F.forEach(([name, , code, muster], i) => test('Befehl: ' + name, async () => { const r = await lauf[i]; assert.match(r.t, muster); assert.equal(r.code, code, r.t.slice(0, 400)); }));
test('Befehl: ohne Mod kein Start und kein Paket', { skip: fs.existsSync(path.join(MOD, 'addon.gproj')) && 'die Mod gibt es schon' }, async () => { const [a, b] = await Promise.all([ev('wb', 'start'), ev('packen')]); assert.equal(a.code, 1); assert.match(a.t, /noch kein mod/); assert.equal(b.code, 1); });
