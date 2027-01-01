# Plan Schritt 3: Oberfläche

Stand 01.01.2027, neu geschrieben nach den Vorgaben des Nutzers, freigegeben am 01.01.2027. Abweichungen beim Bauen stehen in Abschnitt 10. Wie es aussieht, zeigt `entwurf.html`, angenommen am 01.01.2027 ("Passt so").
Alle Signaturen stehen so in den Skripten von ACE Dev 1.5.44 (Core 1.5.45) und des Spiels 1.9.0.42. Im Spiel ist davon nichts erprobt, was unsicher ist, steht in Abschnitt 8.

Kürzel der Fundstellen: `AM` = `SCR_AttributesManagerEditorComponent.c`, `AT` = `SCR_BaseEditorAttribute.c`, `AU` = `SCR_BaseEditorAttributeUIComponent.c`, `TM` = `SCR_TooltipManagerEditorUIComponent.c`, `DM` = `SCR_CharacterDamageManagerComponent.c` des Spiels, `PC` = `SCR_PlayerController.c`, `SV` = unsere `EV_Schadensverwaltung.c`. Zeilen wie in `ev lies`.

## 1. Ziel

Der Game Master öffnet wie gewohnt "Eigenschaften bearbeiten" und findet neben "Charakter" drei weitere Reiter: Verwundung, Wunden, Zustand. Beim Überfahren einer Figur ersetzt ein medizinischer Überblick mit dem Verlauf der letzten 10 Minuten fünf Zeilen im Panel des Spiels.
Dazu eine Änderung am Kern: Die Verlangsamung endet mit der ersten Blutstillung.

**Fertig, wenn:** jede Einstellung aus 3.1 wirkt an NPC und Spieler, die fünf alten Werte sind aus dem Panel weg.

**Nicht in diesem Schritt:** Marker, Massenlage, Szenario-Aktionen (Schritt 4); echte Clients und Dedicated Server (Schritt 5); die Reiter an einer ganzen Gruppe statt an ihren Figuren.

## 2. Was sich am Verhalten entscheidet

| Punkt | Festlegung | Warum |
|---|---|---|
| Rechtsklickmenü | unverändert, kein eigener Eintrag, nichts ausgeblendet | Nutzer, 01.01.2027 |
| Reiter beim Öffnen | das Fenster beginnt wie bisher mit "Charakter", unsere Reiter folgen direkt dahinter | wie im Entwurf, und das Fenster verhält sich für alles andere wie gewohnt |
| Blut | nur der Regler des Spiels im Reiter Charakter. Er zeigt direkt den Füllstand, 75 sind 75 % (gemessen in Probe 1). Der Überblick zählt genauso | zwei Felder für denselben Wert widersprechen sich |
| Vorlagen in der Liste | Farbpunkt, Kategorie, Verletzung: "SK I: Oberschenkel, starke Blutung". Rot SK I, gelb SK II, grün SK III, blau SK IV, schwarz "Tot:". Im englischen Spiel T1 bis T4 statt SK I bis IV | Nutzer, 01.01.2027: "[farbpunkt] SK I: (Verletzung)". SK gibt es nur auf Deutsch |
| Vorlage gewählt | füllt alle Felder aus, auch Blut. Gesetzt wird genau, was danach im Fenster steht, vorher wird geheilt | sonst gölte beim Zurückstellen eines Felds heimlich wieder der Wert der Vorlage |
| Zurück auf "keine" | alle Felder wieder wie beim Öffnen | nichts bleibt versteckt stehen |
| Vorlage an Spielerfiguren | Pause bleibt auf "nein". Bei gemischter Auswahl pausieren nur die NPC. Wer die Pause danach von Hand einschaltet, pausiert auch Spieler | Mod-Plan 3.1 |
| Nur Pause, Abstand oder Verlangsamung geändert | kein neuer Fall, nur `EV_Pausiere`, `EV_Wecke`, `EV_SetzeZeitfaktorWach` | `EV_Setze` rechnet neu ein und hält dafür alles an |
| Nur ein medizinisches Feld geändert | Pause, Abstand und Tempo der Figur bleiben, wie sie sind | sonst weckt eine Änderung am Schmerz |
| Fall ohne Pause | `m_fEinrechnenS` 5 statt 60 | so lange fällt die Figur um. 60 s Stillstand passen nur zum Auffinden |
| Bewusstlos | nur einschalten. Ist die Figur schon bewusstlos, steht das Feld auf "Ja" und ist grau | aufwachen lässt sie nur ACE (Grundsatz 6) |
| Heilen, Wecken | kein eigenes Feld. Heilen steht im Rechtsklick, Pause "nein" weckt | Entwurf |
| Überblick | neben dem vorhandenen Panel (Anordnung A), bei jeder Figur. Ohne Wunde und mit normalen Werten die kurze Fassung, Schmerz und ein laufender Verlauf ändern daran nichts. Er zeigt die Figur unter der Maus, auch wenn das vorhandene Panel ihre Gruppe zeigt | in das vorhandene Panel passt er nicht, und die fünf Zeilen fehlen sonst ersatzlos |
| Wunden im Überblick | gezeichnete Figur, gefärbt je Region, für die es einen Verband gibt: schwerste Wunde, dazu Tropfen für die Blutung der ganzen Region. Abgebunden: weißer Streifen quer über Oberarm oder Oberschenkel, keine Tropfen. Keine Liste. Angenommen mit dem Entwurf | Nutzer, 01.01.2027. Die Schwellen des Spiels für leicht, mittel und stark gelten ohnehin je Region |
| Kochsalz, Larynxtubus, Sauerstoffmaske | an der Figur gezeichnet, solange sie angelegt sind, dazu als Text in der Befundzeile. Eine Legende gibt es nach der Wahl von Variante B nicht mehr. Brustpflaster und Nadel merkt sich ACE nicht als Zustand, sie erscheinen nicht. Angenommen mit dem Entwurf | Nutzer, 01.01.2027 |
| Tote im Überblick | dieselbe Ansicht wie bei Lebenden: Status "tot", alle Namen und Werte, Verlauf bis zum Tod. Puls, Blutdruck, SpO2 und Atmung setzt ACE beim Tod selbst auf 0. **Keine Todesursache und kein Ablauf des Geschehenen.** Die Liste der Behandlungen steht wie bei Lebenden da, ohne Wirkstufe | Nutzer, 01.01.2027: "Mir reicht, wenn der verlauf ordentlich dargestellt wird und der status "tot"" |
| Aufteilung des Überblicks | Variante B: Befunde oben über die ganze Breite, keine Legende unter der Figur, die fünf Kurven je 39 hoch, damit sie mit der Figur enden. Angenommen mit dem Entwurf (Nutzer, 01.01.2027: "Ja, so bauen"), im Spiel angesehen (Nutzer: "Ja, alles passt") | Nutzer, 01.01.2027: "Ich möchte B, nutze den freien platz durch höhere grafen", "erst noch mal im entwurf zeigen" |
| Behandlungen im Überblick | Liste unter Figur und Kurven statt Bahnen, zwei Spalten über die ganze Breite, höchstens 16 Einträge: Zeit, was, wo. Verband und Tourniquet mit Körperregion, Medikamente mit Wirkstufe und Prozent, Riechsalz nur mit Namen. Das Neueste oben links, erst die linke Spalte abwärts, dann die rechte. Beide Spalten sind gleich lang, bei ungerader Zahl hat die linke einen mehr (Nutzer, 01.01.2027: "Fülle den verlauf gelichmäßig, 2 einträge. 1l + 1r, 3 einträge: 2l + 1r, volle höhe des ui also erst ab 15 einträgen"). Angenommen mit dem Entwurf (Nutzer, 01.01.2027: "Ja, so bauen"), im Spiel angesehen (Nutzer: "Ja, alles passt") | Nutzer, 01.01.2027: "Medication und bandage (ort) in den verlauf (wenn daten von ace vorhanden), keinen graphen", "Können wir den verlauf auf zwei spalten und 16 einträge strecken?" |
| Mehr als 16 Behandlungen | zuerst fällt Riechsalz weg, dann Verbände, dann Medikamente, die nicht mehr wirken, jeweils das Älteste. Reicht das nicht, das Älteste überhaupt. Darüber steht "n weitere nicht gezeigt". Angenommen mit dem Entwurf (Nutzer, 01.01.2027: "Ja, so bauen"), im Spiel angesehen (Nutzer: "Ja, alles passt") | Nutzer, 01.01.2027: "Wenn die 16 übersteigen, dann erst riechsalz, bandagen und nicht mehr wirkende Medikamente raus nehmen." |
| Wirkstufen | im Vergleich zum Höhepunkt derselben Gabe: steigt an, Höhepunkt (ab 90 %), lässt nach (ab 25 %), klingt aus (ab 10 %), wirkt nicht mehr. Jede Gabe für sich, bei Toten keine Stufe. Angenommen mit dem Entwurf (Nutzer, 01.01.2027: "Ja, so bauen"), im Spiel angesehen (Nutzer: "Ja, alles passt") | Nutzer, 01.01.2027: "Medikament genauerer status (steigt an, höhepunkt, etc)". Die Grenzen sind ein Vorschlag von Claude |
| Kochsalz im Überblick | blaue Fläche in der Blutkurve, solange der Beutel läuft, keine eigene Bahn. CPR behält ihre Bahn. Angenommen mit dem Entwurf (Nutzer, 01.01.2027: "Ja, so bauen"), im Spiel angesehen (Nutzer: "Ja, alles passt") | Nutzer, 01.01.2027: "Saline mit in den blood graphen integieren" |
| Große oder kurze Ansicht | die große auch ohne Wunde, solange ein Medikament noch wirkt (ab 10 % vom Höhepunkt). Angenommen mit dem Entwurf (Nutzer, 01.01.2027: "Ja, so bauen"), im Spiel angesehen (Nutzer: "Ja, alles passt") | Nutzer, 01.01.2027: "aktives medikament sollte umfangreichere übersicht haben" |
| Kategorie im Überblick | steht dort nicht | wer sichtet, erkennt sie am Befund (Mod-Plan, Abschnitt 2, Punkt 9) |
| Was der Verlauf aufzeichnet | alle 5 s Blut, Puls, beide Blutdrücke, SpO2, Atmung und ob Kochsalz und CPR laufen. Dazu jede Behandlung mit ihrem Zeitpunkt. In echter Zeit, in der Pause nichts | Nutzer, 01.01.2027 |
| Wer aufgezeichnet wird | Verwundete der Mod ab dem Wecken, alle anderen ab der ersten Blutung oder Behandlung. Nach dem Heilen gelöscht, bei Toten bleibt er stehen | Gesunde brauchen keinen Verlauf, und 200 NPC kosten sonst Rechenzeit für nichts |
| Ende der Verlangsamung | erster Verband oder erstes Tourniquet, von Spieler oder NPC. Der Game Master kann sie neu einschalten | Nutzer, 01.01.2027 |
| Weckabstand | bleibt 5 m in alle Richtungen, nichts zu bauen | Nutzer, 01.01.2027 |
| Vier Regler des Spiels (eigene Medizinwerte, Blutungstempo, Erholung, Bewusstlosigkeit) | bleiben überall sichtbar | Nutzer, 01.01.2027: "Überall sichtbar lassen" |
| Freigegebener Verwundeter | legt sich wieder hin, KI aus | Mod-Plan, Abschnitt 12 |

