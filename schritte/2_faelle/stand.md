# Schritt 2: Fälle

Phase: fertig
Nächster Schritt: -

- Stopp 1 Plan des Schritts: **freigegeben** 31.12.2026
- Nachtrag zum Plan, Schaden beendet die Pause: **freigegeben** 01.01.2027
- Stopp 2 Test: **freigegeben** 01.01.2027 (Nutzer: "Freigegeben")

**Inhalt:** alle Vorlagen, Tote, KI und Haltung, Wecken durch Abstand und Behandlung, Pause vollständig, Felder zum Herzstillstand ausbauen (Mod-Plan, Abschnitte 2, 4, 7, 10, 11 und 13).
**Fertig, wenn:** jede Zeile aus Abschnitt 7 einmal gemessen, Tabelle berichtigt.

## Hinweise

- Erwartete Zeiten: `node werkzeug/ev.mjs verlauf`. Bei Pneumothorax sind es Mittelwerte, ACE würfelt je Minute: mehrere Figuren je Fall.

- Im Messlauf von Schritt 1 nicht benutzt, also hier mitmessen: `Pausiere`, `SetzeZeitfaktor`, `IstPausiert`, `m_bVorherHeilen`, `m_fSchmerz`, `m_bSpannungspneumothorax`, `m_bErbrochenes`, echte Treffer und Verbände in der Pause.
- Ein zweites `Setze` setzt Pause und Tempo auf die Werte des neuen Falls, auch wenn dort nichts angegeben ist (`docs/skript.md`).
- Heilt der Game Master eine Figur (`FullHeal`), muss unser Eintrag weg: sonst steht ihre Zeit weiter, oder das Einrechnen verlegt den Atemweg wieder. Neuer Eingriff, also in den Plan.
- Blut auf der Kleidung wird in der Pause immer mehr: `SCR_BloodOnClothesSystem` fragt nicht, ob die Blutung angehalten ist (im Skript gelesen, nicht gemessen).
- Doku in Phase 4: In `docs/skript.md` entfallen die Felder und der Abschnitt zum Herzstillstand, dafür ein Verweis auf den Abschnitt "Cardiac arrest for AI" der README, in `docs/grenzen.md` und `CHANGELOG.md` die Zeilen dazu. Hitzones ist keine Abhängigkeit mehr (`README.md`, `docs/index.md`, `workshop/TEXTE.md`).
- In der Pause laufen auch die Sperrzeit nach dem Erbrechen und das Abklingen von Medikamenten weiter (gelesen, nicht gemessen).

- Doku in Phase 4: `docs/skript.md` (Abschnitt "Pause": Treffer und Behandlung wecken, `GetOnGeweckt` nennt auch den Verursacher) und `docs/grenzen.md` (Zeile zu echten Treffern).
- Doku in Phase 4, Hinweis für Sanitäter: Wer einen Bewusstlosen auf den Rücken dreht, kann damit seinen Atemweg verlegen (ACE, 30 %), und das bleibt auch nach dem Aufwachen so. Danach den Kopf überstrecken.
- Schmerz ist entschieden: Die Vorlagen setzen keinen (Nutzer, 01.01.2027: "Schmerz nur bei spielern relevant im ui").

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
- 31.12.2026: `plan.md` geschrieben, alle Klassen in den Skripten belegt. Mod-Plan dabei berichtigt: "nicht zu retten", Leiste, Wecken durch Behandlung, Zeiten beim Pneumothorax. Rechenmodell um den Wurf je Minute ergänzt (`werkzeug/modell/zufall.mjs`).
- 31.12.2026: Stopp 1 nicht freigegeben, der Nutzer hat neue Vorgaben gemacht: nur Verletzungen und die Pause, mindestens 45 s bis zum Tod, Tote erlaubt, Verteilung einstellbar (Mod-Plan, Abschnitt 2, Punkte 6 bis 9). `plan.md` danach neu geschrieben.
- 31.12.2026: Nutzer: "Plan bleibt. Ändern der einstellung kommt in die Readme, mit info über effekt". Gemessen wird also weiter mit `m_bCardiacArrestForAIEnabled` 0, der Hinweis steht in `README.md`. Stopp 1 ist damit noch nicht freigegeben.
- 31.12.2026: Stopp 1 freigegeben (Nutzer: "Freigegeben / Ich baue alles nach Plan, das Unsicherste zuerst. Der Langlauf bleibt freiwillig").
- 31.12.2026: gebaut, einmal gegengelesen, Befunde behoben, ohne Fehlerzeile übersetzt. Im Spiel ist noch nichts davon gelaufen. Abweichungen und Grenzen: `plan.md`, Abschnitt 9.
- 01.01.2027: Probe 1 gelaufen (`messung.md`). Haltung, Abstand, Medikamente und Zeiten bis zum Tod passen. Die KI lief dabei bei keiner Figur, das prüft erst Probe 2.
- 01.01.2027: Probe 2 gelaufen (`messung.md`). Zwei Erwartungen waren falsch gerechnet (Schmerz, H2) und sind berichtigt, an der Mod war nichts zu ändern. Nutzer dazu: Die Pause beginnt nur auf Befehl, Medikamente stehen in der Pause still (Mod-Plan, Abschnitt 4).
- 01.01.2027: Messlauf gelaufen (`messung.md`). Alle Vorlagen im Rahmen, niemand stirbt vor 45 s. Bei H2 war die Erwartung noch einmal unvollständig (zwei Würfe für die Lunge), dadurch auch die Aussage zur Rettung von T4 im Mod-Plan. Beides berichtigt, die Mod blieb unverändert.
- 01.01.2027: Handprobe gelaufen (`handprobe.md`, `messung.md`). Behandeln, Retten und Heilen gehen. Neue Vorgabe: Jeder Schaden beendet die Pause. Offen: Koffer, Schießen auf Pausierte. Am Ende Abbruch im Rollenmenü des Spiels, weil der Testwelt eine Karte fehlt (V09).
- 01.01.2027: Nachtrag freigegeben (Nutzer: "Freigegeben / Ich baue alles nach Abschnitt 11 und bereite den kurzen Lauf vor"), gebaut, gegengelesen, ohne Fehlerzeile übersetzt. Im Spiel noch nicht gelaufen. Beim Gegenlesen gefunden und behoben: Treffer in die Weste hätten nicht geweckt. Gegenüber der freigegebenen Fassung weckt auch Gift, der Aufprall zählt auch in den ersten 5 s nach `Pausiere` nicht, und die Messliste ist länger.
- 01.01.2027: Lauf zum Nachtrag und zweite Handprobe gelaufen (`messung.md`). Alle Zeilen wie erwartet, auch echte Schüsse und eine Granate wecken. Der verlegte Atemweg bei `Retten2` ist geklärt: Der Nutzer hatte die Figur kurz davor gedreht, dabei würfelt ACE ihn neu.
- 01.01.2027: Stopp 2 freigegeben (Nutzer: "Freigegeben"). Dokumentiert: `docs/skript.md`, `docs/vorlagen.md`, `docs/grenzen.md`, `docs/index.md`, README, Änderungsliste, Workshop-Text, Mod-Plan. Veröffentlicht wurde nichts.
