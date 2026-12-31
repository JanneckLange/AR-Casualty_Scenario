// schritte.mjs: liest Phase, Freigaben und nächsten Schritt aus schritte/*/stand.md. Eigenes Modul, damit release.mjs und ev.mjs sich nicht gegenseitig laden (V03).
import fs from 'fs'; import path from 'path'; import { WURZEL } from './pfade.mjs';

/** Felder "Name: Wert" aus einer stand.md und die freigegebenen Stopps */
export function standVon(text) { const f = k => new RegExp(`^${k}:\\s*(.+?)\\s*$`, 'mi').exec(text)?.[1] || '?'; const phase = f('Phase'); return { phase, nr: /^fertig/i.test(phase) ? 6 : parseInt(phase) || 0, naechster: f('Nächster Schritt'), frei: [1, 2].filter(n => new RegExp(`^- Stopp ${n}[^\\n]*\\*\\*freigegeben`, 'mi').test(text)) }; }
export function schritte(wurzel = WURZEL) { const d = path.join(wurzel, 'schritte'); return !fs.existsSync(d) ? [] : fs.readdirSync(d).filter(n => fs.existsSync(path.join(d, n, 'stand.md'))).sort().map(name => ({ name, ...standVon(fs.readFileSync(path.join(d, name, 'stand.md'), 'utf8')) })); }
