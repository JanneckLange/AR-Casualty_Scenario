# Schritt 2: Fälle

Phase: 1 Planen
Nächster Schritt: Skill `planen`

- Stopp 1 Plan des Schritts: offen
- Stopp 2 Test: offen

**Inhalt:** alle Vorlagen, nicht zu retten, Tote, KI und Haltung, wach halten, Wecken durch Abstand und Behandlung (Mod-Plan, Abschnitte 4, 7, 10 und 13).
**Fertig, wenn:** jede Zeile aus Abschnitt 7 einmal gemessen, Tabelle berichtigt.

## Hinweise

- Erwartete Zeiten: `node werkzeug/ev.mjs verlauf`. Bei Pneumothorax sind es Mittelwerte, ACE würfelt je Minute: mehrere Figuren je Fall.

- Im Messlauf von Schritt 1 nicht benutzt, also hier mitmessen: `Pausiere`, `SetzeZeitfaktor`, `IstPausiert`, `m_bVorherHeilen`, `m_fSchmerz`, `m_bSpannungspneumothorax`, `m_bErbrochenes`, echte Treffer und Verbände in der Pause, eine Wiederbelebung bei "Herzstillstand statt Tod".
- Ein zweites `Setze` setzt Pause, Tempo und "Herzstillstand statt Tod" auf die Werte des neuen Falls, auch wenn dort nichts angegeben ist (`docs/skript.md`).
- Heilt der Game Master eine Figur (`FullHeal`), muss unser Eintrag weg: sonst steht ihre Zeit weiter, oder das Einrechnen verlegt den Atemweg wieder. Neuer Eingriff, also in den Plan.
- Blut auf der Kleidung wird in der Pause immer mehr: `SCR_BloodOnClothesSystem` fragt nicht, ob die Blutung angehalten ist (im Skript gelesen, nicht gemessen).
- In der Pause laufen auch die Sperrzeit nach dem Erbrechen und das Abklingen von Medikamenten weiter (gelesen, nicht gemessen).

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
