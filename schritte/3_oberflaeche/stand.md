# Schritt 3: Oberfläche

Phase: 2 Bauen
Nächster Schritt: bauen nach `plan.md`, Abschnitt 9, Punkt 1, danach Probe 1

- Stopp 1 Plan des Schritts: **freigegeben** 01.01.2027 (Nutzer: "Freigegeben")
- Stopp 2 Test: offen

**Inhalt:** drei Reiter in "Eigenschaften bearbeiten", medizinischer Überblick beim Überfahren, Ende der Verlangsamung (Mod-Plan, Abschnitte 3, 5 und 12).
**Fertig, wenn:** jede Einstellung aus 3.1 wirkt an NPC und Spieler, die fünf alten Werte sind aus dem Panel weg.

## Vorgaben des Nutzers vom 01.01.2027, nach dem ersten Plan

Eingearbeitet in Mod-Plan, `plan.md`, `CLAUDE.md` und Fehlerkatalog (mit dem Ja des Nutzers).

- Oberfläche zuerst als Entwurf: "Zeige mir fürs UI erst einen entwurf den ich bewerten kann. Erst danach die umsetzung". **Angenommen am 01.01.2027: "Passt so".** Das ist die Bewertung des Entwurfs, nicht Stopp 1.
- **Reiter statt Menüpunkt:** "unser menü kann weitere tabs im vorhandenen werden. dann brauchen wir keinen Verwuendungen menüpunkt und nemen eigenschaften bearbiten". Das Rechtsklickmenü bleibt damit ganz, wie es ist, und nichts wird ausgeblendet.
- Der Verlauf darf angezeigt werden, auch als Grafik: Blut, Puls, Blutdruck, O2, Atmung, Medikamente, CPR, Kochsalz der letzten 10 Minuten, ohne die Zeit in der Pause. "Kein medizinischer Verlauf" meint nur, dass erzeugte Patienten keine Vorgeschichte haben.
- Aus dem Panel beim Überfahren verschwinden Gesundheit, Blut, Resilienz, Gehirn und Vitaldaten. An ihre Stelle tritt der medizinische Überblick.
- **Weckabstand bleibt 5 m in alle Richtungen**, wie gebaut: "wir bleiben bei 5 in alle richtungen". Die Höhe von 1,5 m ist verworfen.
- Die Verlangsamung endet mit dem ersten Verband oder Tourniquet.
- **Vorlagen mit deutscher Sichtungskategorie und Farbe:** "können wir mit Deutschen texten und farbe arbeiten", Form: "[farbpunkt] SK I: (Verletzung)". T1 rot SK I, T2 gelb SK II, T3 grün SK III, T4 blau SK IV, Tote schwarz mit "Tot:". Was die gewählte Kategorie heißt, steht im Beschreibungstext. T1 bis T4 bleiben nur in Code und Vorlagennamen (`T1_Oberschenkel`). Anlass: T4 wurde für die leichte Klasse gehalten.

Vorschläge von Claude, mit dem Entwurf angenommen:

- Drei Reiter: Verwundung (Vorlage, tot, Pause, Abstand, Verlangsamung, Faktor), Wunden (17), Zustand (Pneumothorax, Spannung, Zunge, Erbrochenes, bewusstlos, Schmerz).
- Kein zweites Feld "Blut", die Vorlage stellt den vorhandenen Regler im Reiter Charakter.
- "Vollständig heilen" und "jetzt wecken" aus dem Mod-Plan 3.1 entfallen: Heilen steht im Rechtsklick, Pause "nein" weckt.
- Medizinischer Überblick in Anordnung A, neben dem Panel.

## Hinweise

- Entschieden (Nutzer 31.12.2026, "Keine weiteren Medizinischen attribute"): Die Mod bietet keine Regler für Blutungstempo, Erholung und Bewusstlosigkeit an.
- Entschieden (Nutzer 01.01.2027, "Überall sichtbar lassen"): Diese drei Regler und "eigene Medizinwerte" des Spiels bleiben sichtbar. Die Folgen kommen in die Grenzen (Mod-Plan, 3.2).
- Entschieden (Nutzer 01.01.2027, "Ja, wie jeder Spieler"): Die eigene Figur des Game Masters weckt auch, solange er die Ansicht offen hat (Mod-Plan, Abschnitt 4).
- MikesUI (`B3F91C6A4E275D08`) auf Frage des Nutzers angesehen, nur die Workshop-Seite: Bibliothek für Oberflächen per Code, für 1.8.0.13, ohne Doku. Empfehlung: selbst bauen.
- Beim ersten Öffnen der Testwelt nachsehen, ob die Kartenfehler weg sind (V09).
- Doku danach: `docs/index.md` nennt die Seite Game Master noch leer, README und `workshop/TEXTE.md` sagen "no Game Master interface yet".
- Im Spiel ist von diesem Schritt noch nichts geprüft.

## Nachgeschlagen für die Reiter (01.01.2027, nur gelesen)

