# Schritt 5: Mehrspieler

Phase: 2 Bauen
Nächster Schritt: wartet auf den ruhigen Rechner, dann in der Workbench übersetzen und die Probe (`plan.md`, Abschnitt 9, Punkt 2)

- Stopp 1 Plan des Schritts: **freigegeben** 01.01.2027 (Nutzer: "Freigegeben, test aber noch nicht startem der rechner ist noch nicht ruhig")
- Stopp 2 Test: offen

**Inhalt:** Spieler auf einem anderen Rechner, später Beitretende, Dedicated Server, Speichern und Laden, Leistung auf Server und Client (Mod-Plan, Abschnitte 14 und 15).
**Fertig, wenn:** alles gemessen, was ohne Mitspieler geht (`plan.md`, Abschnitt 6), der Rest steht als "nicht geprüft" in der Doku.

## Hinweise

- Zusammenspiel mit NIRE Advanced GM, Advanced Medical Interface und der Defibrillator-Mod.
- Aus Schritt 4: Was geschieht mit Markern und ihren Figuren, wenn ein Spielstand geladen wird? Sind die Wunden noch da?
- **Leistung mitmessen** (Nutzer, 01.01.2027: "Teste bitte auch noch mal was die Mod an perdormance vom server und vlient zieht. Es sollte zu keinen laggs kommen"): `plan.md`, 6.5.
- Zu Stopp 2 entscheidet der Nutzer, ob die Pause künftig im Spielstand mitgespeichert wird (`plan.md`, K6).
- **Kein Abend mit Mitspielern in diesem Schritt** (Nutzer, 01.01.2027: "Abend teste ich an anderer stelle, wenn die mission so weit ist. Die Mod ist nur ein teil davon"). `abend.md` ist nur ein Merkzettel dafür, `plan.md`, 6.7 nennt, was offen bleibt.

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
- 01.01.2027: `plan.md` und `abend.md` liegen zu Stopp 1 vor. Nur gelesen, nichts gebaut oder gemessen. Gefunden: Tourniquet abnehmen weckt nicht (K1), nach dem Laden eines Spielstands ist die Pause weg.
- 01.01.2027: Abend mit Mitspielern und ganzer Mod-Liste auf Wunsch des Nutzers herausgenommen. Stopp 1 weiter offen.
- 01.01.2027: Stopp 1 freigegeben. Server, Spiel und Messungen erst starten, wenn der Nutzer sagt, dass der Rechner ruhig ist.
- 01.01.2027: Erster Bauabschnitt geschrieben: `ev netz`, Netzwelt, Messhelfer der Probe (`EV_Netzlauf.c`), K1. Zweimal gegengelesen, die Befunde sind behoben, die letzten Änderungen am Messhelfer hat danach niemand mehr gelesen. **Nicht übersetzt, im Spiel nicht geprüft.** Erprobt sind nur die Gegenproben von `ev netz`. Die Skripte und die Netzwelt sind deshalb noch nicht eingecheckt, sie liegen in `mod/` und `mod-test/`.
- Für Phase 4 vormerken: `docs/skript.md` nennt bei `wecker` und bei "Jemand behandelt die Figur" das Abnehmen eines Tourniquets noch nicht (K1).
