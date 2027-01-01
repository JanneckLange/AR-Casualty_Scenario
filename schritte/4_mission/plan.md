# Plan Schritt 4: Mission

Stand 01.01.2027, Stopp 1 am selben Tag freigegeben. Wie es aussieht, zeigt `entwurf.html`.
Die Signaturen stehen so in den Skripten des Spiels 1.9.0.42 und im eigenen Code. Im Spiel ist davon nichts erprobt, was unsicher ist, steht in Abschnitt 8.

Kürzel der Fundstellen: `SF/` = `scripts/Game/ScenarioFramework/`, `AG` = `SCR_AIGroup.c`, `GM` = `SCR_BaseGameMode.c`, `WT` = `SCR_WorldTools.c`, `RS` = `SCR_RandomSpawnManagerComponent.c`, `EE` = `SCR_EditableEntityComponent.c`, `AM` = `SCR_AttributesManagerEditorComponent.c`, `SV` = unsere `EV_Schadensverwaltung.c`. Zeilen wie in `ev lies`.

## 1. Ziel

Ein Missionsbauer zieht einen Marker in die Welt und hat beim Start einen Verwundeten oder eine ganze Massenlage mit einstellbarer Verteilung, ohne Skript und ohne Game Master. Dasselbe geht per Skript und aus dem Scenario Framework, und der Game Master kann ausgewählte NPC mit einem Eintrag gemischt verwunden.

**Fertig, wenn:** Welt läuft ohne Game Master, Eingriff geht.

**Nicht in diesem Schritt:** ein Objekt "Massenlage" in der Inhaltsliste des Game Masters und ein eigenes Szenario in der Mod (beides vom Nutzer am 01.01.2027 so entschieden); echte Clients, Dedicated Server, Speichern und Laden (Schritt 5).

## 2. Was sich am Verhalten entscheidet

