// waechter.mjs (Hook vor Bash und PowerShell): blockt bekannte Fehlgriffe mit Begründung. Kein Schutz gegen Absicht, nur gegen Versehen.
// Nummern: wissen/fehlerkatalog.md. Gegenprobe: node werkzeug/ev.mjs test
let roh = ''; for await (const c of process.stdin) roh += c; let befehl = ''; try { befehl = String(JSON.parse(roh).tool_input?.command || ''); } catch { process.exit(0); }
// Heredoc-Inhalte sind Text, keine Befehle; einfache Zuweisungen (WB="...") einsetzen
let t = befehl.replace(/<<-?\s*(['"]?)(\w+)\1[^\n]*\n[\s\S]*?\n\s*\2(?=\n|$)/g, '\n').replace(/@(['"])\r?\n[\s\S]*?\n\1@/g, "''");
const w = {}; for (const m of t.matchAll(/(?:^|[\s;&])\$?([A-Za-z_]\w*)\s*=\s*("[^"\n]*"|'[^'\n]*'|[^\s;&|]+)/g)) w[m[1]] = m[2].replace(/^["']|["']$/g, '');
t = t.replace(/\$\{?([A-Za-z_]\w*)\}?/g, (g, n) => w[n] ?? g);
const teile = []; { let a = '', q = null; for (const c of t) { if (q) { a += c; if (c === q) q = null; } else if (c === '"' || c === "'") { q = c; a += c; } else if (/[;\n|&]/.test(c)) { teile.push(a); a = ''; } else a += c; } teile.push(a); }
const EXE = /ArmaReforgerWorkbench\w*\.exe|ArmaReforgerWorkbenchSteamDiag/i, ZIEL = /workbench|reforger/i; let grund = '';
for (let s of teile) {
  s = s.trim().replace(/^([A-Za-z_]\w*=("[^"]*"|'[^']*'|\S*)(\s+|$))+/, '').replace(/^(&\s*|(exec|nohup|start|timeout\s+\S+)\s+|\(+\s*)/i, ''); const m = /^("[^"]*"|'[^']*'|\S+)\s*([\s\S]*)$/.exec(s); if (!m) continue; const prog = m[1].replace(/["']/g, ''), rest = m[2];
  if (ZIEL.test(rest) && (/(^|[\\/])taskkill(\.exe)?$/i.test(prog) && /\/{1,2}IM\b/i.test(rest) || /^(Stop-Process|kill|spps)$/i.test(prog) && /-(Name|ProcessName)\b/i.test(rest) || /^(pkill|killall)$/.test(prog)))
    grund = 'F41: Beenden nach Programmname trifft auch die Workbench des Nutzers oder des Schilder-Projekts. Nur die eigene beenden: node werkzeug/ev.mjs wb stop';
  else if (EXE.test(prog.split(/[\\/]/).pop())) grund = /(^|\s)-{1,2}h(elp)?\b/i.test(rest) ? 'F42: Die Workbench kennt -help nicht und startet eine normale Instanz.' : 'F41: Workbench nur über node werkzeug/ev.mjs wb start (prüft, ob schon eine läuft, und findet ACE), packen über ev packen, Upload über ev release hochladen.';
  else if (/^Start-Process$/i.test(prog) && EXE.test(rest)) grund = 'F41: Workbench nur über node werkzeug/ev.mjs wb start.';
  if (grund) break;
}
if (grund) console.log(JSON.stringify({ hookSpecificOutput: { hookEventName: 'PreToolUse', permissionDecision: 'deny', permissionDecisionReason: grund } }));
