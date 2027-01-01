// verteilung.mjs: rechnet EV_Verteilung.Teile nach. Voreinstellung und Klassen kommen aus mod/Configs/EV/Vorlagen.conf
import { readFileSync } from 'fs';
const DATEI = new URL('../../mod/Configs/EV/Vorlagen.conf', import.meta.url);
/** Anteile der Voreinstellung: T1, T2, T3, T4, Tote */
export const liesAnteile = text => ['m_iT1', 'm_iT2', 'm_iT3', 'm_iT4', 'm_iTote'].map(feld => { const t = text.match(new RegExp('\\b' + feld + ' (\\d+)')); if (!t) throw new Error(feld + ' fehlt in Vorlagen.conf'); return Number(t[1]); });
export const STANDARD = liesAnteile(readFileSync(DATEI, 'utf8'));
/** Abrunden, was fehlt bekommen die mit dem größten Rest, bei Gleichstand der vordere. Summe ist immer n */
export function teile(n, anteile = STANDARD) {
  const a = anteile.map(x => Math.min(Math.max(x, 0), 1000)), summe = a.reduce((x, y) => x + y, 0);
  if (!summe) return [];
  const zahlen = a.map(x => Math.floor(x * n / summe)), reste = a.map(x => x * n % summe);
  for (let offen = n - zahlen.reduce((x, y) => x + y, 0); offen > 0; offen--) { const i = reste.indexOf(Math.max(...reste)); zahlen[i]++; reste[i] = -1; }
  return zahlen;
}