| Punkt | Festlegung | Warum |
|---|---|---|
| Game Master | neuer Eintrag "Gemischt" am Ende der Liste "Vorlage". Verteilt nach der Voreinstellung auf die ausgewählten NPC, neue Figuren entstehen nicht | Nutzer, 01.01.2027: "Auf Auswahl verteilen" |
| Beispielwelt | bleibt in `mod-test/` | Nutzer, 01.01.2027: "Nur in die Testwelt" |
| Verteilung | fünf ganze Zahlen als Anteile: T1, T2, T3, T4, Tote. Voreinstellung 4 / 6 / 10 / 2 / 3. Dazu eine Liste einzelner Fälle mit Anteil, die in dieselbe Summe zählt | Nutzer, 31.12.2026: "Es soll einstellbar sein wie die verteilung der unterschiedlichen verwundungen und tot ist" |
| Wo die Voreinstellung steht | in `Configs/EV/Vorlagen.conf`, bei den Fällen. Sie gilt für Marker und Skripte ohne eigene Verteilung und für "Gemischt" | eine Stelle für alles, in einem anderen Addon überschreibbar |
| Rechnen | Anteil x Anzahl / Summe, abgerundet. Was fehlt, bekommen die mit dem größten Rest, bei Gleichstand zählt die Reihenfolge T1, T2, T3, T4, Tote, einzelne Fälle. Nur ganze Zahlen. 12 Figuren: 2 / 3 / 5 / 1 / 1 | genau statt gewürfelt, und bei 25 kommt exakt die Voreinstellung heraus |
| Innerhalb einer Klasse | die Fälle wechseln sich ab, in gewürfelter Reihenfolge: 4x T1 sind vier verschiedene der sechs | sonst lägen zufällig vier gleiche da |
| Was gewürfelt wird | wer welchen Fall bekommt, wo er liegt, wie er gedreht ist, welche der Figuren | Mod-Plan, Abschnitt 8 |
| Spieler in der Auswahl bei "Gemischt" | bleiben ganz unverändert, auch Pause und Tempo | niemand soll einen Mitspieler aus Versehen töten |
| "Gemischt" bei nur einem NPC | wird nicht angeboten | eine Verteilung auf einen ist immer derselbe Fall |
| Andere Felder bei "Gemischt" | Tot, Blut, Wunden und Zustand sind grau und werden nicht gelesen. Pause, Abstand, Verlangsamung und Faktor gelten für alle | jeder bekommt einen anderen Fall. So zeigt es der Entwurf |
| Figuren ohne Angabe | zufällige Zivilisten des Spiels | feindliche NPC schießen auf wache Verwundete in Uniform, auf Zivilisten nicht |
| Gruppe | jede Figur bekommt ihre eigene, wie beim Platzieren durch den Game Master | ohne Gruppe bleibt ihre KI nach dem Heilen aus (`SV`:455-466). Eine gemeinsame Gruppe ginge nicht bei gemischten Fraktionen |
| Ablauf je Figur | erzeugen (stehend, 5 cm über dem Boden, zufällig gedreht), in die Gruppe, nach 1 s der Fall. Hingelegt wird sie vom Fall selbst | der Kern legt hin und setzt die Wunden im selben Aufruf (`SV`:375-391). Ein Umwerfen vorher wäre für Wache falsch |
| Abstand zwischen zwei Figuren | 1 s, über alle Marker und Skripte zusammen. 25 Figuren sind nach 25 s da und nach rund 90 s fertig eingerechnet, Tote sofort | das Erzeugen kostet Rechenzeit, zwei Massenlagen zugleich sollen sie nicht verdoppeln |
| Beginn | sobald das Spiel läuft (`SCR_BaseGameMode.IsRunning()`), in Welten ohne Spielmodus sofort | beim Laden der Welt ist die KI-Welt noch nicht sicher bereit |
| Geladener Spielstand | die Marker tun nichts und schreiben eine Zeile ins Log | das Spiel speichert erzeugte Figuren selbst (`EE`:2268-2274, `SCR_AIGroupSerializer.c`), sie wären sonst doppelt da. Ob ihre Wunden mitgespeichert werden, klärt Schritt 5 |
| Platzsuche der Massenlage | im Kreis, mindestens 2 m auseinander, nicht im Wasser, nicht in oder auf Gebäuden und Fahrzeugen, nicht steiler als 30 Grad | sonst liegt jemand auf einem Dach oder rutscht weg |
| Zu wenig Platz | es werden weniger Figuren, im Log steht wie viele. Die Verteilung gilt für die, die Platz haben | zuerst alle Plätze suchen, dann verteilen |
| Marker "Verwundeter" | liegt genau dort, wo der Marker steht, auch im Haus. Keine Platzsuche | der Missionsbauer hat ihn hingestellt |
| Vorhandene Figur | der Marker nennt ihren Namen in der Welt. Fehlt sie, steht eine Warnung im Log | einen Auswahldialog für Figuren der Welt hat die Workbench nicht |
| Eigener Fall | dieselben Felder wie in `Vorlagen.conf`. Ist er angelegt, gilt er statt der Vorlage | der Missionsbauer kennt die Felder schon, und es gibt sie nur einmal |
| Szenario-Aktionen | zwei eigene Aktionen neben denen des Spiels, nicht innerhalb der Sanitätsaktion | die Sanitätsaktion nimmt nur genau eine Figur und meldet bei Gruppen einen Fehler (`SF/Actions/MedicalActions/SCR_ScenarioFrameworkActionMedical.c`:22-41) |
| Ziel einer Aktion | eine Figur, eine Gruppe, mehrere davon oder einer unserer Marker | "Wecken" muss auch eine ganze Massenlage treffen, die bis von Hand pausiert |
| "Verwundung setzen" an einem, der schon Verwundeter ist | bleibt, wie er ist | ein Auslöser feuert im Scenario Framework auch beim Verlassen (`SCR_ScenarioFrameworkActionBase.c`:26-32). Sonst wäre jemand, der gerade versorgt wird, wieder frisch verwundet |
| Tote aus der Verteilung | wie die Vorlage `Tot`: bleiben liegen, werden nicht weggeräumt | wie bisher |
| 45 Sekunden | nichts zu bauen, die Verteilung benutzt nur vorhandene Fälle. Eigene Fälle warnen wie bisher im Log | Mod-Plan, Abschnitt 2, Punkt 7 |