## 3. Dateien

| Datei | Klasse | Aufgabe |
|---|---|---|
| `mod/Scripts/Game/EV/Editor/EV_Fenster.c` | modded `SCR_AttributesManagerEditorComponent` | sammeln je Figur, am Server anwenden, Rechteprüfung, Abfragen für den Überblick |
| `.../Editor/EV_Fensterwerte.c` | `EV_Fensterwerte` | übersetzt zwischen Figur, Vorlage und den Zahlen im Fenster, auf die Schritte der Felder gerundet |
| `.../Editor/EV_Fensterauftrag.c` | `EV_Fensterauftrag` | die geänderten Felder **einer** Figur und daraus die Aufrufe an den Kern |
| `.../Editor/EV_Attribute.c` | `EV_BasisAttribut`, 12 einzelne Felder, `EV_WundenAttribut` mit 17 kleinen Ableitungen | lesen, sammeln, Abhängigkeiten der Felder |
| `.../Editor/EV_Hinweise.c` | `EV_FruehHinweis`, `EV_KategorieHinweis` | Hinweis unter 45 s; Bedeutung der gewählten Kategorie |
| `.../Editor/EV_PanelZeilen.c` | modded `SCR_EntityTooltipDetailType` | nimmt die fünf Zeilen bei Figuren heraus |
| `.../Editor/EV_Ueberblick.c` | modded `SCR_TooltipManagerEditorUIComponent`, `EV_Ueberblick` | zweites Widget neben dem Panel, Anfrage, Aufbau |
| `.../Editor/EV_Zeichner.c` | `EV_Zeichner` | Kurven, Balken und Körperbild auf einem `CanvasWidget` |
| `.../Editor/EV_Lage.c` | `EV_Lage` | Zustand und Verlauf packen, auspacken, in Text umsetzen |
| `.../Kern/EV_Verlauf.c` | `EV_Stand`, `EV_Verlauf` | 121 Stände und die letzten 16 Behandlungen einer Figur, nur am Server |
| `.../Kern/EV_Massnahme.c` | `EV_Massnahme` | eine Behandlung: Art, Region, Zeitpunkt, Wirkstufe |
| `.../Kern/EV_Log.c` | `EV_Log` | alles, was die Mod ins Log schreibt: Name davor, derselbe Satz einmal je Welt. Die Warnung vor frühem Tod nennt die Zeit in Stufen von 5 s, das sind höchstens neun Zeilen |
| `.../Kern/EV_Abschaetzung.c` | `EV_Abschaetzung` | Sekunden bis zum Blutungstod, bisher in `EV_WarneVorFruehemTod`. Log und Fenster rechnen dann gleich |
| `.../Kern/EV_VerwundeteSystem.c` | vorhanden | Takt für den Verlauf. Läuft dann auch, solange aufgezeichnet wird, nicht nur bei Pausierten |
| `.../Ace/EV_Behandlung.c` | vorhanden | Verband beendet die Verlangsamung; Verband und Riechsalz für den Verlauf merken |
| `.../Ace/EV_Schadensverwaltung.c` | vorhanden | Tourniquet beendet die Verlangsamung, Beginn und Ende des Verlaufs, Abfragen für Fenster und Überblick, `EV_LegeHin(bool erzwungen = false)`. Korrektur: Macht die Mission Spieler unsterblich, nimmt `EV_SetzeTot` die Ausnahme vom Aufräumen zurück |
| `.../Spiel/EV_Uebernahme.c` | modded `SCR_PlayerController` | nach dem Freigeben hinlegen |
| `.../Ace/EV_AceSchutz.c` | modded `SCR_BleedingScreenEffect` | fängt den Absturz in ACE beim Übernehmen eines Blutenden ab (V11), bis zur Handprobe nur in der Testwelt |
| `mod/Configs/Editor/AttributeLists/Edit.conf` mit `.meta` `{F3D6C6D25642352C}` | - | unsere 29 Einträge, Vorlage zuerst |
| `mod/Configs/EV/Editor/` | - | drei Kategorien mit Name, Symbol und `m_iPriority` 89, 88, 87 (Charakter hat 90, sortiert wird absteigend, `EditorAttributesDialogUI.c`:40) |
| `mod/Configs/EV/Vorlagen.conf` | - | Titel werden Schlüssel (`#EV-Vorlage_T1_Oberschenkel`) ohne Kategorie, die kommt aus `m_eKlasse`. Eigene Vorlagen dürfen weiter Klartext haben |
| `mod/UI/layouts/EV/` | - | `EV_Vorlagenwahl.layout` und `EV_Vorlageneintrag.layout` (Auswahlliste mit Farbe), je `.meta` |
| `mod/Language/EV_localization.st`, `.en_us.conf`, `.de_de.conf`, je `.meta`; `mod/addon.gproj` | - | rund 80 Texte, angemeldet für 13 Sprachen, 11 davon auf Englisch |
| `mod-test/Scripts/Game/EV_Test/EV_Messlauf3.c`, `EV_Messlauf3Voll.c`, `EV_Mess.c`, `EV_Pruefzugang.c` | `EV_Messlauf3` (Handlauf und Probe 1), `EV_Messlauf3Voll` (ganze Messliste), Log der Testwelt, Zugänge zu Panel, Überblick und Reitern | Messliste aus Abschnitt 6 |
| `werkzeug/test/werkzeug.test.mjs` | - | jeder benutzte `#EV-`-Schlüssel hat deutschen und englischen Text, beide Listen sind gleich lang |

