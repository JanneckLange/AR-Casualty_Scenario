// vorlagen.mjs: erwartete Zeiten der Vorlagen, gerechnet mit verlauf.mjs. Die Fälle kommen aus mod/Configs/EV/Vorlagen.conf, dort werden sie geändert.
import { readFileSync } from 'fs';
import { lauf, blutung } from './verlauf.mjs';
import { gewuerfelt } from './zufall.mjs';
export const zeit = s => s === undefined ? '–' : `${Math.floor(s / 60)}:${String(Math.round(s % 60)).padStart(2, '0')}`;
const DATEI = new URL('../../mod/Configs/EV/Vorlagen.conf', import.meta.url);
/** Namen der Trefferzonen im Spiel und im Rechenmodell */
const ZONEN = { Head: 'Kopf', Neck: 'Hals', Chest: 'Brust', Abdomen: 'Bauch', Hips: 'Huefte', Arm: 'Oberarm', Forearm: 'Unterarm', Hand: 'Hand', Thigh: 'Oberschenkel', Calf: 'Unterschenkel', Foot: 'Fuss' };
const zone = name => { const z = ZONEN[name] ?? (/^[LR]/.test(name) ? ZONEN[name.slice(1)] : undefined); if (!z) throw new Error('unbekannte Trefferzone ' + name); return z; };
/** Fälle aus Vorlagen.conf im Format von verlauf.mjs. Tote haben keinen Verlauf und fehlen hier */
export function liesVorlagen(text) {
  const faelle = {};
  for (const block of text.split(/^\s*EV_Vorlage "/m).slice(1)) {
    const zahl = (feld, sonst) => { const t = block.match(new RegExp('\\b' + feld + ' ([\\d.]+)')); return t ? Number(t[1]) : sonst; };
    const kennung = block.match(/\bm_sKennung "([^"]+)"/)?.[1];
    if (!kennung) throw new Error('Vorlage ohne Kennung');
    if (faelle[kennung]) throw new Error('Kennung doppelt: ' + kennung);
    if (zahl('m_bTot', 0)) continue;
    const wunden = block.split('EV_VorlagenWunde "').slice(1).map(t => [t.match(/m_sZone "([^"]+)"/)?.[1] ?? 'LThigh', Number(t.match(/m_fZustand ([\d.]+)/)?.[1] ?? .8)]);
    faelle[kennung] = { rate: wunden.reduce((summe, [z, zustand]) => summe + blutung(zone(z), zustand), 0), blut: zahl('m_fBlut', 1), ptx: zahl('m_fPneumothorax', 0), span: !!zahl('m_bSpannungspneumothorax', 0), frei: !zahl('m_bZungeVerlegt', 0) && !zahl('m_bErbrochenes', 0), schmerz: zahl('m_fSchmerz', 0) };
  }
  return faelle;
}
export const VORLAGEN = liesVorlagen(readFileSync(DATEI, 'utf8'));
/** Vorgabe des Nutzers vom 31.12.2026: Ohne Behandlung stirbt niemand früher als 45 s nach dem Ende der Pause */
export const MINDESTENS = 45;
/** Namen der Fälle, die früher sterben können. Pneumothorax zählt mit dem frühesten Wurf */
export const zuFrueh = (faelle = VORLAGEN) => Object.entries(faelle).filter(([, f]) => (f.ptx ? gewuerfelt(f).frueh : lauf({ ...MISSION, ...f, max: 40000 }).ev.ARREST) < MINDESTENS).map(([n]) => n);
/** Die SpO2-Schwellen fehlen in den Einstellungen der Missionen und gelten im Spiel als 0 (Probe vom 31.12.2026) */
export const MISSION = { spo2: [0, 0, 0] };
/** Sekunden bis zum Herzstillstand; beim NPC mit den Einstellungen der Missionen ist das der Tod */
export const bisTod = (vorlage, faktor = 1) => lauf({ ...MISSION, ...VORLAGEN[vorlage], tempo: 1 / faktor, max: 40000 }).ev.ARREST;
export function zeige() { console.log(`${'Vorlage (ohne Hilfe, tot nach)'.padEnd(50)} normal     x10`); for (const v of Object.keys(VORLAGEN)) {
    if (!VORLAGEN[v].ptx || VORLAGEN[v].span) { console.log(v.padEnd(50), zeit(bisTod(v)).padStart(6), zeit(bisTod(v, 10)).padStart(7)); continue; }
    const [n, x] = [gewuerfelt(VORLAGEN[v]), gewuerfelt(VORLAGEN[v], 10)], t = g => `${zeit(g.mittel)} (${zeit(g.frueh)} bis ${zeit(g.spaet)})`;
    console.log(v.padEnd(50), t(n).padStart(6), '  x10:', t(x), ' gewürfelt');
  }
}
