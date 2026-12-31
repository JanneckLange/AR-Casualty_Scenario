// zufall.mjs: Verlauf mit gewürfeltem Pneumothorax. verlauf.mjs rechnet ihn mit festem Takt, im Spiel gilt ein gemeinsamer Minutentakt (gemessen, schritte/1_kern/messung.md).
// Erster Wurf 0 bis 60 s nach dem Wecken. Ohne Spannung je Wurf 10 % Spannung mit Schritt, sonst 70 % Schritt; mit Spannung jeder Wurf ein Schritt (ACE_Medical_PneumothoraxJob).
const SVR = 12.443 / (80 * 95), lerp = (a, b, t) => a + (b - a) * t;
const wuerfel = start => { let s = start; return () => (s = (s * 1664525 + 1013904223) % 4294967296) / 4294967296 };
function einmal({ ptx = 0, span = false, rate = 0, blut = 1 }, tempo, zufall) {
  let hr = 80, map = 12.443, h = blut, kritisch = false, naechster = zufall() * 60, takt = 0;
  for (let t = -60; t < 40000; t++) { // die ersten 60 s sind das Einrechnen ohne Blutverlust
    const af = Math.min(40, 14.573 / (1 - ptx)); let ziel = 80 + (af > 14.573 ? 2 * (af - 14.573) : 0);
    if (kritisch && h < .4) ziel = hr * 14.3 * lerp(.5, 1, h) / Math.max(6, map);
    hr = lerp(hr, ziel, .5); const hzv = hr * 95 * h * (span ? .455 : 1); map = hzv * SVR;
    if (hr > 220 || h <= .2 || (map < 5.21 && hr <= 30)) return { t, grund: 'Blut' };
    kritisch = (map < 5.21 && hr <= 40) || h <= .4;
    if (t < 0) continue;
    h -= Math.min(rate * 1.15, Math.max(20, hzv / 60)) * tempo / 3000;
    if (t < naechster) continue;
    naechster += 60; takt += tempo; if (takt < .999) continue; takt -= 1;
    let schritt = span; if (!span) { if (zufall() < .1) span = schritt = true; else schritt = zufall() < .7 }
    if (schritt && (ptx = Math.min(.85, ptx + .22)) >= .85) return { t, grund: 'Lunge' };
  }
  return { t: Infinity, grund: 'lebt' };
}
/** Sekunden bis zum Herzstillstand aus n Läufen: frühestens, Mittel, spätestens, dazu der Anteil, der am Blutverlust stirbt */
export function gewuerfelt(vorlage, faktor = 1, n = 4000) {
  const z = wuerfel(12345), L = Array.from({ length: n }, () => einmal(vorlage, 1 / faktor, z)).sort((a, b) => a.t - b.t);
  return { frueh: L[0].t, mittel: L.reduce((a, b) => a + b.t, 0) / n, spaet: L[n - 1].t, blut: L.filter(x => x.grund === 'Blut').length / n };
}
