// pak.mjs: liest Spieldaten und installierte Mods aus den .pak-Dateien, nur lesend. Dazu der Draht zur laufenden Workbench (Net API).
// Paket-Index zählt ab Dateianfang, deshalb nicht game_read von enfusion-mcp benutzen (F74).
import fs from 'fs'; import path from 'path'; import os from 'os'; import zlib from 'zlib'; import { pathToFileURL } from 'url';
import { SPIEL, INSTALLIERT } from './pfade.mjs';

/** Ordner des npm-Pakets enfusion-mcp (liefert den Pak-Index und den Net-API-Client) */
export function mcpLib() {
  if (process.env.ENFUSION_MCP) return process.env.ENFUSION_MCP;
  const npx = path.join(os.homedir(), 'AppData/Local/npm-cache/_npx'); let best = null;
  if (fs.existsSync(npx)) for (const d of fs.readdirSync(npx)) {
    const p = path.join(npx, d, 'node_modules/enfusion-mcp');
    if (fs.existsSync(path.join(p, 'dist/pak/vfs.js'))) { const t = fs.statSync(p).mtimeMs; if (!best || t > best.t) best = { p, t }; }
  }
  if (!best) throw new Error('enfusion-mcp nicht gefunden: ENFUSION_MCP auf den Paketordner setzen (node_modules/enfusion-mcp)');
  return best.p;
}

async function oeffne(paks) {
  const { PakVirtualFS } = await import(pathToFileURL(path.join(mcpLib(), 'dist/pak/vfs.js')).href);
  const laut = console.error; console.error = () => {}; let v; try { v = new PakVirtualFS(paks); } finally { console.error = laut; }
  const klein = new Map(); for (const p of v.allFilePaths()) klein.set(p.toLowerCase(), p); const fds = {};
  return {
    hat: p => klein.has(p.toLowerCase()),
    pfade: () => [...klein.values()],
    lies(gesucht) {
      const p = klein.get(gesucht.toLowerCase()); if (!p) throw new Error('nicht enthalten: ' + gesucht);
      const r = v.fileIndex.get(p), e = r.entry, fd = fds[r.pakPath] ??= fs.openSync(r.pakPath, 'r');
      const n = e.compressed ? e.compressedLen : e.decompressedLen, b = Buffer.alloc(n); if (fs.readSync(fd, b, 0, n, e.offset) !== n) throw new Error('Paket zu kurz: ' + p);
      const u = e.compressed ? zlib.inflateSync(b) : b; if (u.length !== e.decompressedLen) throw new Error('Länge falsch: ' + p); return u;
    },
  };
}
const pakIn = d => fs.readdirSync(d).filter(f => f.endsWith('.pak')).map(f => path.join(d, f));

/** Spieldaten (core und data), dazu kennung(p) = GUID der Ressource */
export async function spiel() {
  const A = path.join(SPIEL, 'addons'), s = await oeffne(['core', 'data'].flatMap(d => pakIn(path.join(A, d)))); let rdb;
  s.kennung = p => { // resourceDatabase.rdb: Länge mit Nullbyte (4 Bytes), Pfad, 7 Bytes, dann 8 Bytes rückwärts
    rdb ??= ['data', 'core'].map(d => fs.readFileSync(path.join(A, d, 'resourceDatabase.rdb')));
    const t = Buffer.from(p, 'latin1'), l = Buffer.alloc(4); l.writeUInt32LE(t.length + 1); const such = Buffer.concat([l, t]);
    for (const b of rdb) { const i = b.indexOf(such); if (i >= 0) { const j = i + such.length + 7, k = Buffer.from(b.subarray(j, j + 8)).reverse().toString('hex').toUpperCase(); return /^0+$/.test(k) ? null : k; } }
    return null; };
  return s;
}

/** Version eines installierten Mods laut ServerData.json */
export function version(ordner) { try { return JSON.parse(fs.readFileSync(path.join(INSTALLIERT, ordner, 'ServerData.json'), 'utf8').replace(/^\ufeff/, '')).revision.version; } catch { return null; } }
/** Installierte Mods, deren Ordnername passt: [{ ordner, version, oeffnen() }] */
export function mods(muster) {
  const re = new RegExp(muster, 'i');
  return fs.readdirSync(INSTALLIERT).filter(d => re.test(d) && fs.statSync(path.join(INSTALLIERT, d)).isDirectory()).map(d => ({ ordner: d, version: version(d), oeffnen: async () => { const p = pakIn(path.join(INSTALLIERT, d)); return p.length ? oeffne(p) : null; } }));
}

let _client;
/** Aufruf eines Net-API-Handlers in der laufenden Workbench (Port 5775) */
export async function netz(funktion, daten = {}, timeout = 8000) {
  if (!_client) { const m = await import(pathToFileURL(path.join(mcpLib(), 'dist/workbench/client.js')).href); _client = new m.WorkbenchClient('127.0.0.1', 5775); }
  // skipAutoLaunch: ohne das startet der Client bei Fehlern selbst eine Workbench und beendet eine laufende hart (F40)
  return _client.rawCall(funktion, daten, { timeout, skipAutoLaunch: true });
}
