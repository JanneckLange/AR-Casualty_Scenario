# Mod-Plan: Casualty Scenario, Verwundete für die Massenlage (ACE)

Stand 31.12.2026. Schritt 1 ist gebaut, eine Probe von 6 min ist im Spiel gelaufen, der Messlauf steht aus. Alles andere ist Plan.
Grundlage: Skripte des Spiels, ACE Dev 1.5.44 (ACE Core Dev 1.5.45) und installierte Vorbilder auf diesem Rechner, dazu die ACE-Einstellungen der Missionen (`ace_einstellungen.txt`).
Alle Zeiten sind mit diesen Einstellungen gerechnet. Blutung, Gehirnschaden, Sättigung und Blutdruck der Rechnung sind an der Probe geprüft.

Teil A sagt, was die Mod kann. Teil B sagt, wie sie gebaut wird. Beide zusammen genügen für eine frische Sitzung.

---

# Teil A: Was die Mod kann

## 1. Ziel

Anrückende Truppen und Sanitäter finden zahlreiche Verletzte verschiedener Klassen vor und beginnen zu behandeln. Dazu gehören Tote und Verletzte, die beim Auffinden noch leben,
aber nicht mehr zu retten sind. Bis die Truppe eintrifft, bleibt der Zustand jedes Verletzten stehen.

## 2. Grundsätze (Vorgaben des Nutzers)

1. **ACE ist Pflicht** und rechnet alles. Die Mod setzt vorhandene Werte und stellt Menüs dafür bereit. Sie erfindet keine Verletzungen und keine Formeln.
2. **Für Spieler ändert sich nichts:** keine Anzeige, keine Behandlung, keine Bedienung.
3. **Server-Einstellungen dürfen überschrieben werden, aber nur an der einzelnen Figur** und nur bei Werten, die man an ihr sieht. Die Einstellungen der Mission und alle anderen
   Figuren bleiben unberührt. Welche Werte das sind, steht in Abschnitt 6.
4. **Alles geht auch per Skript.** Eine vorbereitete Mission läuft ohne Game Master, er kann aber jederzeit eingreifen.
5. Kein medizinischer Verlauf: keine Tourniquets und keine Medikamente aus der Vergangenheit.

## 3. Game Master

### 3.1 Rechtsklick -> "Verwundung ..."

Bei jedem NPC und jedem Spieler, auch bei mehreren zugleich.

| Bereich | Einstellbar | Standard |
|---|---|---|
| Vorlage | fertige Fälle aus Abschnitt 7 | keine |
| Wunden | 17 Körperteile und beide Leisten, je keine / leicht / mittel / schwer | wie vorgefunden |
| Blut | Füllstand in % | wie vorgefunden |
| Atmung | Pneumothorax in %, Spannungspneumothorax, Zunge verlegt, Erbrochenes | wie vorgefunden |
| Zustand | nach ACE / bewusstlos / wach halten; Schmerz; Herzstillstand; tot | nach ACE |
| Pause | nein / bis ein Spieler näher kommt / bis von Hand oder per Skript geweckt; Radius | nein; Radius 5 m |
| **Verlangsamung** | **aus / an**, dazu Faktor 2 bis 50 | **aus; Faktor 10, sobald sie an ist** |
| Nicht zu retten | aus / an, Frist nach dem Auffinden | aus; 5 bis 12 min, zufällig |
| Herzstillstand beim NPC | wie Server / Herzstillstand statt sofortigem Tod | wie Server |
| Weitere | vollständig heilen, jetzt wecken, vorhandene Regler für Blutungstempo, Erholung und Bewusstlosigkeit | - |

- Nur geänderte Felder werden geschrieben. Eine laufende Behandlung bleibt also erhalten.
- Eine Vorlage heilt zuerst alles und setzt dann ihren Fall. Sie schaltet die Pause auf 5 m ein, die Verlangsamung bleibt aus.
- Bei Spielerfiguren schaltet eine Vorlage keine Pause ein.

### 3.2 Was aus den normalen Optionen verschwindet (Namen sinngemäß)

