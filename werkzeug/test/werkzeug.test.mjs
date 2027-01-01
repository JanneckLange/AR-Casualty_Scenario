// Gegenproben zu Workbench-Start, Log, Lesen, Paket, Stand und Rechenmodell
import test from 'node:test'; import assert from 'node:assert/strict'; import fs from 'fs'; import path from 'path';
import { ausListe, startGrund, werteAus, unseres } from '../workbench.mjs'; import { finde, sauber, ausschnitt, stelle, fragen } from '../lesen.mjs'; import { dateien, fehlendeVerweise } from '../paket.mjs'; import { zerlegeAufruf } from '../ev.mjs'; import { standVon, schritte } from '../schritte.mjs'; import { bisTod, liesVorlagen, zeit, zuFrueh, MISSION } from '../modell/vorlagen.mjs'; import { lauf } from '../modell/verlauf.mjs'; import { PIDDATEI } from '../pfade.mjs';

test('eigene und fremde Workbench werden unterschieden', () => { const L = ausListe('"explorer.exe","1"\r\n"ArmaReforgerWorkbenchSteamDiag.exe","17824","Console"\r\n"ArmaReforgerWorkbenchSteamDiag.exe","55","Console"', '55'); assert.deepEqual(L.map(w => [w.pid, w.eigen]), [['17824', false], ['55', true]]); });
test('Merkdatei ist nicht die des Schilder-Projekts', () => assert.ok(!PIDDATEI.includes('pruefbericht')));
const eigen = [{ pid: '5', eigen: true }], fremd = [{ pid: '6', eigen: false }], projekt = 'mod/addon.gproj';
test('Start: freie Bahn', () => { assert.equal(startGrund({ laufende: [], projekt }), null); assert.equal(startGrund({ laufende: eigen, projekt, neu: true }), null); });
test('Start: ohne Mod', () => assert.match(startGrund({ laufende: [], projekt: undefined }), /Schritt 1/));
test('Start: neben fremder nie, auch nicht mit --neu --ja', () => assert.match(startGrund({ laufende: fremd, projekt, neu: true, ja: true }), /fremde/));
test('Start: eigene läuft schon', () => assert.match(startGrund({ laufende: eigen, projekt }), /läuft schon/));
test('Start: für den Nutzer offen', () => { assert.match(startGrund({ laufende: eigen, projekt, neu: true, nutzer: true }), /für den Nutzer/); assert.equal(startGrund({ laufende: eigen, projekt, neu: true, nutzer: true, ja: true }), null); });

const LOG = ['10:00:00.001 ENGINE : ok', "10:00:01.002 SCRIPT (E): Can't compile \"Game\" script module!", '10:00:02.003 SCRIPT (E): Virtual Machine Exception 0xAB12 at 12345', '10:00:03.004 SCRIPT (E): Virtual Machine Exception 0xCD34 at 67890', '10:00:04.005 WORLD (E): OverlayWidget Frame0 has invalid slot'].join('\r\n');
test('Log: Fehler zählen, gleiche zusammenfassen, bekannte abziehen', () => { const r = werteAus(LOG, [/OverlayWidget/]); assert.equal(r.fehler, 3); assert.equal(r.egal, 1); assert.deepEqual(r.arten.map(a => [a.n, a.zeile]), [[1, 2], [2, 3]]); });
test('Log: sauberes Log hat keine Fehler', () => assert.equal(werteAus('10:00 ENGINE : ok').fehler, 0));
test('Log: nur das eigene Projekt', () => { const W = 'C:\\Users\\x\\Documents\\Claude_Medical'; assert.ok(unseres('1 ENGINE : CLI Params: -gproj C:\\Users\\x\\Documents\\Claude_Medical\\mod-test\\addon.gproj', W)); assert.ok(!unseres('1 ENGINE : CLI Params: -gproj C:\\Users\\x\\Documents\\My Games\\NDS_Schilder\\addon.gproj', W)); assert.ok(!unseres('Text mit C:/Users/x/Documents/Claude_Medical/ ohne Startzeile', W)); });