Die `.meta` mit der Kennung des Originals ist derselbe Weg wie bei `ChimeraSystemsConfig.conf` (gemessen in Schritt 2).

## 4. Eingriffe

Wo nichts anderes steht, läuft ohne Eintrag an der Figur nur `super`.

| Fremde Klasse, Methode | Fundstelle | Was sich ändert | Ohne Eintrag an der Figur |
|---|---|---|---|
| `SCR_AttributesManagerEditorComponent`: `ScriptInvoker GetOnAttributesConfirm()` | `AM`:879, ausgelöst am Server `AM`:406, am Client `AM`:370 | Server: gesammelte Aufträge anwenden, dann leeren, nur wenn `GetManager().IsLimited()` falsch ist. Im Spiel ohne Server kommt das Ereignis zweimal, das zweite findet nichts mehr. Angemeldet wird beim ersten Auftrag | keine Aufträge, nichts passiert |
| dieselbe: neu `EV_RpcFrageLage(int figur, int bekannt)` zum Server; `EV_RpcLage(int figur, array<int> lage, array<int> staende)` zum Besitzer | Vorbild `StartEditingServer` `AM`:170, `StartEditingOwner` `AM`:214 | jede Sekunde eine Anfrage mit der Zahl der schon bekannten Stände. Die Antwort bringt die Lage und nur die neuen Stände, beim ersten Mal also den ganzen Verlauf. Antwort nur, wenn `IsLimited()` falsch ist | kurze Fassung für Unverletzte |
| `SCR_BaseEditorAttribute`: `SCR_BaseEditorAttributeVar ReadVariable(Managed item, SCR_AttributesManagerEditorComponent manager)`, `void WriteVariable(Managed item, SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, int playerID)`, `void UpdateInterlinkedVariables(SCR_BaseEditorAttributeVar var, SCR_AttributesManagerEditorComponent manager, bool isInit = false)`, `int GetEntries(notnull array<ref SCR_BaseEditorAttributeEntry> outEntries)`, `bool IsSerializable()` | `AT`:429, :439, :451, :458, :111 | nur in unseren abgeleiteten Klassen. Lesen und Schreiben am Server, Abhängigkeiten und Einträge am Client. `IsSerializable` falsch, sonst landen sie in gespeicherten Sitzungen | unsere Felder zeigen die vorgefundenen Werte |
| `SCR_BloodEditorAttribute` | `.c`:8 und :42 | **kein Eingriff.** Die Vorlage stellt den Regler über `SetAttributeVariable` (`AM`:634), mit dem alten Vektor und neuem `[0]`, denn `[1]` und `[2]` braucht das Spiel | - |
| `SCR_EntityTooltipDetailType`: `bool CreateDetailType(EEditableEntityType type, Widget parent, SCR_EditableEntityComponent entity, out bool showImage = true)` | `SCR_EntityTooltipEditorUIComponent.c`:253, Liste `m_aDetails` :232, Client | bei `CHARACTER` einmalig vor `super` fünf Einträge aus `m_aDetails` nehmen: `ACE_Medical_HealthTooltipDetail`, `SCR_BloodTooltipDetail`, `ACE_Medical_ResilienceTooltipDetail`, `ACE_Medical_BrainTooltipDetail`, `ACE_Medical_VitalSignsTooltipDetail`. Danach `SCR_IdentityDividerTooltipDetail` am Listenende. Nur ablehnen reicht nicht, das Spiel aktualisiert auch abgelehnte | gilt für **alle** Figuren, so gewollt. Fahrzeuge haben einen eigenen Typ und bleiben |
| `SCR_TooltipManagerEditorUIComponent`: `protected void ShowEntityTooltip(SCR_EditableEntityComponent entity)`, `void ResetInfo(SCR_UIInfo info = null)`, `protected void OnMenuUpdate(float tDelta)` | `TM`:144, :98, :216, Client | Figur unter der Maus merken, eigenes Widget in `m_TooltipArea.GetAreaWidget()`, mit dem ersten Panel entfernen | kurze Fassung |
| `SCR_CharacterDamageManagerComponent`: `void SetTourniquettedGroup(ECharacterHitZoneGroup hitZoneGroup, bool setTourniquetted)` | `DM`:1268, von ACE überschrieben, Server | bei `true` Verlangsamung beenden, für den Verlauf merken. Fängt auch Tourniquets, die über das Inventar angelegt werden | gemerkt nur bei laufender Aufzeichnung |
| dieselbe: `override void OnDamageEffectAdded(notnull SCR_DamageEffect dmgEffect)`, `override void FullHeal(bool ignoreHealingDOT = true)`, `override void ACE_Medical_OnKilled()` | `SV`:512, :591, :600, schon von uns gemodded | Verlauf bei der ersten Blutung beginnen, beim Heilen löschen, beim Tod anhalten | bei blutenden Figuren nur die Aufzeichnung |
| `SCR_ConsumableItemComponent`: `void ApplyItemEffect(IEntity target, IEntity user, ItemUseParameters animParams, IEntity item, bool deleteItem = true)` | `.c`:32, schon von uns gemodded | bei `SCR_ConsumableBandage` erst Verlangsamung beenden, dann wecken; für den Verlauf merken | gemerkt nur bei laufender Aufzeichnung |
| `ACE_Medical_MedicationComponent`: `void AddMedication(ACE_Medical_Dose dose)` | ACE Circulation, `.c`:24, Server | Art für den Verlauf merken. CPR und Kochsalz liest jeder Stand selbst ab, dafür gibt es keinen Eingriff mehr | gemerkt nur bei laufender Aufzeichnung |
| `SCR_PlayerController`: `void SetPossessedEntity(IEntity entity)` | `PC`:328, Server | vorher `GetControlledEntity()` merken, `super`, danach bei einem Verwundeten `EV_LegeHin(true)`. Beim Freigeben schaltet das Spiel die KI ein (`PC`:392) | nichts |
| `SCR_BleedingScreenEffect`: `override void DisplayControlledEntityChanged(IEntity from, IEntity to)` | ACE Circulation, `.c`:10, im Spiel `.c`:46, Client | **nachträglich, Nutzer 01.01.2027: "ACE Bug in der mod absichern".** `m_pACE_Medical_VitalsComponent` vor `super` setzen statt danach. Ohne das `NULL pointer`, wenn jemand ohne vorherige Figur einen Blutenden übernimmt (V11) | gilt für jede Figur: derselbe Wert, nur einen Aufruf früher |

