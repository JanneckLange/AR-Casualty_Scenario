// vorlagen.mjs: erwartete Zeiten der Vorlagen aus Abschnitt 7 des Mod-Plans, gerechnet mit verlauf.mjs. Kein Spieltest.
import { lauf } from './verlauf.mjs';
export const zeit = s => s === undefined ? '–' : `${Math.floor(s / 60)}:${String(Math.round(s % 60)).padStart(2, '0')}`;
const Z = z => 32.5 * (1 - z), K = z => 9.75 * (1 - z); // Blutung je Sekunde: Zone, Kopf
export const VORLAGEN = {
  'Oberschenkel schwer, Blut 75': { rate: Z(.3), blut: .75 },
  'Bauch schwer, Arm mittel, Blut 60': { rate: Z(.3) + Z(.6), blut: .6 },
  'Bauch mittel, Blut 75': { rate: Z(.6), blut: .75 },
  'Leiste, Blut 90': { rate: 100, blut: .9 },
  'Spannungspneumothorax 22, Brust mittel, Blut 85': { ptx: .22, span: true, rate: Z(.6), blut: .85 },
  'Atemweg verlegt, Kopf mittel, Blut 85': { frei: false, rate: K(.6), blut: .85 },
  'Pneumothorax 22, Brust leicht, Blut 90': { ptx: .22, rate: Z(.8), blut: .9 },
  'Unterschenkel und Unterarm mittel, Blut 85': { rate: 2 * Z(.6), blut: .85 },
  'Unterarm leicht, Blut 100': { rate: Z(.8) },
  'Hand leicht, Blut 100': { rate: Z(.9) },
};
/** Sekunden bis zum Herzstillstand; beim NPC mit den Einstellungen der Missionen ist das der Tod */
export const bisTod = (vorlage, faktor = 1) => lauf({ ...VORLAGEN[vorlage], tempo: 1 / faktor, max: 40000 }).ev.ARREST;
export function zeige() { console.log(`${'Vorlage (ohne Hilfe, tot nach)'.padEnd(50)} normal     x10`); for (const v of Object.keys(VORLAGEN)) console.log(v.padEnd(50), zeit(bisTod(v)).padStart(6), zeit(bisTod(v, 10)).padStart(7)); }