- Rechtsklick: Heilen (nur bei Figuren, bei Fahrzeugen bleibt es), Bluten lassen, Blutung stoppen.
- Eigenschaften: Blut, eigene Medizinwerte, Bewusstlosigkeit, Blutungstempo, Erholung. Gesundheit blendet das Spiel schon selbst aus.
- Es bleiben Neutralisieren, "Schaden zulassen" und die weltweiten Einstellungen.

### 3.3 Zweites Info-Panel beim Überfahren

Neben dem vorhandenen Panel, nur für den Game Master und nur bei Verwundeten:

```
VERWUNDUNG              pausiert bis 5 m
Oberschenkel links   schwer    blutet stark
Unterarm rechts      leicht    verbunden
Kein Pneumothorax, Atemweg frei
Blut 75 %   HF 80   70 mmHg   SpO2 97 %
Wach        Verlangsamung x10
```

Es zeigt nur an. Zum Bearbeiten Rechtsklick. Das vorhandene Panel mit den ACE-Zeilen bleibt unverändert.

## 4. Pause

- In der Pause vergeht für diese Figur keine ACE-Zeit: kein Blutverlust, kein Gehirnschaden, keine Erholung, Kreislauf und Lunge stehen. Die ACE-Werte bleiben eingetragen.
- Kommt zum ersten Mal ein lebender Spieler in den Radius, läuft ACE ab dort weiter: normal, oder verlangsamt, wenn das an ist. Von selbst geht es nicht zurück in die Pause.
- Nicht geweckt wird durch die Kamera des Game Masters, den Verwundeten selbst und andere NPC. Eine Behandlung weckt immer.
- Der Abstand zählt räumlich, auch durch Wände und aus Fahrzeugen.
- Schüsse und Explosionen wirken auch in der Pause.
- Vor der Pause rechnet ACE Puls, Blutdruck und Sättigung kurz auf die Verletzung ein, das Blut steht dabei schon. So passen die Werte beim Auffinden.

## 5. Verlangsamung

Entscheidung des Nutzers vom 31.12.2026: ein Schalter, Standard **aus**. Ist er an, gilt **Faktor 10**. Beispiel: Oberschenkel schwer, 75 % Blut, ohne Hilfe tot nach 1:22 min, verlangsamt
nach 13:19 min.

- Sie wirkt auf alle Ursachen der Verschlechterung: Blutverlust, Pneumothorax, Erbrechen, sinkende Sättigung bei verlegtem Atemweg, Gehirnschaden.
- Sie wirkt nie auf die Behandlung: Verbände, Infusion, Medikamente, Wiederbelebung und Erholung laufen normal schnell. Ist der Atemweg frei, steigt die Sättigung normal.
- Die Anzeige für Sanitäter bleibt richtig: Eine schwere Blutung heißt weiter "schwer", das Blut sinkt nur langsamer.

Verworfen: der vorhandene Regler "Blutungstempo". Er wirkt nur auf Blut, ersetzt an der Figur die 1,15 des Servers, und eine schwere Wunde erscheint den Sanitätern als "leichte Blutung".

## 6. Einstellungen der Missionen und was die Figur überschreiben darf

| Einstellung | Wert | Folge | An der Figur überschreibbar |
|---|---|---|---|
| `m_bCardiacArrestForAIEnabled` | 0 | NPC stirbt sofort beim Herzstillstand, keine Wiederbelebung möglich | ja, Feld "Herzstillstand beim NPC" |
| `m_fBleedingRateScale` | 1,15 | 15 % schnellere Blutung | ja, über die Verlangsamung |
| Pneumothorax je Minute | 70 %, Schritt 22 %, Ende bei 85 % | schneller als ACE-Standard | ja, über die Verlangsamung |
| Gehirnschaden bei Herzstillstand | 0,333 je Sekunde nach 10 s | im Spiel wirkt die Hälfte, weil die Gehirnzone Hypoxie nur mit Faktor 0,5 annimmt (gemessen 31.12.2026): tot nach 10:11 min | ja, über die Verlangsamung |
| `m_fBloodRegenScale` | 0 | Blut kommt nur per Infusion zurück | nein |
| `m_bInstantUnconOnMassiveBleeding` | 1 | Hals und Leiste: sofort bewusstlos | nein |
| `m_bSecondChanceForAIEnabled` | 0 | zerstörte Zone an Kopf, Brust oder Bauch tötet den NPC | nein, Wunden lassen mindestens 10 % der Zone stehen |
| Wiederbelebung, Defibrillator, Medikamente, Verbände | - | Sache der Sanitäter | nein |
| SpO2-Schwellen `m_fSpO2` (instabil, kritisch, Herzstillstand) | fehlen in `ace_einstellungen.txt` | sie gelten dann als 0 statt 85 / 75 / 65 (im Spiel ausgelesen 31.12.2026): Sinkende Sättigung macht niemanden bewusstlos oder tot, bei 71 % ist die Figur noch "stabil" | nein |