**Spielerliste:** Dort öffnet "Eigenschaften bearbeiten" nicht mit der Figur, sondern mit dem Stellvertreter `SCR_EditablePlayerDelegateComponent`. Unsere Felder holen die Figur aus `SCR_EditableEntityComponent GetControlledEntity()` (`.c`:90). Der Regler Blut fehlt dort, das Blut einer Vorlage kommt dann aus der Vorlage selbst.

**GameMasterEnhanced** ersetzt `ConfirmEditing()` ohne `super`, ruft aber dieselben Aufrufe und Ereignisse. Wir hängen nichts an `ConfirmEditing`.

**Gegenüber dem ersten Plan entfallen** Kontextaktion, zweites Öffnen mit eigenem Modus, Filter in `GetVariables`, Fenstertitel und Ausblenden.

## 5. Felder

Alle leiten von `EV_BasisAttribut : SCR_BaseValueListEditorAttribute` ab, denn nur diese Klasse bringt die Grenzen der Regler aus `Edit.conf` mit. Jede Wunde hat ihre eigene kleine Klasse: Das Spiel lässt gleiche Klassen an Figuren nur mit Vorbehalt zu (Kommentar `AT`:102), und `SetAttributeVariable` findet je Klasse nur die erste.

| Reiter | Feld | Bedienelement | Gelesen aus |
|---|---|---|---|
| Verwundung | Vorlage: keine oder eine aus `EV_VorlagenListe` | Auswahlliste, abgeleitet von `{2ECAE6EA5F6855C9}` | immer "keine" |
| Verwundung | Tot | Spinbox `{C3A25A51777A99BD}` nein, ja | nein |
| Verwundung | Pause: nein, bis ein Spieler näher kommt, bis von Hand geweckt | Spinbox | Eintrag an der Figur |
| Verwundung | Abstand 1 bis 50 m | Regler `{680E4985E42137FB}`, eingerückt, grau ohne die zweite Pause | wie eingestellt, sonst 5 |
| Verwundung | Verlangsamung, Faktor 2 bis 50 | Spinbox; Regler eingerückt, grau wenn aus | Tempo nach dem Wecken, sonst Faktor 10 |
| Wunden | 17 Körperteile, je keine, leicht, mittel, schwer | Spinbox; `[1]` trägt die Blutungsrate der Zone vom Server | Zone über 90 % keine, über 70 % leicht, über 45 % mittel, sonst schwer |
| Zustand | Pneumothorax 0 bis 85 %, Spannungspneumothorax | Regler; Spinbox eingerückt | `GetPneumothoraxScale()`, `HasTensionPneumothorax()` |
| Zustand | Zunge verlegt, Erbrochenes | Spinbox | `IsAirwayObstructed()`, `IsAirwayOccluded()`; beim Einrechnen der gemerkte Wunsch |
| Zustand | Bewusstlos, Schmerz 0 bis 100 % | Spinbox, Regler | `GetLifeState()`, Schmerzzone |

- **Nur Geändertes:** Das Spiel vergleicht beim Schließen jeden Wert mit dem Stand beim Öffnen (`AM`:333 bis :342). Gelesene Werte müssen deshalb auf die Schritte des Reglers gerundet sein, sonst gelten sie schon als geändert.
- **Ablauf am Server:** `WriteVariable` sammelt nur. Nach dem letzten Feld steht das Blut schon in der Figur, denn den Regler schreibt das Spiel vorher (`AM`:389 bis :406). Ist eine Vorlage gewählt, kommen alle Felder an (sie tragen eine Marke in `[2]`), das Blut liest der Auftrag aus der Figur, heilt und setzt dann alles. Zeigt der Blut-Regler genau den gerundeten Wert der Vorlage, gilt deren genauer Wert.
- **Nicht angezeigte Reiter:** Die Werte liegen am Feld, nicht an der Anzeige. Ein Reiter wird beim Wechsel aus ihnen neu aufgebaut (`SCR_AttributesEditorUIComponent.c`:237 bis :269), eine Vorlage füllt also auch Reiter, die noch nie offen waren.
- **Mehrere Figuren mit verschiedenen Werten:** Das Spiel zeigt das Feld grau mit eigenem Haken und schreibt es nur, wenn der gesetzt ist. Beim ersten Anzeigen stellt es solche Felder auf den Standard zurück, außer `GetInitCalled()` ist wahr (`AU`:188 bis :196). Die Vorlage setzt deshalb bei jedem Feld `SetInitCalled(true)` und `SetIsOverridingValues(true)`. Eingerückt wird ein solches Feld nicht, sonst legt das Spiel seinen Standard nicht ab und sendet ihn.
- **Zusammengehörige Felder:** Wird Spannung oder Pneumothorax allein geändert, kommt der andere Wert aus der Figur. Ebenso Zunge und Erbrochenes. Spannung ohne Pneumothorax setzt ihn im Fenster auf 22 %.
- **Farbe in der Liste:** Zugeklappt zeigt das Spiel den Text in einem `RichTextWidget` (`WLib_ComboBox.layout`:126), die Einträge der offenen Liste in einem einfachen `TextWidget`. Ein eigenes Eintragslayout mit `RichTextWidget` wird in `m_sElementLayout` eingetragen (`SCR_ComboBoxComponent.c`:13). Farbe kommt mit `<color rgba=...>`.
- **Hinweise:** abgeleitet von `SCR_BaseAttributeDynamicDescription` mit `bool IsValid(notnull SCR_BaseEditorAttribute attribute, notnull SCR_BaseEditorAttributeUIComponent attributeUi)` und `GetDescriptionData(...)` (`.c`:26, :40). Sie erscheinen im Beschreibungsfeld, sobald ein Feld geändert oder berührt wird (`AU`:289 bis :372).
  - Unter 45 s an Vorlage, Wunden, Pneumothorax, Spannung und Verlangsamung: "Stirbt ohne Hilfe voraussichtlich nach rund 22 s." Die 45 s stehen nicht dabei (Nutzer, 01.01.2027, Handprobe) Gerechnet wie im Log: Blut bis 27 %, mit Spannung bis 40 %, geteilt durch die Blutung, mal Verlangsamung. Verbundene und abgebundene Wunden zählen nicht, solange sie niemand ändert. Die Rate schickt der Server mit, denn ACE setzt die 1,15 nur dort. Er verhindert nichts.
  - Sonst an der Vorlage die Bedeutung: "SK I, rot: sofort behandeln. Stirbt bald, ist mit schneller Hilfe aber zu retten."