## 3. Aufrufe für Skripte

```
IEntity figur = EV_Verwundete.Spawne(prefab, position, fall);

EV_Verteilung verteilung = EV_Verteilung.Standard(); // 4 / 6 / 10 / 2 / 3, nicht mit new: Das wäre leer
verteilung.m_iTote = 0;

EV_Massenlage lage = EV_Verwundete.SpawneMassenlage(mitte, 20, 25, verteilung);
lage.GetFiguren(figuren);                            // was schon da ist
lage.Wecke();
```

- `static IEntity Spawne(ResourceName prefab, vector position, notnull EV_Verwundung fall)`: Die Figur ist sofort da, ihr Fall kommt 1 s später. `null`, wenn das Prefab keine Figur ist oder der Aufruf nicht vom Server kommt.
- `static EV_Massenlage SpawneMassenlage(vector mitte, float radiusM, int anzahl, EV_Verteilung verteilung = null, EV_Ablauf ablauf = null, array<ResourceName> figuren = null)`: ohne Angabe gelten Voreinstellung, Pause bis ein Spieler auf 5 m kommt, und Zivilisten.
- `EV_Verwundung.AusFall(notnull EV_Vorlage fall)`: wie `AusVorlage`, nur mit einem eigenen Fall. `AusVorlage` benutzt es mit.

## 4. Dateien

| Datei | Klasse | Aufgabe |
|---|---|---|
| `mod/Scripts/Game/EV/Kern/EV_Verteilung.c` (neu) | `EV_Fallanteil`, `EV_Verteilung` | Anteile; rechnet daraus die Fälle für n Figuren, gemischt |
| `.../Kern/EV_Ablauf.c` (neu) | `EV_Ablauf` | Pause, Abstand, Verlangsamung, Faktor als ein Objekt für Marker, Aktion und Skript |
| `.../Kern/EV_Vorlagen.c` | `EV_VorlagenListe` | dazu die Voreinstellung der Verteilung |
| `.../Kern/EV_Verwundung.c` | `EV_Verwundung` | dazu `AusFall` |
| `.../Kern/EV_Verwundete.c` | `EV_Verwundete` | dazu `Spawne`, `SpawneMassenlage` |
| `.../Kern/EV_VerwundeteSystem.c` | `EV_VerwundeteSystem` | dazu die Warteschlange: erst wenn das Spiel läuft, eine neue Figur je Sekunde, Fälle 1 s danach. Steht mit, wenn das Spiel pausiert |
| `.../Mission/EV_Erzeugung.c` (neu) | `EV_Erzeugung` | eine Figur erzeugen, drehen, in ihre Gruppe setzen |
| `.../Mission/EV_Platzsuche.c` (neu) | `EV_Platzsuche` | freie Plätze im Kreis |
| `.../Mission/EV_Massenlage.c` (neu) | `EV_Massenlage` | eine laufende Lage: Plätze, Fälle, entstandene Figuren, `Wecke` |
| `.../Mission/EV_Marker.c` (neu) | `EV_Marker`, `EV_VerwundeterMarker`, `EV_MassenlageMarker` | die zwei Marker, Anzeige in der Workbench |
| `.../Mission/EV_Szenario.c` (neu) | `EV_SzenarioAktion`, `EV_SzenarioVerwunde`, `EV_SzenarioWecke` | die zwei Aktionen, gemeinsame Suche nach dem Ziel |
| `.../Editor/EV_Attribute.c`, `EV_Fenster.c`, `EV_Fensterauftrag.c`, `EV_Fensterwerte.c`, `EV_Hinweise.c` | vorhanden | "Gemischt": Eintrag, graue Felder, Verteilen nach dem letzten Feld, Text mit den Zahlen |
| `mod/Configs/EV/Vorlagen.conf` | - | Voreinstellung der Verteilung |
| `mod/Language/EV_localization.*` | - | Texte für "Gemischt", deutsch und englisch |
| `mod/Prefabs/EV/EV_Verwundeter.et`, `EV_Massenlage.et` (neu) | - | die Marker zum Hineinziehen, Ablauf schon angelegt |
| `werkzeug/modell/verteilung.mjs`, Gegenprobe in `werkzeug/test/` (neu) | - | rechnet die erwarteten Zahlen der Messliste nach |
| `mod-test/Worlds/EV/EV_Messwelt4.ent`, `EV_Beispielwelt.ent`, `EV_Gelaendewelt.ent` samt Mission (neu) | - | Messwelt für 6.1 bis 6.5; Beispielwelt ohne Game Master, mit Massenlage, einem Verwundeten und einem Auslöser; Geländewelt auf Arland nur für die Platzsuche |
| `mod-test/Scripts/Game/EV_Test/EV_Messlauf4.c` (neu) | `EV_Messlauf4` | misst 6.1 bis 6.5 ohne ML9 und schreibt `EV_MESS`-Zeilen. ML9 misst `EV_Gelaendelauf.c` |