## 7. Vorlagen

Liste in einer Konfigurationsdatei, frei änderbar, auch die Namen der Klassen. "Tot nach" gilt ab dem Wecken, ohne Hilfe, für NPC mit den Einstellungen aus Abschnitt 6. Im Spiel gemessen ist bisher nur die erste Zeile (31.12.2026), die übrigen sind gerechnet.

| Klasse | Fall | Beim Auffinden | Tot nach, normal | Tot nach, x10 |
|---|---|---|---|---|
| T1 | Oberschenkel schwer, Blut 75 % | wach, HF 80, 70 mmHg | 1:22 min | 13:19 min |
| T1 | Bauch schwer, Arm mittel, Blut 60 % | wach, 56 mmHg | 0:30 min | 4:38 min |
| T1 | Bauch mittel, Blut 75 % | wach, 70 mmHg | 1:40 min | 16:18 min |
| T1 | Leiste, Blut 90 % | bewusstlos | 0:27 min | 3:58 min |
| T1 | Spannungspneumothorax 22 %, Brust mittel, Blut 85 % | wach, HF 88, 40 mmHg | 1:34 min | 15:07 min |
| T1 | Atemweg verlegt, Kopf mittel, Blut 85 % | bewusstlos, atmet nicht | 6:35 min | 1:05 h |
| T2 | Pneumothorax 22 %, Brust leicht, Blut 90 % | wach, HF 88 | 4:17 min | 42:35 min |
| T2 | Unterschenkel und Unterarm mittel, Blut 85 % | wach, 79 mmHg | 2:00 min | 19:38 min |
| T3 | Unterarm leicht, Blut 100 % | wach, unauffällig | 9:53 min | 1:38 h |
| T3 | Hand leicht, Blut 100 % | wach, unauffällig | 16:27 min | 2:44 h |
| Nicht zu retten | innere Blutung: Blut 35 %, keine offene Wunde | bewusstlos, HF 177, 72 mmHg | Frist, 5 bis 12 min | Frist, unverändert |
| Tot | beliebige Wunden | tot | - | - |

- **Nicht zu retten:** Mit 35 % Blut wäre er nach ACE-Regeln per Infusion zu retten. Deshalb löst die Mod nach Ablauf der Frist den Herzstillstand von ACE aus. Beim NPC ist das der Tod.
  Ist an der Figur "Herzstillstand statt Tod" gewählt, setzt sie vorher das Gehirn auf fast 0. Gelingt trotzdem eine Wiederbelebung, löst sie den Herzstillstand erneut aus.
- **Tote:** Das Spiel räumt Leichen nach 10 Minuten weg. Unsere Toten werden davon ausgenommen.
- Bei Pneumothorax sind die Zeiten Mittelwerte, ACE würfelt dort je Minute.
- Beim verlegten Atemweg fehlen in den Missionen die SpO2-Schwellen (Abschnitt 6): Er stirbt an der Kopfwunde, ohne Wunde gar nicht. Mit den Schwellen von ACE wären es 5:30 min, verlangsamt 55 min.
- Wer nur bewusstlos gesetzt ist, kann nach ACE-Regeln von selbst wieder aufwachen. Das ist gewollt.

## 8. Vorbereitete Mission

