// Gegenproben zu ev netz: nichts Fremdes beenden, nicht ungefragt starten, Abweichungen zwischen Server und Client finden
import test from 'node:test'; import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { parameter, ausProzessen, netzGrund, messzeilen, vergleiche, profil, urteil, programm, pruefungen, stoerung, anderes } from '../netz.mjs';

const zeile = r => `"x.exe" -client 127.0.0.1 -profile ${profil(r)} -evLauf probe`, P = L => JSON.stringify(L);
test('eigen nur mit passender Nummer und passendem Profilordner', () => {
  const L = [{ Name: 'ArmaReforgerSteamDiag.exe', ProcessId: 7, CommandLine: zeile('server') }, { Name: 'ArmaReforgerSteamDiag.exe', ProcessId: 8, CommandLine: zeile('client1') }, { Name: 'ArmaReforgerSteam.exe', ProcessId: 9, CommandLine: 'ArmaReforgerSteam.exe' }];
  assert.deepEqual(ausProzessen(P(L), { server: 7, client1: 5, client2: 9 }).map(p => p.rolle), ['server', null, null]);
});
test('einzelnes Programm, keines und unlesbare Ausgabe', () => {
  assert.equal(ausProzessen(P({ Name: 'a', ProcessId: 7, CommandLine: zeile('server').replaceAll('\\', '/') }), { server: 7 })[0].rolle, 'server');
  assert.deepEqual(ausProzessen('', {}), []); assert.equal(ausProzessen('kaputt', {}), null);
  assert.equal(ausProzessen(P({ Name: 'a', ProcessId: 7, CommandLine: null }), { server: 7 })[0].rolle, null);
});

const frei = { lauf: 'probe', laufende: [], ruhig: true };
test('Start: freie Bahn', () => assert.equal(netzGrund(frei), null));
for (const [name, neu, muster] of [['unbekannter Lauf', { lauf: 'x' }, /Welcher Lauf/], ['ohne Lauf', { lauf: undefined }, /Welcher Lauf/], ['unbekannter Kopf', { kopf: 'x' }, /Missionskopf/], ['ohne Welt', { welt: false }, /Netzwelt fehlt/],
  ['Programme nicht lesbar', { laufende: null }, /nicht lesbar/], ['Nutzer spielt', { laufende: [{ pid: 1, rolle: null }], daneben: true }, /fragen/], ['eigener läuft noch', { laufende: [{ pid: 1, rolle: 'server' }] }, /ev netz stop/],
  ['PC nicht freigegeben', { ruhig: false }, /ruhigen PC/], ['neben einer Workbench', { wb: 1 }, /Workbench/]]) test('kein Start: ' + name, () => assert.match(netzGrund({ ...frei, ...neu }), muster));
test('neben einer Workbench mit dem Ja des Nutzers', () => assert.equal(netzGrund({ ...frei, wb: 1, daneben: true }), null));

test('Parameter: Kopf mit GUID hinter -server, jedes Programm mit eigenem Profil', () => {
  const s = parameter({ rolle: 'server', lauf: 'netz', kopf: 'herz', laden: true, clients: 2 }), c = parameter({ rolle: 'client2', lauf: 'netz', laden: true }), nach = (p, n) => p[p.indexOf(n) + 1];
  assert.match(nach(s, '-server'), /^\{[0-9A-F]{16}\}Missions\/.*Herz\.conf$/); assert.ok(!s.includes('-window') && c.includes('-window')); assert.ok(s.includes('-loadSessionSave')); assert.equal(nach(s, '-evLauf'), 'netz'); assert.equal(nach(s, '-evClients'), '2');
  assert.equal(nach(c, '-client'), '127.0.0.1'); assert.ok(!c.includes('-server') && !c.includes('-loadSessionSave')); assert.notEqual(nach(s, '-profile'), nach(c, '-profile'));
});

test('Programm: mit Clients der reine Server, ohne das Spiel als Gastgeber', () => {
  assert.match(programm({ rolle: 'server', clients: 1 }), /ArmaReforgerServerDiag\.exe$/); assert.match(programm({ rolle: 'server', clients: 0 }), /ArmaReforgerSteamDiag\.exe$/); assert.match(programm({ rolle: 'client1', clients: 2 }), /ArmaReforgerSteamDiag\.exe$/);
  assert.ok(parameter({ rolle: 'server', lauf: 'probe', clients: 0 }).includes('-window'));
});