**Überblick:** Aufbau nach `entwurf.html`, Variante B. Ein Stand sind zwei ganze Zahlen (Blut, Puls, zwei Drücke, SpO2, Atmung, Kochsalz, CPR), der ganze Verlauf also 242 Zahlen. `GetBloodPressures()` liefert kPa, erst den unteren, dann den oberen Wert; angezeigt wird mmHg. Wirkstärke der Medikamente aus ihrem Alter im Verlauf und den Raten von ACE (Abschnitt 10). Kurven mit `CanvasWidget.SetDrawCommands` und `LineDrawCommand` (Vorbild `SCR_WaypointLinesEditorUIComponent.c`:64), die Liste der Befehle muss gehalten werden.

## 6. Messliste

Alle Zeilen laufen im Spielmodus der Workbench. Der Messlauf bedient das Fenster selbst: `StartEditing(figuren)`, Werte an den Feldern setzen, `ConfirmEditing()`. So läuft die ganze Kette des Spiels, nur ohne Maus. Zeiten zählen ab dem Ende des Einrechnens, bei pausierten ab dem Wecken. Blut in der Messliste ist der Füllstand, der Regler steht dabei. Erwartete Werte: `ev verlauf`, `.wz/schritt3_erwartung.mjs`, `.wz/schritt3_erwartung2.mjs`, sonst Skript.

### 6.1 Kontrollen

| Figur | Aufbau | Erwartet |
|---|---|---|
| K1 | NPC ohne unsere Werte, Fenster auf und unverändert geschlossen | kein Eintrag, kein Wert ändert sich in 3 min, KI bleibt an |
| K2 | Fenster an NPC, Fahrzeug, Gruppe und den Szenario-Eigenschaften | am NPC alle Felder wie ohne Mod und dahinter unsere drei Reiter mit 29 Feldern; sonst kein Feld von uns |
| K3 | `T1_Oberschenkel` per Skript gesetzt und geweckt, ohne Fenster | tot nach 1:22 ± 5 s, wie in Schritt 2 |
| K4 | NPC ohne Mod-Werte, übernommen und freigegeben | KI danach an |

### 6.2 Fenster am NPC

| Figur | Aufbau | Erwartet |
|---|---|---|
| F1 | Vorlage `T1_Oberschenkel`, später Pause auf "nein" | pausiert bis 5 m; Puls 80 ± 1, 9,33 ± 0,1 kPa, SpO2 97,1 ± 0,5 %; tot nach 1:22 ± 5 s |
| F2a bis l | jede der 12 Vorlagen | Zonen, Blut, Pneumothorax, Atemweg, Bewusstsein wie in `Vorlagen.conf`. `Tot` ist sofort tot |
| F3 | Figur mit Wunde am linken Oberarm und Blut 100 %, Vorlage `T1_Oberschenkel`, danach Regler Blut zurück auf 100 | Blut 100 %, nicht 75 %; Oberarm heil |
| F4 | Vorlage gewählt, zurück auf "keine", geschlossen | nichts geändert, kein Eintrag |
| F5 | 17 Zonen reihum leicht, mittel, schwer, Pause von Hand | jede Zone 0,8, 0,6 oder 0,3, auch rechts und an den Füßen |
| F6 | bei F5 nur der linke Unterarm auf "keine" | diese Zone heil, ihre Blutung weg, die anderen 16, das Blut und die Pause unverändert |
| F7 | nur Regler Blut auf 50, einmal an einem Gesunden, einmal an einem Pausierten | 50 %; beim Gesunden kein Eintrag, beim anderen bleibt die Pause |
| F8 | nur Pneumothorax 30 %, danach nur Spannung | 30 % ohne, dann derselbe Wert mit Spannung. Abgelesen während des Einrechnens: Danach lässt ACE ihn zufällig wachsen |
| F9 | nur Zunge, danach nur Erbrochenes | nach 5 s verlegt, danach beides |
| F10 | nur bewusstlos | bewusstlos, Feld beim nächsten Öffnen "Ja" und grau |
| F11 | nur Schmerz 50 % | Stärke 0,75, Puls 117,5 ± 1 |
| F12 | nur Pause bis von Hand, an einem laufenden `T1_Oberschenkel` bei 0:30 | Blut bleibt 2 min bei 56,1 ± 1 %, kein Einrechnen |
| F13 | Abstand 10 m, die noch gesunde Spielerfigur steht auf 12 m, dann auf 9 m (vor P1, Verwundete wecken niemanden) | Pause, dann geweckt nach höchstens 0,5 s |
| F14 | `T1_Oberschenkel` ohne Pause, Verlangsamung an (10) | Blut nach 3 min 64,0 ± 1 % |
| F15 | dasselbe mit Faktor 2 und 50 | nach 1 min 56,4 ± 1 % und 74,3 ± 0,5 % |
| F16 | laufende Infusion bei 60 % Blut, geändert wird nur der Schmerz | die Infusion läuft nach 5 s weiter, am Ende 85 ± 1 % |
| F17 | drei NPC mit verschiedenen Wunden, geändert wird nur Regler Blut auf 50 | alle drei 50 %, ihre Wunden bleiben |
| F18 | drei NPC mit verschiedenen Wunden, Vorlage `T2_BeinArm`, danach jeder Reiter einmal geöffnet | alle drei gleich, wie in `Vorlagen.conf` |
| F19 | Hinweis: Hals schwer bei Regler 100; Oberschenkel schwer bei Regler 38; `T1_Huefte`; Hals schwer mit Verlangsamung; alle 12 Vorlagen | 22 s, 18 s (je ± 1), kein Hinweis, kein Hinweis, bei keiner Vorlage |
| F20 | Editor eingeschränkt (`SCR_DebugMenuID.DEBUGUI_EDITOR_FORCE_LIMITED`), Fenster und Überblick angefordert | nichts von uns gesetzt, keine Antwort |
| M1, M4 | drei verschiedene Verwundete, dann einer mit krummen Werten: jeden Reiter öffnen, nichts ändern, bestätigen | nichts geändert |
| M2 | drei NPC mit verschiedenen Wunden, nur der linke Arm angehakt und auf schwer, dazwischen der Reiter gewechselt | der Arm ist bei allen schwer, die übrigen Wunden bleiben |
| M3 | Vorlage gewählt, dann der Knopf zum Zurücksetzen | nichts geändert |
| M3b | drei verschiedene Verwundete, Vorlage gewählt, dann wieder "keine" | mit Vorlage Haken gesetzt und Felder bedienbar, danach Haken weg, nichts geändert |

### 6.3 Spielerfigur

