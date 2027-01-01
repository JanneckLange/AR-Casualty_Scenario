// pfade.mjs: alle Orte an einer Stelle. Andere Rechner: Umgebungsvariablen setzen.
import path from 'path'; import os from 'os'; import { fileURLToPath } from 'url';

export const WURZEL = path.dirname(path.dirname(fileURLToPath(import.meta.url)));
export const WZ = path.join(WURZEL, '.wz');                 // Zwischenstände, nicht im Git
export const MOD = path.join(WURZEL, 'mod');                // die Mod, genau das wird gepackt
export const MODTEST = path.join(WURZEL, 'mod-test');       // Testwelt und Messhelfer, wird nie gepackt
export const SPIEL = process.env.ARMA_SPIEL || 'D:/SteamLibrary/steamapps/common/Arma Reforger';
export const SERVER = process.env.ARMA_SERVER || SPIEL + ' Server';          // kostenloses "Arma Reforger Server" aus Steam
export const WBEXE = process.env.ARMA_WORKBENCH || 'D:/SteamLibrary/steamapps/common/Arma Reforger Tools/Workbench/ArmaReforgerWorkbenchSteamDiag.exe';
const SPIELE = path.join(os.homedir(), 'Documents/My Games');
export const INSTALLIERT = path.join(SPIELE, 'ArmaReforger/addons');        // Mods aus dem Workshop, auch ACE
/** Startparameter: Die Workbench sucht sonst nur im eigenen Addon-Ordner und findet weder ACE noch mod/ (Wiki: addonsDir, Komma getrennt, absolute Pfade) */
export const ADDONDIRS = ['-addonsDir', [WURZEL, INSTALLIERT].map(p => path.resolve(p)).join(',')];
export const LOGS = path.join(SPIELE, 'ArmaReforgerWorkbench/logs');
// Eigene Merkdatei. Das Schilder-Projekt hat seine eigene: Jedes hält die Workbench des anderen für fremd und lässt sie in Ruhe.
export const PIDDATEI = path.join(os.tmpdir(), 'ev_casualty/wb.pid');
export const REPO = 'JanneckLange/AR-Casualty_Scenario';
export const SEITE = 'https://jannecklange.github.io/AR-Casualty_Scenario/';