const M = (uhr, text) => `${uhr}   SCRIPT       : [Casualty Scenario Test] EV_MESS ${text}`;
test('Messzeilen: Uhr, Felder, über Mitternacht', () => {
  const L = messzeilen([M('23:59:59.500', 'NETZ id=4 blut=0.75'), 'Text ohne Messung', M('00:00:00.500', 'NETZ_ENDE')].join('\r\n')); assert.equal(L.length, 2);
  assert.deepEqual(L[0].felder, { id: '4', blut: '0.75' }); assert.equal(L[1].art, 'NETZ_ENDE'); assert.ok(Math.abs(L[1].t - L[0].t - 1) < 1e-6);
});
const reihe = (werte, versatz = 0, id = '4') => werte.map((f, i) => ({ t: 100 + i + versatz, art: 'NETZ', felder: { id, ...f } })), art = (s, c, feld) => vergleiche(s, c).find(z => z.feld === feld)?.art;
test('Vergleich: gleich, auch mit Versatz und erlaubter Abweichung', () => { assert.equal(art(reihe([{ faktor: '0' }, { faktor: '0' }]), reihe([{ faktor: '0' }, { faktor: '0.0' }], 0.4), 'faktor'), 'gleich'); assert.equal(art(reihe([{ blut: '0.75' }]), reihe([{ blut: '0.765' }]), 'blut'), 'gleich'); });
test('Vergleich: kurzer Unterschied ist kein Fehler, langer schon', () => {
  const s = Array(8).fill({ faktor: '1' }), kurz = s.map((f, i) => i === 2 ? { faktor: '0' } : f), lang = s.map((f, i) => i > 2 ? { faktor: '0' } : f);
  assert.equal(art(reihe(s), reihe(kurz), 'faktor'), 'kurz verschieden'); assert.equal(art(reihe(s), reihe(lang), 'faktor'), 'ABWEICHUNG'); assert.equal(art(reihe([{ blut: '0.75' }]), reihe([{ blut: '0.9' }]), 'blut'), 'ABWEICHUNG');
});
test('Vergleich: Blut kommt beim Client in Schritten von 0,05 an, mehr ist eine Abweichung', () => {
  const s = Array(8).fill({ blut: '0.65' }); assert.equal(art(reihe(s), reihe(Array(8).fill({ blut: '0.699946' })), 'blut'), 'gleich'); assert.equal(art(reihe(s), reihe(Array(8).fill({ blut: '0.71' })), 'blut'), 'ABWEICHUNG');
});
test('Vergleich: fehlendes Feld und fehlende Figur fallen auf', () => {
  assert.equal(art(reihe([{ faktor: '1' }]), reihe([{}]), 'faktor'), 'ABWEICHUNG'); assert.equal(vergleiche(reihe([{ a: '1' }]), reihe([{ a: '1' }], 0, '5'))[0].art, 'nie beim Client');
  const lang = reihe(Array(9).fill({ a: '1' }), 0, '5'); assert.ok(vergleiche(reihe([{ a: '1' }]), lang).some(z => z.art === 'nur beim Client')); assert.ok(!vergleiche(reihe([{ a: '1' }]), lang.slice(1)).some(z => z.art === 'nur beim Client')); assert.equal(vergleiche(reihe([{ a: '1' }]), reihe([{ a: '1' }], 60))[0].art, 'nie zur selben Zeit');
});
test('Urteil: Ende allein ist kein Erfolg', () => {
  const B = M('10:00:00.000', 'NETZ_BEREIT lauf=probe'), E = M('10:01:00.000', 'NETZ_ENDE'), F = M('10:00:59.000', 'FEHLER NAH nicht geweckt'); assert.equal(urteil([B, E].join('\n')), null);
  assert.match(urteil([B, F, E].join('\n')), /meldet: FEHLER NAH nicht geweckt$/); assert.match(urteil([B, F, E].join('\n')), /FEHLER/); assert.match(urteil(B), /nicht bis zum Ende/); assert.match(urteil(''), /nie bereit/);
});
test('Reiner Server ohne Client nur mit --rein', () => {
  assert.match(programm({ rolle: 'server', clients: 0, rein: true }), /ArmaReforgerServerDiag\.exe$/); const p = parameter({ rolle: 'server', lauf: 'nachhol', clients: 0, rein: true }); assert.ok(!p.includes('-window')); assert.equal(p[p.indexOf('-evClients') + 1], '0');
});
test('Bildgrenze: nur wo Bildzeiten gemessen werden, läuft alles ohne', () => {
  for (const rolle of ['server', 'client1']) { assert.ok(parameter({ rolle, lauf: 'netz' }).includes('-maxFPS')); assert.ok(!parameter({ rolle, lauf: 'leistung' }).includes('-maxFPS')); }
});
test('Zusätzliche Mods und Variante', () => {
  const p = parameter({ rolle: 'server', lauf: 'erste', fall: 'mod', dazu: 'AAAA,BBBB' }), nach = n => p[p.indexOf(n) + 1]; assert.match(nach('-addons'), /^[0-9A-F]{16},AAAA,BBBB$/); assert.equal(nach('-evFall'), 'mod'); assert.match(nach('-addonsDir'), /\.wz$/);
  const ohne = parameter({ rolle: 'server', lauf: 'netz' }); assert.ok(!ohne.includes('-evFall')); assert.match(ohne[ohne.indexOf('-addons') + 1], /^[0-9A-F]{16}$/); assert.doesNotMatch(ohne[ohne.indexOf('-addonsDir') + 1], /\.wz/);
});
test('Prüfungen: schlechte werden genannt, auch ohne Feld gut', () => {
  const r = pruefungen([M('10:00:00.000', 'PRUEF fall=N3 was=tod_s ist=82.1 soll=82 erlaubt=5 gut=1'), M('10:00:01.000', 'PRUEF fall=N8 was=anzahl ist=24 soll=25 erlaubt=0 gut=0'), M('10:00:02.000', 'PRUEF fall=N9 was=x ist=1')].join('\n'));
  assert.equal(r.gut, 1); assert.equal(r.schlecht.length, 2); assert.match(r.schlecht[0], /^N8 anzahl: 24, erwartet 25$/);
});
test('Skriptfehler beendet den Lauf, auch wenn das Ende noch kommt', () => {
  const B = M('10:00:00.000', 'NETZ_BEREIT lauf=herz'), E = M('10:01:00.000', 'NETZ_ENDE'), V = '10:00:30.000   SCRIPT    (E): Virtual Machine Exception\r\n\r\nReason: salineBagSlot already contained some item\r\n'; assert.match(urteil([B, V, E].join('\n')), /Skriptfehler.*salineBagSlot/); assert.equal(urteil([B, E].join('\n')), null);
});
test('Bildschirm aus oder an wird nach einem Leistungslauf gemeldet', () => { assert.match(stoerung('22:44:45\r\n23:19:43\r\n'), /22:44:45, 23:19:43/); assert.equal(stoerung(''), null); assert.equal(stoerung('Get-WinEvent : nichts'), null); });

test('--projekt: eigene GUID aus der addon.gproj, dieselbe GUID wie mod-test/ wird abgelehnt', () => {
  const d = fs.mkdtempSync(path.join(os.tmpdir(), 'ev-projekt-')), schreibe = g => fs.writeFileSync(path.join(d, 'addon.gproj'), `GameProject {\n GUID "${g}"\n}\n`);
  try {
    schreibe('4B1F0C92D7A3E658'); const a = anderes(d), p = parameter({ rolle: 'server', lauf: 'netz', ...a }); assert.equal(p[p.indexOf('-gproj') + 1], path.join(d, 'addon.gproj')); assert.equal(p[p.indexOf('-addons') + 1], '4B1F0C92D7A3E658');
    schreibe('48D416197568017A'); assert.throws(() => anderes(d), /eigene GUID/); assert.deepEqual(anderes(undefined), {});
  } finally { fs.rmSync(d, { recursive: true, force: true }); }
});
