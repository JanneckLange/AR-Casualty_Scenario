// vorlagen.mjs: erwartete Zeiten der Vorlagen aus Abschnitt 7 des Mod-Plans, gerechnet mit verlauf.mjs.
import { lauf, blutung } from './verlauf.mjs';
export const zeit = s => s === undefined ? '–' : `${Math.floor(s / 60)}:${String(Math.round(s % 60)).padStart(2, '0')}`;
const LEICHT = .8, MITTEL = .6, SCHWER = .3;
export const VORLAGEN = {
  'Oberschenkel schwer, Blut 75': { rate: blutung('Oberschenkel', SCHWER), blut: .75 },
  'Bauch schwer, Arm mittel, Blut 60': { rate: blutung('Bauch', SCHWER) + blutung('Oberarm', MITTEL), blut: .6 },
  'Bauch mittel, Blut 75': { rate: blutung('Bauch', MITTEL), blut: .75 },
  'Leiste, Blut 90': { rate: blutung('Leiste', .5), blut: .9 },
  'Spannungspneumothorax 22, Brust mittel, Blut 85': { ptx: .22, span: true, rate: blutung('Brust', MITTEL), blut: .85 },
  'Atemweg verlegt, Kopf mittel, Blut 85': { frei: false, rate: blutung('Kopf', MITTEL), blut: .85 },
  'Pneumothorax 22, Brust leicht, Blut 90': { ptx: .22, rate: blutung('Brust', LEICHT), blut: .9 },
  'Unterschenkel und Unterarm mittel, Blut 85': { rate: blutung('Unterschenkel', MITTEL) + blutung('Unterarm', MITTEL), blut: .85 },
  'Unterarm leicht, Blut 100': { rate: blutung('Unterarm', LEICHT) },
  'Hand leicht, Blut 100': { rate: blutung('Hand', LEICHT) },
};
/** Die SpO2-Schwellen fehlen in den Einstellungen der Missionen und gelten im Spiel als 0 (Probe vom 31.12.2026) */
export const MISSION = { spo2: [0, 0, 0] };
/** Sekunden bis zum Herzstillstand; beim NPC mit den Einstellungen der Missionen ist das der Tod */
export const bisTod = (vorlage, faktor = 1) => lauf({ ...MISSION, ...VORLAGEN[vorlage], tempo: 1 / faktor, max: 40000 }).ev.ARREST;
export function zeige() { console.log(`${'Vorlage (ohne Hilfe, tot nach)'.padEnd(50)} normal     x10`); for (const v of Object.keys(VORLAGEN)) console.log(v.padEnd(50), zeit(bisTod(v)).padStart(6), zeit(bisTod(v, 10)).padStart(7)); }