## 5. Eingriffe und benutzte Aufrufe

**Kein neuer Eingriff in eine fremde Klasse.** Geändert wird nur unser vorhandener Eingriff in `SCR_AttributesManagerEditorComponent` (`EV_WendeAuftraegeAn`). Ohne "Gemischt" läuft er wie bisher.

| Aufruf | Signatur | Fundstelle | Wozu |
|---|---|---|---|
| `Game.SpawnEntityPrefabEx` | `IEntity SpawnEntityPrefabEx(ResourceName prefab, bool randomizeEditableVariant, BaseWorld world = null, EntitySpawnParams params = null)` | `scripts/Game/game.c`:94 | Figur erzeugen, bei "Randomized" eine zufällige Variante |
| `SCR_AIGroup.AddAIEntityToGroup` | `bool AddAIEntityToGroup(IEntity entity)` | `AG`:1931 | schaltet die KI ein und nimmt auf. Mit `{000CD338713F2B5A}Prefabs/AI/Groups/Group_Base.et` in Schritt 2 gemessen |
| `SCR_AIGroup.SetFaction` | `bool SetFaction(Faction faction)` | `AG`:2100 | Fraktion der Figur, Vorbild `SCR_EditableCharacterComponent.c`:138-193 |
| `SCR_BaseGameMode.IsRunning` | `bool IsRunning()` | `GM`:353 | Beginn |
| `PersistenceSystem.WasDataLoaded` | `proto external bool WasDataLoaded()`, über `SCR_PersistenceSystem.GetByEntityWorld(IEntity)` | `PersistenceSystem.c`:99, `SCR_PersistenceSystem.c`:125 | geladener Spielstand |
| `RandomGenerator` | `vector GenerateRandomPointInRadius(float minRadius, float maxRadius, vector center, bool uniform = true)`, `int RandInt(int min, int max)` | `RandomGenerator.c`:33, 61 | Plätze, Mischen. Y kommt als 0 zurück |
| `ChimeraWorldUtils` | `static proto bool TryGetWaterSurfaceSimple(BaseWorld world, vector inPoint)` | `ChimeraWorldUtils.c`:14 | Wasser |
| `SCR_WorldTools.TraceCilinderUtil` | `static bool TraceCilinderUtil(vector pos, float radius = 0.5, float height = 2, TraceFlags flags, BaseWorld world = null, ...)`, `true` = frei | `WT`:13 | nichts im Weg. Vorbild für den ganzen Ablauf samt Grenze 0,8 m über dem Gelände: `RS`:26, 281-316 |
| `SCR_TerrainHelper.GetTerrainNormal` | `static vector GetTerrainNormal(inout vector pos, BaseWorld world = null, bool noUnderwater = false, TraceParam trace = null)` | `SCR_TerrainHelper.c`:65 | Hang |
| Marker in der Workbench | `int _WB_GetAfterWorldUpdateSpecs(IEntitySource src)`, `void _WB_AfterWorldUpdate(float timeSlice)`, `array<ref ParamEnum> _WB_GetUserEnums(string varName, IEntitySource src)` | `GenericEntity.c`:148-168; Vorbilder `SCR_Position.c`:8-56, `EditorCommentEntity.c`:28, 154-171 | Kreis, Kugel, Text; Liste der Vorlagen mit `UIWidgets.EditComboBox`. Alles in `#ifdef WORKBENCH`, im Spiel ist nichts zu sehen |
| `Shape.CreateCircle` | `static proto ref Shape CreateCircle(int color, ShapeFlags flags, vector origin, float radius, int overrideNumSlices = 0, float thickness = 1)` | `Shape.c`:74 | Fläche |
| `SCR_ScenarioFrameworkActionBase` | `bool CanActivate()`, `void OnActivate(IEntity object)` | `SF/Actions/SCR_ScenarioFrameworkActionBase.c`:38, 112 | Basis der zwei Aktionen |
| `SCR_ScenarioFrameworkGet` | `SCR_ScenarioFrameworkParamBase Get()`, Ergebnis `SCR_ScenarioFrameworkParam<IEntity>` oder `<array<IEntity>>` | `SF/Actions/ActionGetters/SCR_ScenarioFrameworkGet.c`:15 | Ziel. `ValidateInputEntity` nehmen wir nicht: Es lehnt Listen und einzelne Figuren ab (`ActionBase`:68-108) |
| `SCR_AttributesManagerEditorComponent.GetEditedItems` | `int GetEditedItems(out notnull array<Managed> outitems)` | `AM`:851 | wie viele NPC ausgewählt sind. In `GetEntries` selbst fragen: Der Dialog geht vor `UpdateInterlinkedVariables` auf (`AM`:262-270) |