Alles läuft auf dem Server und mit denselben Einstellungen wie im Menü.

1. **Marker in der Workbench, ohne Skript.**
   - "Verwundeter": Figur, Vorlage oder eigene Werte, Pause, Verlangsamung. Er kann auch eine schon platzierte Figur nehmen.
   - "Massenlage": Fläche, Anzahl und Mischung, etwa 4x T1, 6x T2, 10x T3, 2 nicht zu retten, 3 Tote. Die Figuren erscheinen nacheinander, nicht alle auf einmal.
2. **Scenario Framework:** Aktionen "Verwundung setzen" und "Wecken" in der vorhandenen Sanitätsaktion des Spiels, etwa nach einem Auslöser.
3. **Skript.** Gebaut sind bisher `Setze` (hier noch `Anwenden`), `Pausiere(figur)`, `Wecke`, `SetzeZeitfaktor` und `IstPausiert`, beschrieben in `docs/skript.md`. Das Ziel:

```
EV_Verwundung v = EV_Verwundung.AusVorlage("T1_Oberschenkel");
v.SetzeWunde("LThigh", EV_ESchwere.SCHWER);
v.SetzePneumothorax(0.22, false);
v.SetzePause(EV_EPause.BIS_SPIELER, 5);
v.SetzeVerlangsamung(true);                    // Faktor 10; SetzeVerlangsamung(true, 20) für einen anderen

EV_Verwundete.Anwenden(figur, v);              // NPC oder Spieler
EV_Verwundete.Spawne(prefab, position, v);
EV_Verwundete.Pausiere(figur, EV_EPause.BIS_HAND);
EV_Verwundete.Wecke(figur);
EV_Verwundete.GetOnGeweckt().Insert(...);      // Figur und auslösender Spieler
EV_Verwundete.GetOnGestorben().Insert(...);
```

Der Game Master sieht diese Figuren im Panel wie selbst gesetzte und kann sie ändern, wecken oder wieder pausieren.

---

# Teil B: Wie sie gebaut wird

## 9. Rahmen

- Eigene Mod, getrennt von `NDS_Schilder`. Name „Casualty Scenario“ (Nutzer 31.12.2026), Kürzel im Code `EV_`.
- Keine Änderung an Figuren-Prefabs, nur `modded class`. So geht jede Fraktion und jede Uniform.
- Fremde Mods sind nur Vorbild, ihr Code wird nicht übernommen.

| Abhängigkeit | Kennung |
|---|---|
| Grundspiel | 58D0FB3206B6F859 |
| ACE Core | 65AD7D0D9941A380 |
| ACE Medical Core | 6586079789278413 |
| ACE Medical Circulation | 65AD7D4F994EA327 |
| ACE Medical Breathing | 671F73D99978B4F2 |
| ACE Medical Hitzones (nicht zwingend) | 65B343F799FB521B |

Ohne Hitzones fehlt nur die Leiste. Die Schlagader deshalb über den Zonennamen suchen (`ACE_Medical_LFemoralArtery`, `ACE_Medical_RFemoralArtery`), nie über die Klasse, und das Feld ausblenden, wenn es sie nicht gibt.
Das sind die Ausgaben mit "Dev" im Namen. Entscheidung des Nutzers vom 31.12.2026: "wir nutzen dev". Die Release-Ausgabe hat andere Kennungen und wird nicht unterstützt.

```
Scripts/Game/EV/Kern/        EV_Verwundung (Daten), EV_Verwundete (Aufrufe), EV_VerwundeteSystem (Abstand, Fristen)
Scripts/Game/EV/Ace/         die modded classes aus Abschnitt 11
Scripts/Game/EV/Editor/      Kontextaktion, Attribute, Ausblenden, Panel
Scripts/Game/EV/Mission/     Marker, Szenario-Aktionen
Configs/EV/Vorlagen.conf     Fälle
Configs/Editor/...           Ergänzung von AttributeLists/Edit.conf und ActionLists/Context/TempEdit.conf
UI/layouts/EV/               zweites Panel
Prefabs/EV/                  Marker "Verwundeter" und "Massenlage"
```