test('Dateien finden: genaueste Stufe zuerst', () => { const P = ['a/Foo.c', 'b/FooBar.c', 'b/Foo.et']; assert.deepEqual(finde(P, 'a/Foo.c').treffer, ['a/Foo.c']); assert.equal(finde(P, 'Foo').treffer.length, 2); assert.equal(finde(P, 'bar').stufe, 'namensteil'); assert.equal(finde(P, 'gibtsnicht').treffer.length, 0); assert.equal(sauber('"{58D0FB3206B6F859}Prefabs\\X.et"'), 'Prefabs/X.et'); });
test('Ausschnitt sagt, was fehlt', () => { const t = ausschnitt('a\nb\nc\nd', 2, 2); assert.match(t, /Zeilen 1 bis 1 ausgelassen/); assert.match(t, /2: b\n3: c/); assert.match(t, /1 weitere Zeilen, weiter mit --von=4/); });
test('Nachschlagen: Zeilen je Datei und mehrere Fragen in einem Aufruf', () => { assert.deepEqual(stelle('a/Foo.c:70-130'), ['a/Foo.c', { von: 70, zeilen: 61 }]); assert.deepEqual(stelle('Foo.c:5', { zeilen: 9 }), ['Foo.c', { zeilen: 9, von: 5 }]); assert.deepEqual(stelle('Foo.c', { von: 3 }), ['Foo.c', { von: 3 }]); assert.deepEqual(fragen(['A', 'AI', '+', 'B', '+']), [['A', 'AI'], ['B']]); assert.deepEqual(fragen([]), []); });
test('Paketliste wird gelesen',() => { const eintrag = (art, name, rest) => Buffer.concat([Buffer.from([art, name.length]), Buffer.from(name), rest]), u32 = n => { const b = Buffer.alloc(4); b.writeUInt32LE(n); return b; };
  const block = Buffer.concat([Buffer.from([0, 0]), u32(1), eintrag(0, 'Scripts', u32(1)), eintrag(1, 'EV_A.c', Buffer.concat([u32(0), u32(321), Buffer.alloc(16)]))]), kopf = Buffer.alloc(8); kopf.write('FILE'); kopf.writeUInt32BE(block.length, 4); assert.deepEqual(dateien(Buffer.concat([Buffer.alloc(12), kopf, block])), [{ name: 'Scripts/EV_A.c', groesse: 321 }]); });
test('fehlende Verweise: nur eigene Dateien, .st ausgenommen', () => { const t = [['a.conf', '"{0123456789ABCDEF}Configs/EV/Vorlagen.conf" "{0123456789ABCDEF}UI/layouts/EV/Panel.layout" "{0123456789ABCDEF}Prefabs/Vanilla.et" "{0123456789ABCDEF}Language/EV_text.st"']]; assert.deepEqual(fehlendeVerweise(t, ['Configs/EV/Vorlagen.conf']), ['UI/layouts/EV/Panel.layout <- a.conf']); });

test('stand.md wird gelesen', () => { const s = standVon('Phase: 3 Testen\nNächster Schritt: messen\n\n- Stopp 1 Plan: **freigegeben** 1.1.2027\n- Stopp 2 Test: offen\n'); assert.deepEqual(s, { phase: '3 Testen', nr: 3, naechster: 'messen', frei: [1] }); assert.equal(standVon('Phase: fertig').nr, 6); });
test('alle fünf Schritte sind da und lesbar', () => { const L = schritte(); assert.equal(L.length, 5); for (const s of L) { assert.ok(s.nr >= 1, s.name + ': Phase fehlt'); assert.notEqual(s.naechster, '?', s.name); } });
test('Aufruf: Werte mit Gleichheitszeichen und Zeilen bleiben ganz', () => assert.deepEqual(zerlegeAufruf(['release', 'hochladen', '1.0.0', '--freigabe=Ja, a=b']), { befehl: 'release', arg: ['hochladen', '1.0.0'], opt: { freigabe: 'Ja, a=b' } }));