- Ein Reiter ist eine Kategorie (`SCR_EditorAttributeCategory` mit Name, Symbol, `m_iPriority`; Charakter 90). Ab zwei Reitern zeigt nur der aktive seinen Namen, 250 breit, die anderen nur ihr Symbol (`AttributesDialog.layout`:8, `SCR_AttributesEditorUIComponent.c`:489). Jeder Reiter braucht also ein gutes Symbol.
- Es entfallen gegenüber `plan.md`: Kontextaktion, Modus, Filter in `GetVariables`, Fenstertitel, Ausblenden und das Risiko der zwei Anfragen in falscher Reihenfolge. Es bleiben Attribute, Anwenden nach `GetOnAttributesConfirm`, Rechteprüfung, Hinweis unter 45 s.
- `SCR_BloodEditorAttribute` (.c:8 und :42) zählt ab der Todesgrenze, in ACE 20 % Füllstand (`DamageManager_Character_Base.ct`:8): angezeigt = (Füllstand - 20) / 80. 75 % Füllstand sind dort 69 %. Kein Eingriff nötig: Das Spiel schreibt ihn vor unserem Anwenden, und nicht gesendete Felder liest der Server vor dem Heilen aus der Figur.
- Aus der Spielerliste öffnet "Eigenschaften bearbeiten" mit dem Stellvertreter `SCR_EditablePlayerDelegateComponent`. Der Regler Blut liefert dort nichts. Unsere Attribute holen die Figur aus `GetControlledEntity()` (:90), dann gibt es unsere Reiter auch dort; das Blut der Vorlage muss der Server dann selbst setzen.

- Farbpunkt in der Auswahlliste: Das zugeklappte Feld ist ein `RichTextWidget` (`WLib_ComboBox.layout`:126), dort geht Farbe im Text mit `<color rgba=...>`. Die Einträge der aufgeklappten Liste sind einfache `TextWidget` (`WLib_ComboBoxElement.layout`:50). Weg: ein eigenes Layout für die Einträge mit `RichTextWidget`, eingetragen in `m_sElementLayout` (`SCR_ComboBoxComponent.c`:13). `RichTextWidget` ist von `TextWidget` abgeleitet, `SCR_ButtonTextComponent` nimmt es also an. Ausweg: die Liste mit Symbolen des Spiels (`SCR_ComboBoxIconComponent`). Ob die Schrift einen Punkt hat oder er ein Bild sein muss, ist offen.

## Nachgeschlagen für den Überblick (01.01.2027, nur gelesen)

- Zeilen entfernen: `SCR_EntityTooltipDetailType.CreateDetailType(EEditableEntityType type, Widget parent, SCR_EditableEntityComponent entity, out bool showImage = true)` (`SCR_EntityTooltipEditorUIComponent.c`:253). Die fünf Einträge vor `super` aus `m_aDetails` nehmen, dazu den losen Trennstrich am Ende. Nur ablehnen reicht nicht, das Spiel aktualisiert auch abgelehnte.
- Das Panel des Spiels ist 276 breit und höchstens 720 hoch: Der Überblick passt nur daneben.
- Kurven: `CanvasWidget.SetDrawCommands` mit `LineDrawCommand`, Vorbilder `SCR_InputHelper.c`:149 und `SCR_WaypointLinesEditorUIComponent.c`:64. Eine Körpersilhouette hat das Spiel nicht, sie wird gezeichnet. Symbole für Verband, Tourniquet, Kochsalz und Morphin gibt es, für CPR und Puls keine gefunden.
- Blutstillung: `SCR_CharacterDamageManagerComponent.SetTourniquettedGroup(hitZoneGroup, true)` (:1268) und `SCR_ConsumableItemComponent.ApplyItemEffect` mit `SCR_ConsumableBandage`. Auch NPC-Sanitäter laufen dort durch.
- Medikamente: `ACE_Medical_MedicationComponent.GetMedications`, Wirkstärke über `ComputeConcentrations(..., false)`, nicht in der Pause. CPR: `IsCPRPerformed()`. Kochsalz: laufender `SCR_SalineDamageEffect`, höchstens einer je Figur. Blutdruck: `GetBloodPressures()` in kPa, erst der untere, dann der obere Wert.

## Verlauf

- 31.12.2026: angelegt, nichts gebaut.
- 01.01.2027: Plan geschrieben, Signaturen in den Skripten belegt, Mod-Plan berichtigt (Abschnitte 3, 4, 12, 15). Zwei Fragen vom Nutzer entschieden.
- 01.01.2027: Nutzer gibt nicht frei, sondern nennt die Vorgaben oben. `entwurf.html` gezeichnet.
- 01.01.2027: Nutzer will Reiter statt Menüpunkt und lässt den Abstand bei 5 m. Entwurf darauf umgestellt. Danach Vorlagen mit SK I bis IV und Farbpunkt.
- 01.01.2027: Entwurf angenommen. `plan.md` neu geschrieben: Reiter statt eigenem Fenster, jede Wunde eine eigene Klasse. Mod-Plan, `CLAUDE.md` und Fehlerkatalog nachgezogen.
- 01.01.2027: Stopp 1 freigegeben. Gebaut ist noch nichts.