## 10. Zustand setzen (nur Server)

Reihenfolge: anhalten -> heilen (nur bei Vorlage) -> Wunden -> Blut -> Pneumothorax -> Bewusstsein -> einrechnen lassen -> Atemweg -> Pause oder loslaufen.

- Zuerst anhalten: ACE würfelt beim Pneumothorax und beim Erbrechen sofort nach dem Anmelden, nicht erst nach einer Minute.
- Der Atemweg kommt zuletzt und wird immer ausdrücklich gesetzt, auch auf frei: Fällt eine Figur auf den Rücken, würfelt ACE ihn neu (30 % in den Missionen) und überschreibt unseren Wert.

| Was | Aufruf |
|---|---|
| Heilen | `FullHeal()` |
| Wunde | `GetHitZoneByName(name).SetHealthScaled(x)`, dann `AddBleedingEffectOnHitZone(zone)`; leicht 0,8, mittel 0,6, schwer 0,3 |
| Leiste | Schlagader-Zone auf 0,5 setzen. ACE lässt sie dann über `Hips` bluten. Ein Tourniquet hilft dort nicht. |
| Blut | `GetBloodHitZone().SetHealthScaled(x)` |
| Pneumothorax | `ACE_Medical_VitalsComponent.SetPneumothoraxScale(x)`, `SetHasTensionPneumothorax(b)`. Nur `SetPneumothoraxScale` meldet die Figur beim ACE-System an, ein Spannungspneumothorax braucht deshalb immer auch einen Wert über 0 |
| Atemweg | `SetIsAirwayObstructed(b)` Zunge, `SetIsAirwayOccluded(b)` Erbrochenes |
| Bewusstlos | `GetResilienceHitZone().SetHealthScaled(0)` und `UpdateConsciousness()` |
| Wach halten | eigenes Kennzeichen, `ShouldBeUnconscious()` liefert dann `false`. `SetPermitUnconsciousness(false, true)` wirkt mit ACE nicht: ACE ersetzt `UpdateConsciousness()` und fragt den Wert nicht ab |
| Schmerz, Gehirn | `ACE_Medical_GetPainHitZone()`, `ACE_Medical_GetBrainHitZone()`, je `SetHealthScaled` |
| Herzstillstand | `SetVitalStateID(ACE_Medical_EVitalStateID.CARDIAC_ARREST)`. Wirkt erst beim nächsten Takt des Zustandsautomaten, also nicht in der Pause |
| Tot | `Kill(GetInstigator())`, dann `SCR_GarbageSystem.GetByEntityWorld(e).UpdateBlacklist(e, true)` |

- Zonen: `Head Neck Chest Abdomen Hips LArm RArm LForearm RForearm LHand RHand LThigh RThigh LCalf RCalf LFoot RFoot`. "LeftArm" gibt es nicht.
- Zonen nie auf 0 setzen, sonst stirbt der NPC (Abschnitt 6).
- Blut unter etwa 26 % führt über den Puls (mehr als 220) sofort zum Herzstillstand. Ein Lebender braucht mindestens 27 %, im Menü 30 %.
- Blutung in ACE je Sekunde: 0,325 x Höchstwert der Zone x (1 - Zustand), bezogen auf 3000 Blutpunkte, dazu die 1,15 des Servers. Höchstwerte: Brust, Bauch, Hüfte 100, Oberarm und Oberschenkel 70, Unterarm und Unterschenkel 50, Kopf, Hand und Fuß 30.
  Voll zerstört also 32,5 / 22,75 / 16,25 / 9,75. Hals 125, Leistenschlagader 200. Oberschenkel und Unterarm sind im Spiel gemessen, die übrigen aus den Prefabs gelesen.

## 11. Pause und Verlangsamung

Je Figur ein Zeitfaktor `f`: 0 = Pause, 1/10 = verlangsamt, 1 = normal. Er liegt als `RplProp` an `SCR_CharacterDamageManagerComponent`, weil Schadenseffekte auch auf Clients laufen könnten.
Ohne Eintrag ist `f` = 1, und der ACE-Code läuft unverändert.

