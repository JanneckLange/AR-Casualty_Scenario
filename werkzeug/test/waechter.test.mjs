// Gegenprobe zum Wächter-Hook: verbotene Befehle müssen blocken, harmlose dürfen nicht.
import test from 'node:test'; import assert from 'node:assert/strict'; import { spawnSync } from 'child_process'; import path from 'path'; import { WURZEL } from '../pfade.mjs';
const HOOK = path.join(WURZEL, '.claude/hooks/waechter.mjs'), geblockt = command => spawnSync(process.execPath, [HOOK], { input: JSON.stringify({ tool_name: 'Bash', tool_input: { command } }), encoding: 'utf8' }).stdout.includes('"deny"');
const X = '"/d/SteamLibrary/steamapps/common/Arma Reforger Tools/Workbench/ArmaReforgerWorkbenchSteamDiag.exe"';
for (const c of [X + ' -help', X + ' -gproj a.gproj &', 'cd /d && ' + X + ' -gproj x', 'WB=' + X + '; "$WB" -gproj x', X + ' -publishAddon', 'taskkill //IM ArmaReforgerWorkbenchSteamDiag.exe //F', 'Stop-Process -Name ArmaReforgerWorkbenchSteamDiag -Force', 'pkill -f workbench', 'Start-Process "D:\\x\\ArmaReforgerWorkbenchSteamDiag.exe"'])
  test('blockt: ' + c.slice(0, 70), () => assert.ok(geblockt(c)));
for (const c of ['node werkzeug/ev.mjs wb start', 'node werkzeug/ev.mjs packen', 'taskkill //PID 4711 //F', 'grep -rn "taskkill /IM ArmaReforgerWorkbench" wissen', "cat > a.md <<'E'\ntaskkill /IM ArmaReforgerWorkbench.exe\nE\nls", 'ls "/c/Users/lange/Documents/My Games/ArmaReforgerWorkbench/addons"', 'tasklist | grep -i workbench', 'git commit -m "taskkill /IM workbench entfernt"', 'Get-Process | Where-Object { $_.ProcessName -like "*Workbench*" }'])
  test('lässt durch: ' + c.slice(0, 70).replace(/\n/g, ' '), () => assert.ok(!geblockt(c)));
test('kaputte Eingabe stört nicht', () => { const r = spawnSync(process.execPath, [HOOK], { input: 'kein json', encoding: 'utf8' }); assert.equal(r.status, 0); assert.equal(r.stdout, ''); });