**Ziel einer Aktion finden**, in dieser Reihenfolge: Getter, wenn angegeben; sonst das übergebene Objekt selbst, wenn es Figur, Gruppe oder Marker ist (so ruft `SCR_ScenarioFrameworkActionOnGroupAgentEntities`); sonst, was der Layer oder Slot erzeugt hat (`GetSpawnedEntity`). Aus einer Gruppe werden ihre Mitglieder, aus einem Marker seine Figuren. Nichts gefunden: eine Warnung im Log.

**Felder der Marker**

| Marker | Felder |
|---|---|
| beide | Ablauf: Pause (`NONE`, `DISTANCE`, `TREATMENT`), Abstand 1 bis 50 m (5), Verlangsamung (aus), Faktor 2 bis 50 (10) |
| `EV_Verwundeter` | Figur (Prefab, leer = Zivilist), vorhandene Figur (Name in der Welt), Vorlage (Liste), eigener Fall |
| `EV_Massenlage` | Radius 1 bis 200 m (20), Anzahl 1 bis 100 (25), Figuren (Liste von Prefabs, leer = Zivilisten), eigene Verteilung (leer = Voreinstellung) |

**Felder der Aktionen**

| Aktion | Felder |
|---|---|
| `EV_SzenarioVerwunde` | Ziel (Getter, darf leer sein), Vorlage oder eigener Fall oder Verteilung, Ablauf |
| `EV_SzenarioWecke` | Ziel (Getter, darf leer sein) |

## 6. Messliste

Alle Läufe mit den Einstellungen der Missionen wie in den Schritten 2 und 3. Kontrollfigur ist ein gesunder NPC des Spiels ohne unsere Werte: Er steht am Ende wie am Anfang, kein Eintrag, KI an.

### 6.1 Massenlage