// Werte der Rechnung nach der Probe vom 31.12.2026 (Mod-Plan, Abschnitt 7). Oberschenkel schwer ist gemessen: 82,5 s. Ändert sich das Modell absichtlich, hier nachtragen.
const SOLL = { 'T1_Oberschenkel': ['1:22', '13:19'], 'T1_BauchArm': ['0:54', '8:35'], 'T1_Bauch': ['1:40', '16:18'], 'T1_Huefte': ['0:58', '9:20'], 'T1_Spannung': ['1:34', '15:07'], 'T1_Atemweg': ['6:35', '65:22'], 'T2_Pneumothorax': ['4:17', '42:35'], 'T2_BeinArm': ['2:00', '19:38'], 'T3_Unterarm': ['9:53', '98:29'], 'T3_Hand': ['16:27', '164:07'], 'T4_Mehrfach': ['0:52', '8:12'] };
for (const [v, [normal, langsam]] of Object.entries(SOLL)) test('Rechenmodell: ' + v, () => assert.deepEqual([zeit(bisTod(v)), zeit(bisTod(v, 10))], [normal, langsam]));
test('Rechenmodell: Schmerz 50 % ergibt Puls 117,5 wie gemessen', () => { const p = s => Math.round(lauf({ ...MISSION, schmerz: s, max: 60 }).v.hr * 10) / 10; assert.deepEqual([p(0), p(.1), p(.5), p(.7), p(1)], [80, 80, 117.5, 130, 130]); });
test('45 s: keine Vorlage stirbt früher', () => assert.deepEqual(zuFrueh(), []));
test('45 s: ein zu schwerer Fall wird gefunden', () => assert.deepEqual(zuFrueh({ Leistenschlagader: { rate: 82, blut: 1 }, gut: { rate: 10 } }), ['Leistenschlagader']));
test('45 s: gilt auch für eine geänderte Vorlagendatei', () => { const conf = z => `EV_VorlagenListe {\n m_aVorlagen {\n  EV_Vorlage "{1}" {\n   m_sKennung "X"\n   m_aWunden {\n    EV_VorlagenWunde "{2}" {\n     m_sZone "Hips"\n     m_fZustand ${z}\n    }\n   }\n   m_fBlut 0.6\n  }\n }\n}\n`; assert.deepEqual(zuFrueh(liesVorlagen(conf(0.3))), ['X']); assert.deepEqual(zuFrueh(liesVorlagen(conf(0.8))), []); assert.throws(() => liesVorlagen(conf(0.3).replace('Hips', 'LeftLeg')), /unbekannte Trefferzone/); });
test('ACE-Stand ist eingetragen', () => { const g = JSON.parse(fs.readFileSync(path.join(import.meta.dirname ?? path.dirname(new URL(import.meta.url).pathname.slice(1)), '../ace_stand.json'), 'utf8')).gelesen; assert.ok(Object.keys(g).some(k => /MedicalCirculation/.test(k))); });