Ein übernommener NPC zählt für ACE als NPC (`ACE_EntityUtils.c`:6). Der Messlauf macht deshalb mit `SetInitialMainEntity(notnull IEntity entity)` (`PC`:424) eine Figur zur echten Spielerfigur und prüft das zuerst mit `ACE_EntityUtils.IsPlayer`. Es geht immer nur eine, die Zeilen laufen nacheinander.

| Figur | Aufbau | Erwartet |
|---|---|---|
| P1 | Vorlage `T1_Oberschenkel` über den Stellvertreter aus der Spielerliste | Blut 75 %, keine Pause. Herzstillstand nach 1:22 ± 5 s, nicht tot; tot nach 2:02 ± 10 s |
| P2 | dieselbe Vorlage an der Figur, Pause von Hand auf "bis von Hand geweckt" | 2 min keine Änderung, nach dem Wecken Herzstillstand nach 1:22 ± 5 s |
| P3 | P2 im Herzstillstand über "Heilen" im Rechtsklick geheilt | gesund, kein Eintrag |
| P4 | je Feld einmal: eine Wunde, Blut, Pneumothorax mit Spannung, Atemweg, bewusstlos, Schmerz, Verlangsamung | wie am NPC |
| P5 | tot | tot, Leiche bleibt liegen |
| P6 | NPC und Spieler zusammen, Vorlage `T2_BeinArm` | NPC pausiert, Spieler nicht |
| P7 | Schaden abgeschaltet (`EnableDamageHandling(false)`), Regler Blut 50 und eine Wunde | offen, wird nur festgehalten. Der Regler des Spiels tut dann nichts |

### 6.4 Übernahme

| Figur | Aufbau | Erwartet |
|---|---|---|
| U1 | pausierter wacher Verwundeter, 20 s übernommen, freigegeben | Werte stehen die ganze Zeit. 2 s nach dem Freigeben KI aus, liegt, weiter in der Pause |
| U2 | dasselbe bewusstlos | KI aus, Pause läuft weiter |
| U3 | U1, wenn der Game Master keine eigene Figur hat | wie U1. Das Spiel warnt dort selbst, dass es die Steuerung nicht abgeben kann (`PC`:405) |
| U4 | laufender Verwundeter, im Stehen freigegeben | legt sich nach höchstens 2 s hin |

### 6.5 Alte Einträge, Verlangsamung, Verlauf

| Fall | Aufbau | Erwartet |
|---|---|---|
| A1 | an einem Pausierten: Blutung stoppen, Bluten lassen, Heilen aus dem Rechtsklick | keine Blutung und Pause bleibt; neue Blutung steht bis zum Wecken; gesund, kein Eintrag |
| A2 | Panel einer Figur und eines Fahrzeugs aufgebaut | bei der Figur keine der fünf Zeilen und kein loser Strich, beim Fahrzeug alles wie vorher |
| A3 | Antwort für den Überblick bei F1, F5, F14 und K1 | gleich den Werten am Server, bei K1 die kurze Fassung |
| A3b | F5 (17 Zonen) und eine geheilte Figur mit Schmerz | Blutung je Region aus der Summe ihrer Zonen, Anzahl stimmt. Geheilt: kurze Fassung, Marke "keine Wunden", Schmerz genannt |
| A4 | Maße bei jedem gezeigten Panel (`ANORDNUNG`) | Panel 276 ± 2 breit, Panel und Überblick ganz im Bild, kein Text breiter als sein Feld. Gilt nur für die Stelle, an der die Maus liegt (im Spielfenster lassen). Ränder: Handprobe 4, oder in Probe 2 die Maus mit `SCR_CursorEditorUIComponent.SetCursorPos` in die Ecken setzen |
| L1 | `T2_BeinArm`, geweckt, Verlangsamung an (10). Nach 60 s Tourniquet am Unterschenkel | Tempo sofort 1 und nach 2 min noch 1. Blut sinkt wegen des Unterarms danach um mindestens 0,2 Punkte je Sekunde |
| L2 | dasselbe mit einem Verband, angelegt noch in der Pause | geweckt, gleich mit Tempo 1 |
| L3 | dasselbe mit Morphin und Kochsalz | Tempo bleibt 1/10 |
| V1 | `T1_Oberschenkel` geweckt, bei 0:32 für 2 min pausiert, dann weiter (bei genau 0:30 fehlte je nach Takt der Stand) | Verlauf beginnt beim Wecken, Blut bei 0:30 56,1 ± 1 % (angezeigt 56), für die 2 min kein Stand |
| V2 | `T3_Unterarm` verlangsamt, 11 min | 121 Stände, der älteste ist 10 min alt |
| V3 | Verwundeter mit Verband, Tourniquet, Kochsalz, Morphin, Riechsalz und CPR | jede Maßnahme einmal in der Liste, Ort bei Verband und Tourniquet stimmt (Medikamente und Riechsalz haben keinen), Zeitpunkt ± 5 s. Kochsalz als Fläche, CPR als Balken |
| V4 | NPC ohne Mod-Werte bekommt eine Blutung per Skript, später "Heilen" | Verlauf beginnt mit der Blutung, kein Eintrag, Tempo 1. Nach dem Heilen gelöscht |
| V5 | Figur "Schmerz": nur Schmerz, per Skript gesetzt, bekommt Epinephrin. Dazu ein Gesunder mit Morphin | große Ansicht. Der Verlauf beginnt bei "Schmerz" mit dem Ende des Einrechnens, beim Gesunden mit der Gabe (Mod-Plan, Abschnitt 3). Höhepunkt bei 0:15 bis 0:36, lässt nach bis 1:28, nach 1:58 "wirkt nicht mehr" und wieder die kurze Ansicht, je ± 5 s |
| V6 | Riechsalz an jemandem mit instabilen Werten | steht in der Liste, obwohl ACE es ohne Wirkung verwirft und selbst nicht festhält |
| V7 | 20 Behandlungen per Skript, darunter 2-mal Riechsalz und 11 Verbände | 16 stehen da, es fehlen beide Riechsalz und die Verbände an Brust und Kopf. "4 weitere nicht gezeigt" |

### 6.6 Handprobe durch den Nutzer

1. "Eigenschaften bearbeiten" an einem NPC, an drei NPC und an einem Spieler in der Spielerliste: Sind die drei Reiter da, sind die Symbole verständlich?
2. Vorlagenliste öffnen: Stimmen Farbpunkte und Texte? Eine Vorlage wählen, zwei Wunden ändern, schließen. Ist das Fenster bequem genug?
3. Hals auf "schwer": Ist der Hinweis zu sehen?
4. Maus über Verwundete und Gesunde, am Bildschirmrand und in der Gruppe: Sieht der Überblick aus wie der Entwurf, sind die Kurven lesbar, flackert nichts?
5. Einen Verlangsamten verbinden: Läuft er danach normal weiter?
6. Einen Verwundeten übernehmen, aufstehen, zurück zum Game Master: Legt er sich hin?
7. Spiel auf Englisch stellen: Sind alle Texte da?
8. Beim Öffnen der Testwelt: Sind die Kartenfehler weg (V09)?

## 7. Läufe im Spiel