| Fall | Aufbau | Erwartet |
|---|---|---|
| ML1 | Marker mit Standardwerten | 25 Figuren: 4 / 6 / 10 / 2 / 3, nach 25 s alle da (+ 2 s). Kein Abstand unter 2 m, alle im Kreis, Höhe über dem Boden ± 0,2 m |
| ML2 | nur gerechnet, ohne Figuren: n = 1 bis 40, dazu eigene Anteile und einzelne Fälle | gleich `verteilung.mjs`: 12 gibt 2 / 3 / 5 / 1 / 1, 24 gibt 4 / 6 / 9 / 2 / 3, 40 gibt 6 / 10 / 16 / 3 / 5. Summe immer n. Alle Anteile 0: keine Figur, eine Warnung |
| ML3 | Fälle bei ML1 | vier verschiedene T1, T2 je 3, T3 je 5, T4 2, Tote 3 |
| ML4 | ML1, 5 min ohne Spieler in der Nähe | 22 leben und stehen: Blut wie in der Vorlage ± 1 %, kein Wert ändert sich nach dem Einrechnen. Genau 3 tot, kein Toter verschwindet |
| ML5 | KI und Lage nach 90 s | alle 22 liegen, KI aus, jede in ihrer eigenen Gruppe |
| ML6 | der Spieler wird zu einem `T1_Oberschenkel` gestellt | es wachen nur die auf, die innerhalb von 5 m liegen. Dieser stirbt nach 1:22 min ± 5 s (Schritt 2) |
| ML7 | Radius 3 m, 25 Figuren | weniger Figuren, eine Warnung mit der Zahl, Verteilung passt zur entstandenen Zahl |
| ML8 | Bilder je Sekunde vor, während und nach ML1, längstes Bild | wird notiert. Ziel: kein Bild über 100 ms durch das Erzeugen, sonst Abstand auf 2 s |
| ML9 | Geländewelt auf Arland: je 25 an einem Hang, in einem Dorf, am Ufer | niemand im Wasser, in oder auf einem Haus, auf mehr als 30 Grad. Höhe über dem Gelände höchstens 0,8 m |

### 6.2 Marker "Verwundeter"

| Fall | Aufbau | Erwartet |
|---|---|---|
| MV1 | neue Figur, `T2_Pneumothorax` | liegt am Marker ± 1 m, Werte wie in Schritt 2, pausiert bis 5 m |
| MV2 | vorhandene Figur mit Namen, `T3_Hand` | dieselbe Figur, keine neue. Werte wie in Schritt 2 |
| MV3 | falscher Name | eine Warnung mit dem Namen, sonst nichts |
| MV4 | eigener Fall: Unterschenkel rechts mittel, Blut 90 %, Pause von Hand | genau diese Werte. Der Spieler daneben weckt nicht, `Wecke` schon |
| MV5 | `T1_Bauch`, keine Pause, Verlangsamung 10 | läuft nach dem Einrechnen verlangsamt: Blutverlust ein Zehntel von `T1_Bauch` normal, ± 5 % |

### 6.3 Szenario-Aktionen

| Fall | Aufbau | Erwartet |
|---|---|---|
| MS1 | Slot mit einer Figur, "Verwundung setzen" beim Start | Fall gesetzt, liegt, KI aus |
| MS2 | Slot mit einer Gruppe, eine Vorlage | alle Mitglieder gleich, niemand läuft weg |
| MS3 | Slot mit einer Gruppe von 4, Verteilung | 1 / 1 / 2 / 0 / 0 |
| MS4 | Auslöser, "Wecken" mit Ziel Massenlage | alle wach, keine Fehlerzeile |
| MS5 | Auslöser mit "Verwundung setzen", Spieler geht hinein und wieder hinaus, dazwischen ein Verband | der Verband bleibt, kein zweiter Fall |
| MS6 | über `SCR_ScenarioFrameworkActionOnGroupAgentEntities` | jedes Mitglied einmal |
| MS7 | Ziel gibt es nicht | eine Warnung, sonst nichts |

### 6.4 Game Master

| Fall | Aufbau | Erwartet |
|---|---|---|
| MG1 | 12 NPC und die Spielerfigur ausgewählt, "Gemischt", Abstand 8 | NPC 2 / 3 / 5 / 1 / 1, Abstand 8 m bei allen Lebenden. Spielerfigur unverändert |
| MG2 | ein NPC ausgewählt | Eintrag fehlt |
| MG3 | "Gemischt" und zurück auf "keine", schließen | keine Figur ändert sich, alle Felder wieder wählbar |
| MG4 | "Gemischt", danach `T2_BeinArm`, schließen | alle 12 mit diesem Fall, kein Feld grau geblieben |
| MG5 | Figur aus ML1: Vorlage ändern, wecken, wieder pausieren, heilen | wie bei jeder anderen Figur (Schritt 3). Geheilt steht sie auf, KI an |

### 6.5 Skript und Spielstart

