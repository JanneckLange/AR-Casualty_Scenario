# Schritt 5: Mehrspieler

Phase: fertig
Nächster Schritt: -

- Stopp 1 Plan des Schritts: **freigegeben** 01.01.2027 (Nutzer: "Freigegeben, test aber noch nicht startem der rechner ist noch nicht ruhig")
- Stopp 2 Test: **freigegeben** 02.01.2027 (Nutzer: "Freigeben"). K6, die Pause im Spielstand, wird nicht gebaut. Was ein geladener Spielstand verliert, steht als Grenze in der Doku. N7, das Blut an der Kleidung bei später Beitretenden, bleibt "nicht geprüft"

**Inhalt:** Spieler auf einem anderen Rechner, später Beitretende, Dedicated Server, Speichern und Laden, Leistung auf Server und Client (Mod-Plan, Abschnitte 14 und 15).
**Fertig, wenn:** alles gemessen, was ohne Mitspieler geht (`plan.md`, Abschnitt 6), der Rest steht als "nicht geprüft" in der Doku.

## Hinweise

- Zusammenspiel mit NIRE Advanced GM, Advanced Medical Interface und der Defibrillator-Mod.
- Aus Schritt 4: Was geschieht mit Markern und ihren Figuren, wenn ein Spielstand geladen wird? Sind die Wunden noch da?
- **Leistung mitmessen** (Nutzer, 01.01.2027: "Teste bitte auch noch mal was die Mod an perdormance vom server und vlient zieht. Es sollte zu keinen laggs kommen"): `plan.md`, 6.5.
- Die Pause wird nicht im Spielstand mitgespeichert (Stopp 2, `plan.md`, K6). Gemessen: Nach dem Laden ist nicht nur die Pause weg, auch die Blutung, Verwundete aus Markern stehen auf, ein Tourniquet ist ab (`messung.md`, Lauf 3).
- **Kein Abend mit Mitspielern in diesem Schritt** (Nutzer, 01.01.2027: "Abend teste ich an anderer stelle, wenn die mission so weit ist. Die Mod ist nur ein teil davon"). `abend.md` ist nur ein Merkzettel dafür, `plan.md`, 6.7 nennt, was offen bleibt.

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
- 01.01.2027: `plan.md` und `abend.md` liegen zu Stopp 1 vor. Nur gelesen, nichts gebaut oder gemessen. Gefunden: Tourniquet abnehmen weckt nicht (K1), nach dem Laden eines Spielstands ist die Pause weg.
- 01.01.2027: Abend mit Mitspielern und ganzer Mod-Liste auf Wunsch des Nutzers herausgenommen. Stopp 1 weiter offen.
- 01.01.2027: Stopp 1 freigegeben. Server, Spiel und Messungen erst starten, wenn der Nutzer sagt, dass der Rechner ruhig ist.
- 01.01.2027: Erster Bauabschnitt geschrieben: `ev netz`, Netzwelt, Messhelfer der Probe (`EV_Netzlauf.c`), K1. Zweimal gegengelesen, die Befunde sind behoben, die letzten Änderungen am Messhelfer hat danach niemand mehr gelesen.
- 01.01.2027: PC vom Nutzer freigegeben ("Ja, leg los"). In der Workbench ohne Fehlerzeile übersetzt. Probe mit dem Gastgeber: wecken, speichern und laden gehen (`messung.md`). Ein Client auf demselben PC wird abgewiesen, weil beide dasselbe Steam-Konto haben: Es braucht den reinen Server. K1 ist übersetzt, im Spiel noch nicht geprüft.
- 01.01.2027: "Arma Reforger Server" ist installiert. Probe mit reinem Server und einem Client bestanden (`messung.md`). Zwei Clients zugleich gehen mit einem Konto nicht.
- Für Phase 4 vormerken: `docs/skript.md` nennt bei `wecker` und bei "Jemand behandelt die Figur" das Abnehmen eines Tourniquets noch nicht (K1).
- 01.01.2027: Läufe 1, 3, 4 und 5 ohne den Nutzer gemessen ("Ja, weiter"), siehe `messung.md`. Bestanden, in der Mod war nichts zu ändern. Einzige Grenze knapp verfehlt: das längste Bild des Servers bei L8 (30 statt 25 ms). K1 wirkt im Spiel. K2 und K5 entfallen. Verwundete der Mod kosten Server und Client so viel wie gleich schwer Verwundete ohne sie, Pausierte kosten den Server weniger.
- 01.01.2027: Die Messhelfer sind einmal gegengelesen, 15 Befunde, behoben. Auch die für Lauf 2 (`EV_Handgriffe.c`, `EV_LaufMeister.c`) und die Nachträge, 14 Befunde, behoben und vorgeprüft.
- 02.01.2027: Lauf 2a mit dem Nutzer: 15 von 17 Handgriffen gut. Das Tourniquet weckte auf einem eigenen Server nicht (K7), behoben, gegengelesen und mit echtem Client geprüft. Abnehmen geht dort an Lebenden gar nicht, das liegt am Spiel.
- Für Phase 4 vormerken: `wecker` ist beim Anlegen durch einen Client leer (`docs/skript.md`, Kommentar in `EV_Verwundete.c`), die Szenario-Aktion "Tourniquet" des Spiels weckt (`docs/mission.md`), Abnehmen an Lebenden (`docs/grenzen.md`).
- 02.01.2027: Lauf 2b mit dem Nutzer: G1, G2, G3 und L7 gut. G4 war ein Fehler der Mod: Ein übernommener Verwundeter blieb auf einem eigenen Server nach dem Abgeben stehen (K8), behoben, gegengelesen und mit echtem Client geprüft. E7 ohne den Nutzer gemessen: Ohne ACE Medical Hitzones gelten dieselben Zeiten.
- Für Phase 4 vormerken: In `docs/grenzen.md` und `docs/index.md` steht, der Betrieb ohne Hitzones sei nicht geprüft, das stimmt nicht mehr. Dazu die Grenze, wenn die eigene Figur während der Übernahme stirbt.
- Für Phase 4 vormerken: Hinweis zum Spielstand in `docs/grenzen.md` und `docs/mission.md`, die Liste "Nicht geprüft" kürzen, Mod-Plan Abschnitt 15.
- 02.01.2027: Stopp 2 freigegeben. Alles oben Vorgemerkte steht in `docs/`, README, Änderungsliste und Mod-Plan, vom Agenten `doku-pruefer` gegengelesen.
- Für Phase 5 vormerken: `workshop/TEXTE.md`, README und `docs/index.md` nennen noch 0.9.0, README und `docs/index.md` dazu die zwei Fehler, die erst danach behoben sind. In `workshop/TEXTE.md` steht außerdem, eigene Server und Spielstände seien nicht geprüft.