| Klasse (modded) | Stelle | Pause | Verlangsamt |
|---|---|---|---|
| `SCR_CharacterDamageManagerComponent` | eigener Aufruf zum Anhalten und `OnDamageEffectAdded(dmgEffect)` | alle fortlaufenden Effekte mit `SetActive(false)` anhalten, auch neu hinzukommende; beim Wecken nur die selbst angehaltenen wieder an | - |
| `ACE_Medical_BloodLossDamageEffect` | `EOnFrame(timeSlice, mgr)` | nicht ausführen | `super` mit `timeSlice * f` |
| `ACE_Medical_CardiacArrestDamageEffect` | `EOnFrame(timeSlice, mgr)` | nicht ausführen | `super` mit `timeSlice * f` |
| `ACE_Medical_PneumothoraxJob` | `OnUpdate(timeSlice)` | nicht ausführen | `f` aufsummieren, nur bei 1 `super` aufrufen (jeder zehnte Takt zählt) |
| `ACE_Medical_VomitJob` | `OnUpdate(timeSlice)` | nicht ausführen | wie Pneumothorax |
| `ACE_Medical_VitalStateMachine` | `OnUpdate(timeSlice)` | nicht ausführen | nur bei verlegtem Atemweg und nicht bei Herzstillstand oder Wiederbelebung: `timeSlice * f`, sonst normal |
| `ACE_Medical_CardiacArrestState` | `OnEnter(context)` | - | Feld "Herzstillstand beim NPC": Schalter `m_bCardiacArrestForAIEnabled` nur während des `super`-Aufrufs auf 1, danach zurück |

- ACE führt je Figur einen eigenen Auftrag und merkt sich die Zeit auch bei übersprungenem Takt. Nach dem Wecken gibt es deshalb keinen Nachhol-Sprung.
- `SetActive` ist der Pausenschalter des Spiels für fortlaufende Effekte (das Tourniquet benutzt ihn). Er hält auch deren Uhren an: Eine Infusion läuft in der Pause nicht ab, und die Wartezeit der Erholung läuft nicht weiter.
  Ausweg, falls er nicht wirkt wie beschrieben: den Schaden in `HijackDamageHandling` verwerfen. Dann laufen diese Uhren weiter.
- Nicht `Unregister`/`Register` benutzen: Das legt den Zustand neu an und beginnt bei "stabil".
- Der ACE-Zustandsautomat rechnet jede Sekunde, der Pneumothorax jede Minute, und zwar für alle Betroffenen im selben Takt (gemessen).
- Einrechnen vor der Pause: Alles steht, nur der Zustandsautomat läuft etwa 60 s normal, dann steht auch er. Der Atemweg wird so lange frei gehalten und erst am Ende verlegt, sonst sinkt die Sättigung schon. Mindestens 5 s, weil ACE ihn beim Umfallen neu würfelt.
- Nach den Skripten laufen in der Pause weiter: die Sperrzeit nach dem Erbrechen, das Abklingen von Medikamenten und das Blut auf der Kleidung. Das Blut auf der Kleidung wird in Schritt 2 gelöst.
- `EV_VerwundeteSystem` (`GameSystem`, nur Server): viermal je Sekunde Abstand der pausierten Figuren zu lebenden Spielerfiguren, dazu die Fristen. Liste nur aus eingetragenen Figuren.
- Behandlung weckt: beim Anlegen eines Verbandes, Tourniquets, einer Infusion oder eines Medikaments und beim Beginn der Wiederbelebung.

## 12. Game-Master-Oberfläche