| Fall | Aufbau | Erwartet |
|---|---|---|
| SK1 | `Spawne` mit `T3_Unterarm` | Figur sofort, Fall nach 1 s |
| SK2 | `Spawne` mit einem Prefab, das keine Figur ist | `null`, eine Warnung, nichts bleibt in der Welt |
| SK3 | `SpawneMassenlage` mit 10 Figuren, Tote 0, US-Schützen | 2 / 3 / 4 / 1 / 0, alle US |
| SK4 | `lage.Wecke()` | alle wach |
| SK5 | zwei Massenlagen zugleich | zusammen eine Figur je Sekunde |

### 6.6 Handprobe durch den Nutzer

1. Beide Marker aus dem Resource Browser in eine Welt ziehen: Sind Kreis, Kugel und Text zu sehen, sind die Felder verständlich?
2. Im Marker "Massenlage" eine eigene Verteilung anlegen, spielen: Stimmt sie?
3. Spielmodus ohne Game Master: Durch die Lage gehen. Sieht es glaubwürdig aus, liegt niemand schief oder ineinander?
4. Als Game Master mehrere NPC auswählen, "Gemischt": Stimmen Text und Ergebnis, sieht es aus wie der Entwurf?
5. Auf Englisch: Sind die neuen Texte da?

## 7. Läufe im Spiel

| Lauf | Inhalt | Dauer |
|---|---|---|
| Probe 1 | das Unsicherste: Marker in der Workbench, Beginn in der Welt mit Game Master, Gruppe und KI, eine Szenario-Aktion, "Gemischt" | rund 5 min |
| Probe 2 | alles aus 6.1 bis 6.5 ohne ML9, Stillstand nur 1 min, zählt nicht als Messung. Probe 1 ist darin enthalten | rund 4 min |
| Messlauf | dasselbe mit dem fertigen Code und 5 min Stillstand | rund 7 min |
| Geländewelt | ML9 auf Arland | rund 2 min, dazu das Laden der Karte |
| Handprobe | 6.6 | rund 15 min |

Die Dauern sind geschätzt. Am längsten dauert ML4 mit 5 min Stillstand. Welt öffnen und Spielmodus starten macht wie bisher der Nutzer.

## 8. Offen und Risiken

Das Unsicherste zuerst.

| Unsicher | Ausweg |
|---|---|
| Textform einer Szenario-Aktion mit Ziel in der `.layer`-Datei: übertragen von den Kompositionen des Spiels (`TaskDefendArea.et`), noch nicht geladen | der Nutzer legt eine Aktion in der Workbench einmal von Hand an und speichert, daraus lese ich die Form ab |
| Liste der Vorlagen im Marker: `_WB_GetUserEnums` mit Einträgen aus unserer Datei ist so nicht belegt | Textfeld mit der Kennung, die Kennungen stehen in der Beschreibung |
| Symbol des Markers in der Workbench | Kugel, Pfeil und Text wie bei den Spawnpunkten des Spiels. Das genügt auch so |
| Beginn in der Welt mit Game Master: ab wann KI und Gruppen bereit sind | 2 s nach dem Start warten |
| `EV_Setze` eine Sekunde nach dem Erzeugen mit laufender KI: Die Figur könnte schon losgehen | KI nach der Aufnahme gleich wieder aus und der Schadensverwaltung melden, dass sie an war |
| Zufällige Variante in der Fraktion CIV: ob die Welt diese Fraktion kennt | ohne Fraktion bleibt die Gruppe ohne Farbe, sonst ändert sich nichts |
| Graue Felder bei "Gemischt", wenn die Figuren verschiedene Werte haben | der Server liest diese Felder dann ohnehin nicht, schlimmstenfalls sehen sie wählbar aus |
| 25 neue Figuren verbrauchen das KI-Budget des Game Masters | nur ein Hinweis in der Doku: Erzeugt wird trotzdem, danach lässt das Spiel womöglich weniger platzieren |

Nicht geprüft wird in diesem Schritt: Speichern und Laden, echte Clients, Dedicated Server. Das Entladen weit entfernter Slots im Scenario Framework löscht die Figuren samt Zustand, das Spiel hat dafür je Slot einen Schalter (`m_bExcludeFromDynamicDespawn`, `SF/Components/SCR_ScenarioFrameworkLayerBase.c`:64). Das kommt in die Doku.

