# Schritt 3: Oberfläche

Phase: 1 Planen
Nächster Schritt: Skill `planen`

- Stopp 1 Plan des Schritts: offen
- Stopp 2 Test: offen

**Inhalt:** Fenster, Ausblenden, zweites Panel (Mod-Plan, Abschnitte 3 und 12).
**Fertig, wenn:** jede Einstellung aus 3.1 wirkt an NPC und Spieler, alte Einträge weg.

## Hinweise

- Entschieden (Nutzer 31.12.2026, "Keine weiteren Medizinischen attribute"): Die Mod bietet keine Regler für Blutungstempo, Erholung und Bewusstlosigkeit an.
- Den Nutzer beim Planen fragen: Sollen diese Regler und "eigene Medizinwerte" des Spiels sichtbar bleiben oder ausgeblendet werden (Mod-Plan, 3.2)?
- Fällt eine eigene Zusammenstellung unter 45 s, zeigt das Fenster einen Hinweis (Mod-Plan, Abschnitt 7).
- Übernimmt ein Game Master einen Verwundeten und gibt ihn wieder frei, schaltet das Spiel dessen KI ein (`SCR_PlayerController.c`:392, nur gelesen): hier lösen und messen.
- Wo die Klassen zur Auswahl stehen, steht die Bedeutung dabei: T1 sofort, T2 dringend, T3 leicht, T4 kaum zu retten (Mod-Plan, Abschnitt 2, Punkt 9).
- Fälle an Spielerfiguren sind noch nicht gemessen, auch `m_bPauseNurNpc` nicht.
- Beim ersten Öffnen der Testwelt nachsehen, ob die Kartenfehler weg sind (V09).
- Doku danach: `docs/index.md` nennt die Seite Game Master noch leer, README und `workshop/TEXTE.md` sagen "no Game Master interface yet".
- Texte zweisprachig (deutsch, englisch) über eine Sprachtabelle.

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