// Enforce leert die Liste, bevor es aus ihr liest (V13)
const liestSichSelbst = text => text.split('\n').flatMap((z, i) => /(?<![\w.])(\w+) = \{[^}]*(?<![\w.])\1\[/.test(z.replace(/\/\/.*/, '')) ? [i + 1] : []);
test('Skripte: keine Liste wird aus sich selbst neu angelegt', () => { assert.deepEqual(liestSichSelbst('a = {b[0], c[1]};\n\tpunkte = {punkte[i], punkte[i + 1]};\n// x = {x[0]}'), [2]);
  for (const ordner of ['mod', 'mod-test']) for (const p of alle(ordner, /\.c$/)) assert.deepEqual(liestSichSelbst(lies(p)), [], p); });
// Findet keine Dialoge, auch nicht "Eigenschaften bearbeiten" (V12)
const nimmtTopMenu = text => text.split('\n').flatMap((z, i) => /\bGetTopMenu\(/.test(z.replace(/\/\/.*/, '')) ? [i + 1] : []);
test('Skripte: kein Fenster über GetTopMenu', () => { assert.deepEqual(nimmtTopMenu('// GetTopMenu()\nx = GetMenuManager().GetTopMenu();'), [2]);
  for (const ordner of ['mod', 'mod-test']) for (const p of alle(ordner, /\.c$/)) assert.deepEqual(nimmtTopMenu(lies(p)), [], p); });
// Ein leerer Slot erbt nur mit der Kennung der Vorlage, sonst setzt er deren Ausrichtung zurück (V16)
const SLOTS_DES_SPIELS = ['5DB8C57A14F7A8AF'], leereSlots = text => [...text.matchAll(/Slot \w+ "\{([0-9A-F]{16})\}" \{\s*\}/g)].map(m => m[1]).filter(id => !SLOTS_DES_SPIELS.includes(id));
test('Layouts: kein leerer Slot mit eigener Kennung', () => { assert.deepEqual(leereSlots('Slot OverlayWidgetSlot "{5DB8C57A14F7A8AF}" {\n }\nSlot OverlayWidgetSlot "{3AE0447EC93FB272}" {\n }\nSlot LayoutSlot "{4A6876F21ADCDCE7}" {\n  HorizontalAlign 0\n }'), ['3AE0447EC93FB272']);
  for (const p of alle('mod/UI', /\.layout$/)) assert.deepEqual(leereSlots(lies(p)), [], p); });

// Texte der Mod: Ein fehlender Schlüssel fällt im Spiel nur dem auf, der das Spiel in dieser Sprache hat
const WURZEL = path.join(import.meta.dirname ?? path.dirname(new URL(import.meta.url).pathname.slice(1)), '../..'), lies = p => fs.readFileSync(path.join(WURZEL, p), 'utf8');
const alle = (ordner, art) => fs.readdirSync(path.join(WURZEL, ordner), { withFileTypes: true }).flatMap(e => e.isDirectory() ? alle(ordner + '/' + e.name, art) : art.test(e.name) ? [ordner + '/' + e.name] : []);
const liste = (text, block) => [...text.split(new RegExp(`^ ${block} \\{$`, 'm'))[1].split(/^ \}$/m)[0].matchAll(/^  "((?:[^"\\]|\\.)*)"$/gm)].map(m => m[1]);
const sprache = s => { const t = lies(`mod/Language/EV_localization.${s}.conf`), ids = liste(t, 'Ids'), texte = liste(t, 'Texts'); assert.equal(ids.length, texte.length, s + ': Listen verschieden lang'); return new Map(ids.map((id, i) => [id, texte[i]])); };
// V24: Ins Log schreibt nur eine Stelle je Projekt, sonst fehlt der Name davor oder derselbe Satz steht hundertfach da
const schreibtSelbst = text => text.split('\n').flatMap((z, i) => /\b(Print|PrintFormat|PrintToTty)\s*\(|\bDebug\.Error/.test(z.replace(/\/\/.*/, '')) ? [i + 1] : []);
test('Log: nur EV_Log und EV_Mess schreiben, mit dem Namen davor', () => {
  assert.deepEqual(schreibtSelbst('// Print("a")\nPrint("b");\n  PrintFormat("c");\nEV_Log.Warne("d");\nFlaschenPrint2();'), [2, 3]);
  for (const [ordner, stelle, name] of [['mod/Scripts', 'EV_Log.c', '[Casualty Scenario] '], ['mod-test/Scripts', 'EV_Mess.c', '[Casualty Scenario Test] EV_MESS ']]) {
    for (const d of alle(ordner, /\.c$/)) if (!d.endsWith('/' + stelle)) assert.deepEqual(schreibtSelbst(lies(d)), [], d + ' schreibt am Log-Helfer vorbei');
    const t = lies(alle(ordner, /\.c$/).find(d => d.endsWith('/' + stelle))), zeilen = t.split('\n').filter(z => /\bPrint\(/.test(z));
    assert.ok(t.includes(`NAME = "${name}"`) && zeilen.length && zeilen.every(z => z.includes('Print(NAME + ')), stelle);
  }
});

test('Texte: jeder benutzte Schlüssel ist deutsch und englisch da', () => {
  const de = sprache('de_de'), en = sprache('en_us'), code = alle('mod', /\.(c|conf|layout)$/).filter(p => !p.includes('/Language/')).map(lies).join('\n');
  const namen = (text, muster) => [...text.match(muster)[1].matchAll(/\w+/g)].map(m => m[0]), klassen = namen(lies('mod/Scripts/Game/EV/Kern/EV_Vorlagen.c').replace(/\/\/.*/g, ''), /enum EV_ESichtungsklasse\s*\{([^}]*)\}/), zonen = namen(lies('mod/Scripts/Game/EV/Editor/EV_Fensterwerte.c'), /ZONEN = \{([^}]*)\}/);
  const teile = { 'EV-Klasse_': klassen, 'EV-Hinweis_': klassen, 'EV-Zone_': zonen, 'EV-Medikament_': ['EPINEPHRINE', 'METOPROLOL', 'MORPHINE', 'NALOXONE', 'PHENYLEPHRINE'], 'EV-Region_': [...lies('mod/Scripts/Game/EV/Editor/EV_Lage.c').match(/REGIONEN = \{([^}]*)\}/)[1].matchAll(/ECharacterHitZoneGroup\.(\w+)/g)].map(m => m[1]), 'EV-Wert_': [...new Set([...lies('mod/Scripts/Game/EV/Editor/EV_Ueberblick.c').matchAll(/Befund\("(\w+)"/g)].map(m => m[1]))] };
  assert.ok(teile['EV-Wert_'].length >= 11); assert.equal(teile['EV-Region_'].length, 7);
  const benutzt = new Set([...code.matchAll(/#(EV-\w+)(" \+)?/g)].flatMap(([, id, weiter]) => { if (!weiter) return [id]; assert.ok(teile[id], id + ': zusammengesetzt, hier eintragen'); return teile[id].map(t => id + t); }));
  assert.ok(benutzt.size > 80); assert.deepEqual([...benutzt].filter(id => !de.get(id) || !en.get(id)), []); assert.deepEqual([...de.keys()], [...en.keys()]);
  const stellen = t => [...new Set(t.match(/%\d/g) ?? [])].sort().join(); assert.deepEqual([...de.keys()].filter(id => stellen(de.get(id)) !== stellen(en.get(id))), [], 'Platzhalter verschieden');
  const st = lies('mod/Language/EV_localization.st'); assert.deepEqual([...st.matchAll(/^   Id "(.*)"$/gm)].map(m => m[1]), [...de.keys()], 'Tabelle und Listen verschieden'); });