| Teil | Weg |
|---|---|
| Eintrag "Verwundung ..." | neue Kontextaktion in `TempEdit.conf`, abgeleitet von `SCR_SelectedEntitiesContextAction`; nur bei `EEditableEntityType.CHARACTER`. In der Spielerliste liefert `SCR_EditablePlayerDelegateComponent` die Figur. |
| Fenster | vorhandenes Eigenschaftenfenster ein zweites Mal: `SCR_AttributesManagerEditorComponent` bekommt einen Modus. Aktion meldet den Modus an den Server, dann `StartEditing(items)`. `GetVariables` filtert nach `super`: im Modus nur unsere Attribute, sonst nie. |
| Felder | eigene Attribute mit `ReadVariable`, `WriteVariable`. Wunden über **eine** Klasse mit Zonenname, abgeleitet von `SCR_BaseDuplicatableEditorAttribute`. Vorlage und Schalter wirken über `UpdateInterlinkedVariables` auf die anderen Felder. |
| Ausblenden | `SCR_BloodEditorAttribute`, `SCR_OverrideCharacterMedicalEditorAttribute`, `SCR_CharUnconsciousnessEditorAttribute`, `SCR_CharBleedingEditorAttribute`, `SCR_CharRegenEditorAttribute`: `ReadVariable` gibt `null`. `SCR_BleedCharacterContextAction`, `SCR_RemoveBleedCharacterContextAction`: `CanBeShown` gibt `false`. `SCR_HealEntitiesContextAction` nur bei Figuren. |
| Zweites Panel | `SCR_TooltipManagerEditorUIComponent`: nach `SetInfo` ein zweites Widget neben dem ersten, weg in `ResetInfo`, aktualisieren in `OnMenuUpdate`. Zwei Einträge gleicher Art in der Konfiguration gehen nicht, das Spiel räumt nur einen weg. |
| Daten fürs Panel | Am Client vorhanden: Atemweg, Pneumothorax, ACE-Zustand. Puls und Blutdruck fragt ACE schon über `ACE_Medical_NetworkComponent` ab. Übriges (SpO2, Pause, Frist, genauer Blutstand) einmal je Sekunde vom Server, nur solange die Maus darüber steht. |
| Rechte | Der Server prüft bei jeder Anfrage, ob der Spieler wirklich Game Master ist (Editor nicht eingeschränkt, Bearbeitungsmodus). |

Damit sind Mehrfachauswahl, Gamepad und Netzwerk des Fensters schon vorhanden. `GameMasterEnhanced` überschreibt nur `ConfirmEditing` und verträgt sich damit.

## 13. Marker und Szenario-Aktionen

- Marker: unsichtbare Entity mit den Feldern aus 3.1, arbeitet beim Missionsstart auf dem Server. Symbol nur in der Workbench.
- Spawnen: Figur stehend setzen, umfallen lassen, Wunden etwa 1 s nach dem Liegen, nächste Figur nach 1 bis 3 s. Liegend gespawnte Figuren hängen lange (Erfahrung aus MASCAS Trainer Plus).
- Szenario-Aktionen: abgeleitet von `SCR_ScenarioFrameworkMedicalAction`, eingesetzt in `SCR_ScenarioFrameworkActionMedical`.
- KI: Bei Bewusstlosen schaltet das Spiel die KI selbst ab. Bei wachen Verwundeten `DeactivateAI()` und liegen lassen. Wacht jemand auf, schaltet das Spiel sie wieder ein: in `OnLifeStateChanged` abfangen.

## 14. Schritte

| Schritt | Inhalt | Fertig, wenn |
|---|---|---|
| 1 Kern messen | Setzen, Pause, Verlangsamung nur per Skript, ohne Menü | drei NPC mit Oberschenkel schwer und Blut 75 %: normal tot nach rund 1:20 min, x10 nach rund 13 min, pausiert nach 15 min unverändert und danach wie normal |
| 2 Fälle | alle Vorlagen, nicht zu retten, Tote, KI und Haltung, wach halten, Wecken durch Abstand und Behandlung | jede Zeile aus Abschnitt 7 einmal gemessen, Tabelle berichtigt |
| 3 Oberfläche | Fenster, Ausblenden, Panel | jede Einstellung aus 3.1 wirkt an NPC und Spieler, alte Einträge weg |
| 4 Mission | Marker, Szenario-Aktionen, Beispielwelt mit 25 Verletzten | Welt läuft ohne Game Master, Eingriff geht |
| 5 Mehrspieler | zwei Spieler, später Beitretende, Dedicated Server, eure ganze Mod-Liste | braucht den Nutzer |