## 9. Reihenfolge beim Bauen

1. Verteilung mit Gegenprobe, `AusFall`, `EV_Ablauf`: läuft ohne Spielwelt.
2. Warteschlange, Erzeugung, `Spawne`, kleinste Fassung des Markers "Verwundeter" und eine Szenario-Aktion. Damit Probe 1.
3. Platzsuche, Massenlage, zweiter Marker.
4. "Gemischt" im Fenster mit Texten.
5. Prefabs, Beispielwelt, Geländewelt, Messlauf. Damit Probe 2.

## 10. Abweichungen beim Bauen

Keine ändert, was freigegeben ist.

| Abweichung | Warum |
|---|---|
| Skripte beginnen mit `EV_Verteilung.Standard()` und `EV_Ablauf.Standard()` statt mit `new` | die Vorgaben der Felder gelten nur für Objekte aus Dateien. Ob `new` sie setzt, ist nirgends belegt |
| Die Warteschlange beginnt frühestens 2 s nach dem Laden der Welt, auch für Skripte | vorher ist die KI-Welt nicht sicher bereit |
| Der einzelne Marker und die Szenario-Aktionen benutzen dieselbe Warteschlange. "Verwundung setzen" wirkt deshalb 1 s später | ein Slot ruft seine Aktionen im selben Bild, in dem die Figur entsteht. Da legt sie sich noch nicht hin (gelesen, nicht gemessen) |
| Der einzelne Marker dreht die Figur wie den Marker, nur in der Massenlage ist die Drehung gewürfelt | der Missionsbauer hat ihn hingestellt |
| Ohne Pause wird überall 5 s eingerechnet, auch bei Marker und Massenlage. Ebenso bei Nachzüglern einer schon geweckten Lage | so macht es das Fenster des Game Masters. 60 s still zu stehen passt nur zum Auffinden |
| Ohne Ziel treffen die Aktionen nur, was am Slot oder Layer hängt. An einem Auslöser muss das Ziel ausgefüllt sein, sonst eine Warnung | der Auslöser übergibt den, der ihn betritt. Das träfe Spieler und Patrouillen |
| Die Gruppen bekommen die höchste Wichtigkeit (`SCR_EAISpawnImportance.CRITICAL`) | sind zu viele KI aktiv, löscht das Spiel Figuren aus weniger wichtigen Gruppen (`SCR_AIGroup.c`:2876-2933) |
| Massenlagen halten auch Abstand zu Figuren, die erst noch entstehen | sonst lägen ein einzelner Marker und die Lage um ihn herum ineinander |
| "Gemischt" bleibt in der Liste, solange es gewählt ist, auch wenn inzwischen nur noch ein NPC lebt | sonst wäre es gewählt, aber nicht zu sehen |
| Aktionen an einem Auslöser stehen in "Trigger Actions", nicht in "Activation Actions" | letztere laufen schon beim Laden (`SCR_ScenarioFrameworkLayerBase.c`:1319-1326), gefunden in Probe 1 |
| Die Pause wählt man in der Workbench mit `NONE`, `DISTANCE`, `TREATMENT` (Nutzer, 01.01.2027), erklärt in der Feldbeschreibung. Das Fenster des Game Masters bleibt, wie es ist | die Workbench speichert den Text der Auswahl. Umformulierte Sätze schalteten die Pause in gespeicherten Missionen ohne Meldung ab (gefunden im Messlauf, MV4) |
| Boden und Wasser werden auch einen Meter um den Platz herum geprüft, in 16 Richtungen, mit höchstens 0,5 m Höhenunterschied (27 Grad). Ein Kasten von 2 m Breite darüber muss frei sein | im Geländelauf lag einer von 25 an einer Kante auf 38,5 Grad |
| MS3 mit 4 statt 5 Mitgliedern | eine Gruppe von 5 hat das Spiel in dieser Fraktion nicht |

Noch offen: Verwundete in Patrouillen des Spiels. Deren Spawner löscht weit entfernte Mitglieder samt Zustand (`SCR_AIGroup.c`, `ProximityDriven`). Das kommt in die Doku, geändert wird daran nichts.