| Lauf | Inhalt | Dauer |
|---|---|---|
| Probe 1 | das Unsicherste: Kurven im Überblick, Farbe in der Liste, Spielerliste, Spielerfigur, Mehrfachauswahl, Sprachtabelle (K1, K2, F1, F3, F5, F7, F18, F19, M1 bis M4, P1 kurz, U3, A2, A3) | rund 5 min |
| Probe 2 | alles aus 6.1 bis 6.5, zählt nicht als Messung | rund 13 min |
| Messlauf | dasselbe noch einmal, mit dem fertigen Code | rund 13 min |
| Handprobe | 6.6 | rund 15 min |

Am längsten dauern die Reihe der Spielerfigur und V2. Welt öffnen und Spielmodus starten macht wie bisher der Nutzer. In den Läufen geht das Fenster mehrere Dutzend Mal von selbst auf und zu, dabei nicht klicken.

## 8. Offen und Risiken

Das Unsicherste zuerst.

| Unsicher | Ausweg |
|---|---|
| Kurven auf einem `CanvasWidget` in einem Panel, das der Maus folgt. Im Editor zeichnet das Spiel so Wegpunkte, in einem solchen Panel tut es niemand | Kurven aus schmalen Bildstreifen zusammensetzen, wie die Balken im alten Panel |
| Der Überblick verschiebt das vorhandene Panel am Bildschirmrand, weil es dort mitgerechnet wird (`TM`:260) | in einen eigenen Bereich setzen, oder unter das erste |
| Spielerliste: Ob "Eigenschaften bearbeiten" dort erscheint und mit dem Stellvertreter unsere Reiter zeigt, ist nur gelesen | Spieler über ihre Figur in der Welt bearbeiten, steht dann in der Doku |
| Spielerfigur über `SetInitialMainEntity` bei offenem Editor: nicht erprobt | der Nutzer spawnt einmal selbst eine Figur, der Lauf nimmt diese. P5 zuletzt |
| Farbpunkt: Ob die Schrift ein Zeichen dafür hat, ist offen | ein Bild im Text (`<image set=... name=.../>`), sonst ein farbiges Feld als `ImageWidget` je Eintrag über `OnCreateElement` (`SCR_ComboBoxComponent.c`:451) |
| Die Auswahlliste `{2ECAE6EA5F6855C9}` benutzt das Spiel in diesem Fenster selbst nicht | Spinbox mit demselben Text |
| Mehrfachauswahl mit verschiedenen Werten: Der Weg über `SetInitCalled` ist nur gelesen | der Server setzt bei gewählter Vorlage fehlende Felder aus `AusVorlage` |
| Symbole der Reiter: Gedacht sind `ContextAction_Heal.edds` und `ContextAction_Bleed.edds` des Spiels, für "Zustand" ist noch keines gefunden | eigenes Symbol einführen, oder ein vorhandenes aus der Liste der Reiter |
| Der ganze Verlauf in einer Nachricht (242 Zahlen): Grenze unbekannt | in Teilen zu 30 Ständen schicken |
| Freigeben ohne eigene Figur: Das Spiel lässt den Game Master womöglich am NPC hängen. Dann gilt er weiter als Spielerfigur | die Doku bekommt den Hinweis, vorher eine eigene Figur zu haben |
| `SetStanceChange` gleich nach dem Freigeben greift nicht | einen Takt später mit `CallLater` |
| Sprachtabelle von Hand geschrieben statt im String Editor. Im Schilder-Projekt ging das in der Workbench, im gepackten Paket ist es dort nicht geprüft | String Editor, das klickt der Nutzer nach Anleitung. Im Paket prüft es der erste Upload |
| Rechenzeit der Aufzeichnung bei 25 Verwundeten | es ist ein Stand je Figur alle 5 s, auf die Takte verteilt. Gemessen wird in Schritt 4 mit der Massenlage |
| Andere Mods ändern dasselbe Panel. `SetTourniquettedGroup` ist unkritisch, RAMI und MASCAS Trainer Plus rufen dort `super` | Panel beim Bauen nachsehen, sonst in den Grenzen nennen |
| Bildschirmeffekte eines pausierten Spielers laufen weiter: Herzschlag, Blutung (`SCR_BleedingScreenEffect.c`, nur gelesen) | bleibt so, kommt in die Grenzen. Vorlagen pausieren keine Spieler |
| Ein echter Client verhält sich anders: Besitz der Figur, Übersetzung, Überblick. Kommt die Antwort später als das Einblenden (0,1 s), springt das Panel in der rechten Bildhälfte womöglich auf die andere Seite (Verdacht) | Schritt 5. In der Workbench sind Server und Client dieselbe Instanz. Ausweg: den Platz von Anfang an freihalten |

Andere Stellen, die eine KI wieder einschalten, bleiben wie sie sind: Aufnahme in eine Gruppe (`SCR_AIGroup.c`:1941), die Szenario-Aktion "Enable AI" (`SCR_ScenarioFrameworkAIActionEnableAI.c`:19) und das Laden eines Spielstands (`SCR_AIGroupSerializer.c`:194). Sie gehören zu Schritt 4.

## 9. Reihenfolge beim Bauen

Nach jedem Punkt übersetzen und Log lesen.

1. Ende der Verlangsamung. Sprachtabelle, drei Kategorien, Vorlage mit Farbliste, Wunden, Pause, Abstand, Anwenden am Server. Überblick mit Abfrage und einer Kurve, fünf Zeilen entfernen. Übernahme. Dann **Probe 1**.
2. Übrige Felder, Abhängigkeiten, Mehrfachauswahl, beide Hinweise.
3. Verlauf, Überblick ganz nach dem Entwurf. Gezeichnet wird die Figur mit `EV_Zeichner.Vieleck`, das geht im Spiel schon für Rechteck und Kreis. Eingebuchtete Flächen vorher in gewölbte zerlegen, ob das Spiel sie sonst richtig füllt, ist offen.
4. `ev test` für die Texte, Messlauf fertigstellen, gegenlesen lassen, **Probe 2**, dann Messlauf und Handprobe.

Für die Doku danach (Phase 4): `docs/game-master.md` schreiben, `docs/index.md`, README und `workshop/TEXTE.md` berichtigen, `docs/skript.md` um das Ende der Verlangsamung und `docs/grenzen.md` um die vier Regler, die Figur des Game Masters und pausierte Spieler ergänzen.

## 10. Abweichungen beim Bauen

Nichts davon ändert, was freigegeben ist.

| Abweichung | Warum |
|---|---|
| Alle Felder, ihre Abhängigkeiten, die Mehrfachauswahl und beide Hinweise sind schon vor Probe 1 gebaut, nicht erst in Punkt 2 | eine Vorlage füllt alle Felder, sonst wäre F3 und F18 in der Probe nicht zu messen |
| Der Überblick hat kein eigenes Layout, er baut seine Texte und die Zeichenfläche im Skript auf | Inhalt und Höhe hängen vom Befund ab |
| Mit Überblick füllt das vorhandene Panel seinen Bereich nicht mehr, sondern bleibt 276 breit, und beide werden im Bild gehalten, auch mit Controller | sonst wuchs das Panel in jedem Bild (V15), und bei vielen Wunden ragte der Überblick oben hinaus |
| Eine Antwort für Lage und Verlauf statt zwei | sie kommt dann immer zusammen an, und eine verlorene Zählung gibt es nicht |
| `EV_Fensterwerte` kam als eigene Klasse dazu | Fenster, Auftrag und Überblick runden sonst verschieden |
| Eine Vorlage sendet jedes Feld, auch eines, das beim Öffnen schon so stand | sonst gölte, was sich bei offenem Fenster an der Figur ändert, und nicht, was im Fenster steht |