Stimmt die Messung in Schritt 1 nicht mit der Rechnung überein, zuerst diesen Plan ändern.
Hochgeladen wird nur mit dem Ja des Nutzers.

## 15. Noch nicht geprüft

- Ob die Effekte auch auf Clients rechnen. In der Workbench wirken Pause und Verlangsamung wie gelesen (`schritte/1_kern/messung.md`).
- `Pausiere`, `SetzeZeitfaktor`, `IstPausiert`, vorher heilen, Schmerz, Spannungspneumothorax und Erbrochenes: gebaut, im Messlauf aber nicht benutzt. Mit Schritt 2 messen.
- Wache Verwundete: ob sie ruhig liegen bleiben und Kameraden sie nicht von selbst verbinden.
- Blut auf der Kleidung: nimmt in der Pause nach dem Skript weiter zu (Abschnitt 11). Offen ist, was später Beitretende sehen.
- Erholung der Resilienz: steht in der Pause (gemessen, 15 min). Nach dem Wecken wacht ein nur Bewusstloser nach rund 2:15 min auf.
- `SetActive(false)` hält alle Effekte an, auch in der Pause neu hinzugekommene Wunden und Infusionen (gemessen, 15 min Pause).
- Halber Gehirnschaden: geklärt, Faktor 0,5 der Gehirnzone für Hypoxie (im Spiel ausgelesen). In Skripten und Prefabs von ACE steht er nicht, ein Update kann ihn ändern.
- SpO2-Schwellen der Missionen (Abschnitt 6): Der Nutzer hat außer `ace_einstellungen.txt` keine weiteren Einstellungen (31.12.2026). Es ist also davon auszugehen, dass sie fehlen. Dann gelten sie als 0: Eine Figur mit verlegtem Atemweg blieb auch unter 65 % "stabil" (gemessen).
- `Math.Pow(x, 2/3)` in ACE (Durchblutung bei Pneumothorax): `2/3` wird als Kommazahl gerechnet (Probe: `Pow(0.5, 2/3)` = 0,63). Die Rechnung hatte das richtig.
- Defibrillator-Mod (`m_ACE_Medical_Defibrillation`): auf diesem Rechner nicht installiert, nicht gelesen. Betrifft Spieler und NPC mit "Herzstillstand statt Tod".
- Zusammenspiel mit NIRE Advanced GM (greift in `HijackDamageHandling` ein, das brauchen wir nur im Ausweg) und Advanced Medical Interface.
- Speichern und Laden einer Game-Master-Sitzung.
- ACE als Abhängigkeit in der Workbench: geladen und geprüft am 31.12.2026 (ACE Dev, `mod/` und `mod-test/` stehen im Log unter "Loaded addons"). Von selbst sucht sie nicht im Ordner der installierten Mods, `ev wb start` gibt ihn deshalb mit `-addonsDir` an (V01).
- Das getrennte Test-Addon (`mod-test/`) lädt die Mod als Abhängigkeit, geprüft am 31.12.2026.
- Nach jedem ACE-Update die sieben Klassen aus Abschnitt 11 ansehen.

## 16. Vorbilder

- **MASCAS Trainer Plus** (684B2E4B5C7A1ECA): Klassen, Fälle, Ablauf beim Spawnen, Setzer von ACE.
- **NIRE Advanced GM:** Rechtsklick öffnet ein eigenes Fenster für NPC und Spieler.
- **BCM Casualty Simulator** (6A15B0C0D1E2F301): Wunden nach Körperteil und Schwere. Benutzt Zonennamen, die es nicht gibt, Arme und Beine bluten dort vermutlich nicht.
- Pause bis zur Annäherung, Verlangsamung je Figur und ein Menü am einzelnen NPC habe ich in keiner gefunden.

Hilfsdateien: ausgelesene Skripte in `.wz/ace/` und `.wz/spiel/` (nur auf diesem Rechner, nicht im Git, 31.12.2026 bytegleich mit den installierten Paketen).
Rechenmodell `werkzeug/modell/verlauf.mjs`, Zeiten der Vorlagen `node werkzeug/ev.mjs verlauf`.