**Nachgeschlagen für die Figur (01.01.2027, nur gelesen):**

- Kochsalz: genau ein Platz, am rechten Oberarm (`Character_Base.et`:117 bis :127, `SCR_ConsumableSalineBag.c`:37). Abfrage mit `SCR_CharacterDamageManagerComponent.GetGroupSalineBagged(ECharacterHitZoneGroup.RIGHTARM)` (:1324), gesetzt in `SCR_SalineStorageComponent.c`:128 und :146.
- Larynxtubus und Maske: `ACE_EquipmentStorageComponent` an der Figur, `bool IsSlotOccupied(ACE_EEquipementSlot slotID)` (ACE Core, `.c`:45) mit `LARYNGEAL_TUBE` und `OXYGEN_MASK` (ACE Breathing).
- Der Larynxtubus macht den Atemweg frei und verhindert, dass die Zunge ihn verlegt oder Erbrochenes dazukommt. Die Maske wirkt nur bei freiem Atemweg.
- In `EV_Lage`: drei neue Merkmale, an den Regionen ändert sich nichts.

**Nachgeschlagen für Tote (01.01.2027, nur gelesen):** ACE setzt in `ACE_Medical_OnKilled()` Puls, Blutdruck, SpO2 und Atmung auf 0. Der letzte Stand des Verlaufs wird deshalb vor `super` genommen, die Kurven fallen danach auf 0.
Wer als Toter gesetzt wird oder sofort stirbt, hat nur diesen einen Stand. Dort steht "Es gibt keinen Verlauf." statt leerer Kurven.

**Abweichungen vom Entwurf:** An der Zeitachse fehlt die Zahl -8, sie läge auf "-10 min". Unter den Kurven steht "Beginn des Verlaufs" statt der Dauer der Pause. Die Zeilen der Liste stehen 21 statt 22,5 auseinander, mit 16 Einträgen ist der Überblick damit gerechnet 592 statt 628 hoch.

**Nachgeschlagen für die Liste (01.01.2027, nur gelesen):**

- Alle Gegenstände laufen über `SCR_ConsumableItemComponent.ApplyItemEffect` (.c:32), das wir schon überschreiben. Die Körperregion steht in `animParams.GetIntParam()`, dazu `FindAssociatedHitZoneGroup` (`DM`:1166), so macht es auch `SCR_ConsumableBandage.c`:16.
- Medikamente: `ACE_Medical_MedicationComponent.AddMedication` mit `dose.GetDrugType()`. Den Verlauf rechnet `ACE_Medical_Bolus.ComputeConcentration` aus zwei Raten je Stoff (`Configs/ACE/Settings.conf`:31). ACE nimmt eine Gabe erst unter 1 % heraus (`ACE_Medical_Dose.c`:10), bei Morphin nach 86 min, das taugt nicht als "wirkt noch".
- Zeiten mit den Raten von ACE, nachgerechnet, nicht gemessen (`.wz/wirkzeiten.mjs`):

| Medikament | Höhepunkt (ab 90 %) | unter 50 % | unter 25 % | unter 10 % |
|---|---|---|---|---|
| Epinephrin | 0:15 bis 0:36 | 1:04 | 1:28 | 1:58 |
| Metoprolol | 0:16 bis 0:40 | 1:10 | 1:36 | 2:07 |
| Phenylephrin | 0:18 bis 0:45 | 1:19 | 1:49 | 2:25 |
| Naloxon | 0:53 bis 2:56 | 7:27 | 12:42 | 19:39 |
| Morphin | 0:59 bis 4:28 | 15:22 | 28:12 | 45:10 |

- Riechsalz ist in ACE kein Medikament, sondern ein Effekt auf die Resilienz (`ACE_Medical_ConsumableAmmoniumCarbonate.c`). Es wirkt nur bei stabilen Werten und dann mit einer Wahrscheinlichkeit. Nur wenn es wirkt, schreibt ACE es in sein eigenes Protokoll.
- Dieses Protokoll (`GetLogData`, .c:82) hält die letzten 8 Medikamente mit Uhrzeit und Helfer, aber keine Verbände und keine Tourniquets. Es reicht für die Liste nicht, deshalb merkt sich der Verlauf jede Behandlung selbst: Art, Region, Zeit.

**So gebaut (01.01.2027):**

- `EV_Massnahme` ist eine Zeile der Liste (Art, Region, Zeitpunkt im Verlauf). `EV_Verlauf` hält höchstens 16 und wirft beim 17. gleich das Entbehrlichste weg. Übertragen wird mit der Lage, eine ganze Zahl je Zeile.
- Die Wirkstufe rechnet der Server aus dem Alter im Verlauf und den zwei Raten von ACE. ACE selbst wird nicht gefragt: In der Pause hielte es die Gabe danach für abgelaufen. Bei Metoprolol sind beide Raten fast gleich, dort gilt der Grenzwert der Formel.
- Bei verlangsamten Figuren laufen Medikamente in ACE in echter Zeit weiter, die Liste zählt genauso.
- Der Verlauf beginnt auch mit einer Behandlung, bei Gesunden und in den ersten 5 s nach dem Setzen.

**Bekannte Lücken, kommen in die Grenzen:**

- `EV_AceSchutz.c` fängt nur den Wechsel der Figur ab. Derselbe Absturz in ACE bliebe möglich, wenn eine übernommene, blutende Figur in diesem Moment gelöscht wird, oder bei einer blutenden Figur ganz ohne Vitalwerte von ACE (beides nur gelesen, nie gesehen). Abhilfe wäre eine zweite Prüfung in `BlackoutEffect`.
- Stand der Blutregler beim Öffnen genau auf dem Wert der Vorlage und blutet die Figur bei offenem Fenster weiter, gilt ihr Blut beim Schließen. Den Regler sendet das Spiel nur, wenn er sich geändert hat.
- Spieler aus der Spielerliste zusammen mit NPC ausgewählt, Vorlage gewählt und danach das Blut verstellt: Der Regler gilt nur für die NPC, der Spieler bekommt das Blut der Vorlage.
- Mehrere verschiedene Figuren: Der Hinweis zur Zeit bis zum Tod rechnet für Felder ohne Haken mit dem Wert einer der Figuren. Er kann dann eine Figur beschreiben, die es so nicht gibt.
- Mehrere Figuren mit gleich schwerer Wunde, davon eine verbunden: Das Feld gilt als verschieden und braucht einen Haken.
- Ist die Liste voll und steht kein anderes Riechsalz und kein Verband darin, fällt ein neues Riechsalz sofort selbst weg und zählt nur bei "weitere nicht gezeigt". Bei einem neuen Verband genauso.
- Mods, die ohne Gegenstand behandeln (MASCAS Trainer Plus am Krankenbett), fehlen mit ihren Verbänden in der Liste, Medikamente nicht.
- Mehrere Figuren, Pause angehakt, auf "nein" gestellt und der Haken wieder entfernt: Der Abstand bleibt grau bis zum Zurücksetzen oder nächsten Öffnen.
