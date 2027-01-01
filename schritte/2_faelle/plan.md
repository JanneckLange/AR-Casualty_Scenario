# Plan Schritt 2: Fälle

Stand 31.12.2026, zweite Fassung nach den Vorgaben des Nutzers (Mod-Plan, Abschnitt 2, Punkte 6 bis 9). Noch nichts gebaut. Alle Signaturen stehen so in den Skripten von ACE Dev 1.5.44 (Core 1.5.45) und des Spiels 1.9.0.42. Was im Spiel nicht gemessen ist, steht in Abschnitt 8.

## 1. Ziel

Ein Aufruf mit dem Namen einer Vorlage macht aus einem NPC einen fertigen Verwundeten oder Toten, der liegen bleibt und dessen Zustand eingefroren ist. Kommt ein Spieler nahe oder behandelt er ihn, läuft ACE normal weiter. Wie es ausgeht, entscheiden nur ACE und die Behandlung.

**Fertig, wenn:** jede Zeile aus Abschnitt 7 des Mod-Plans einmal gemessen, Tabelle berichtigt.

**Nicht in diesem Schritt:** Fenster und Panel des Game Masters (Schritt 3), Marker, Massenlage mit einstellbarer Verteilung, `Spawne` und Szenario-Aktionen (Schritt 4), Mehrspieler (Schritt 5).

## 2. Was sich am Verhalten entscheidet

| Punkt | Festlegung | Warum |
|---|---|---|
| Was die Mod setzt | Wunden, bisheriger Blutverlust, Pneumothorax, verlegter Atemweg, Bewusstlosigkeit, Schmerz | das setzt ACE nach einem Treffer auch selbst und rechnet es danach allein weiter |
| Herzstillstand und "Herzstillstand statt Tod" | in Schritt 1 gebaut, wird wieder ausgebaut | es ändert die Regeln für eine Figur, statt sie zu verletzen. Folge: In den Missionen stirbt ein NPC beim Herzstillstand sofort, wie ohne die Mod. Retten geht nur vorher |
| Schwerster Fall (T4) | fünf Wunden und Spannungspneumothorax, keine Frist, kein Schalter | stirbt ohne Hilfe nach 0:52 min, ist mit sofortiger Hilfe zu retten |
| Offene Leistenschlagader | entfällt, dafür "Hüfte schwer" | sie tötet in ACE selbst bei vollem Blut nach rund 0:31 min, die 45 s sind damit nicht zu halten |
| KI-Kameraden | behandeln unsere Verwundeten nicht von selbst. Ein ausdrücklicher Befehl geht weiter | sonst weckt ein NPC sie, bevor die Truppe da ist |
| Feindliche NPC | schießen auf wache Verwundete wie auf jeden anderen, Bewusstlose gelten dem Spiel als entwaffnet | keine Änderung am Spiel, steht in den Grenzen |

## 3. Dateien

`mod/`

| Datei | Klasse | Aufgabe |
|---|---|---|
| `Configs/EV/Vorlagen.conf` | `EV_VorlagenListe` | die 12 Fälle, frei änderbar: Kennung, Titel, Klasse, Wunden, Werte |
| `Configs/Systems/ChimeraSystemsConfig.conf` | - | trägt `EV_VerwundeteSystem` ein. `.meta` mit der Kennung des Originals `{86E953538A28A98D}`, damit sie ergänzt statt ersetzt |
| `Scripts/Game/EV/Kern/EV_Vorlagen.c` | `EV_VorlagenListe`, `EV_Vorlage`, `EV_VorlagenWunde` | Klassen der Vorlagendatei, einmal geladen über `SCR_ConfigHelperT<EV_VorlagenListe>.GetConfigObject` |
| `Scripts/Game/EV/Kern/EV_Verwundung.c` | `EV_Verwundung` | neu: `AusVorlage(kennung)`, `m_fWeckRadiusM`, `m_bTot`. Weg: `m_bHerzstillstand`, `m_bHerzstillstandStattTod` |
| `Scripts/Game/EV/Kern/EV_Verwundete.c` | `EV_Verwundete` (ergänzt) | neu: `Pausiere(figur, weckRadius)`, `IstVerwundeter(figur)`, `GetOnGeweckt()`, `GetOnGestorben()` |
| `Scripts/Game/EV/Kern/EV_VerwundeteSystem.c` | `EV_VerwundeteSystem : GameSystem` | nur Server, viermal je Sekunde: Abstand zu Spielern. Schaltet sich ab, wenn niemand eingetragen ist |
| `Scripts/Game/EV/Ace/EV_Schadensverwaltung.c` | modded `SCR_CharacterDamageManagerComponent` (ergänzt) | Tote, Heilen durch andere, Eintrag löschen, Tod melden, Warnung unter 45 s |
| `Scripts/Game/EV/Ace/EV_Behandlung.c` | sechs kleine modded classes | Behandlung weckt |
| `Scripts/Game/EV/Ace/EV_Medikamente.c` | modded `ACE_Medical_Medication_SimulationJob`, `ACE_Medical_Dose` | Medikamente stehen in der Pause |
| `Scripts/Game/EV/Ace/EV_Erbrechen.c` | modded `ACE_Medical_VomitJob` (ergänzt) | Sperrzeit nach dem Erbrechen steht in der Pause |
| `Scripts/Game/EV/Ace/EV_Herzstillstand.c` | - | **wird gelöscht** |
| `Scripts/Game/EV/Spiel/EV_Kleidung.c` | modded `SCR_BloodOnClothesSystem` | Kleidung wird in der Pause nicht weiter blutig |
| `Scripts/Game/EV/Spiel/EV_Ki.c` | modded `SCR_ChimeraAIAgent`, `SCR_AIInfoReaction_Wounded` | KI bleibt aus, Kameraden bleiben weg |

`mod-test/` und Werkzeug

| Datei | Aufgabe |
|---|---|
| `Scripts/Game/EV_Test/EV_Messfigur.c` | Figur mit Zeitplan und Messzeile, aus `EV_Messlauf.c` herausgelöst |
| `Scripts/Game/EV_Test/EV_Messlauf2.c` | neuer Lauf mit den Fällen aus Abschnitt 6 |
| `Scripts/Game/EV_Test/EV_Messlauf.c` | bleibt als Gegenprobe. Die vier Fälle mit den ausgebauten Feldern (P7, V4, K6, N2) entfallen, ihre Ergebnisse stehen in `1_kern/messung.md` |
| `Worlds/EV/EV_Messwelt_Layers/default.layer` | Auswahl des Laufs: Probe, Messlauf, Langlauf |
| `werkzeug/modell/vorlagen.mjs` | liest künftig `Vorlagen.conf` selbst. So meldet `ev test` jeden Fall unter 45 s, auch nach einer Änderung an der Datei |

**Ablauf einer Vorlage:** vorher heilen, Pause an, Radius 5 m, Tempo normal. Bei Spielerfiguren bleibt die Pause aus (Mod-Plan, 3.1).

## 4. Eingriffe in fremde Klassen

`CDM` = `scripts/Game/Components/Damage/SCR_CharacterDamageManagerComponent.c` des Spiels, `CI`, `BR`, `KO` wie im Plan von Schritt 1.

**Ohne Eintrag an der Figur** ruft jede Methode nur `super` mit unveränderten Werten auf.

| Klasse, Methode | Fundstelle | Mit Eintrag |
|---|---|---|
| `SCR_CharacterDamageManagerComponent`: `override void FullHeal(bool ignoreHealingDOT = true)` | `CDM`:684, ACE `CI` und Medication | von außen gerufen (Game Master, Tutorial): zuerst unseren Eintrag löschen, dann `super`. Der eigene Aufruf in `EV_Setze` setzt vorher einen Merker |
| dieselbe: `protected void ACE_Medical_OnKilled()` | `KO` @ACE_Medical_Core/.../CDM:65 | Eintrag löschen, `GetOnGestorben` auslösen. Nicht bei Figuren, die als Tote gesetzt wurden |
| dieselbe: `void AddBloodToClothes(notnull SCR_CharacterHitZone hitZone, float immediateBloodEffect)` | `CDM`:625 | in der Pause nichts tun, wenn der Aufruf vom Takt des Systems kommt. Treffer färben weiter |
| `SCR_BloodOnClothesSystem`: `override void OnUpdatePoint(WorldUpdatePointArgs args)` | `scripts/Game/Systems/SCR_BloodOnClothesSystem.c`:29 | setzt nur einen Merker um `super`, daran erkennt `AddBloodToClothes` den Takt |
| `ACE_Medical_Medication_SimulationJob`: `override void OnUpdate(float timeSlice)` | `CI` ACE_Medical_Medication/Jobs/..._SimulationJob.c:15 | in der Pause nicht ausführen |
| `ACE_Medical_Dose`: Feld `protected int m_iAdministrationTimeMS` | `CI` ACE_Medical_Medication/Components/Gadgets/Dose/ACE_Medical_Dose.c:7 | neue Methode `EV_Verschiebe(int ms)`. Beim Wecken für jede Gabe aus `GetMedications` um die Dauer der Pause, höchstens bis "gerade eben gegeben". ACE rechnet hier mit echter Zeit (`System.GetTickCount`), wir auch |
| `ACE_Medical_VomitJob`: `override void OnUpdate(float timeSlice)` | `BR` Jobs/ACE_Medical_VomitJob.c:16, Feld `m_fNextVomitUpdateTime` in `BR` FSM/ACE_Medical_CharacterContext.c:10 | schon in Schritt 1 angehalten. Neu: die gestandene Zeit aufsummieren und beim ersten Takt danach auf `m_fNextVomitUpdateTime` schlagen. Auf einen Takt (1 min) genau |
| `SCR_ConsumableItemComponent`: `void ApplyItemEffect(IEntity target, IEntity user, ItemUseParameters animParams, IEntity item, bool deleteItem = true)` | `scripts/Game/Components/Gadgets/SCR_ConsumableItemComponent.c`:32 | Server und Wirkung auf die Gesundheit (`SCR_ConsumableEffectHealthItems`): wecken, dann `super`. Deckt Verband, Tourniquet, Kochsalz, Injektoren, Riechsalz, Pflaster, Nadel, Tubus, Maske ab |
| `SCR_HealSupportStationComponent`: `override void OnExecutedServer(notnull IEntity actionOwner, notnull IEntity actionUser, notnull SCR_BaseUseSupportStationAction action)` | `.../SupportStation/SCR_HealSupportStationComponent.c`:91 | wecken, dann `super`. Medical Kit und Heilstationen |
| `ACE_Medical_VitalsComponent`: `void SetIsCPRPerformed(bool isPerformed)` | `CI` Components/ACE_Medical_VitalsComponent.c:72 | bei `true` wecken, dann `super` |
| `ACE_Medical_ClearVomitAction`, `ACE_Medical_TiltHeadUserAction`, `ACE_Medical_RepositionUserAction`: `override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)` | `BR` UserActions :40 und :50, `KO` ACE_Medical_Reposition :53 | wecken, dann `super` |
| `SCR_ChimeraAIAgent`: `void OnLifeStateChanged(ECharacterLifeState previousLifeState, ECharacterLifeState newLifeState)` | `scripts/Game/AI/SCR_ChimeraAIAgent.c`:97 | `super`, danach bei `ALIVE` die KI wieder abschalten |
| `SCR_AIInfoReaction_Wounded`: `override void PerformReaction(notnull SCR_AIGroupUtilityComponent utility, SCR_AIMessageBase message)` | `scripts/Game/AI/Reaction/SCR_AIInfoReaction.c`:49 | Verwundeter mit unserem Eintrag: nichts tun |

Der Eingriff in `ACE_Medical_CardiacArrestState.OnEnter` aus Schritt 1 entfällt.

**Wecken steht immer vor `super`.** Sonst hält `OnDamageEffectAdded` die neue Infusion sofort wieder an.

**Tote:** Wunden wie bei jedem anderen, dann `SCR_GarbageSystem.GetByEntityWorld(e).UpdateBlacklist(e, true)`, dann `Kill(GetInstigator())`. Kein Einrechnen, keine Pause.

**Warnung unter 45 s:** Nach dem Einrechnen fragt die Mod ACE nach der Blutung (`GetTotalBleedingAmount()` der Blutzone, stimmt auch in der Pause: gemessen in Schritt 1) und teilt das Blut darüber: bis 27 %, mit Spannungspneumothorax bis 40 %. Reicht es keine 45 s, steht eine Warnung im Log. Am Verletzten ändert sich nichts.

**KI und Haltung:** nur bei NPC. `SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOPRONE)`, dann `AIControlComponent.DeactivateAI()`. Wird der Eintrag durch Heilen gelöscht, schaltet die Mod nur eine KI wieder ein, die sie selbst abgeschaltet hat.

**Abstand:** `PlayerManager.GetPlayers`, `GetPlayerControlledEntity`, `GetLifeState() == ALIVE`, Position aus `GetWorldTransform`. Ein verwundeter Spieler zählt erst wieder, wenn er nicht mehr blutet: Sonst wecken sich zwei verwundete Spieler gegenseitig. Geweckt wird erst nach dem Einrechnen.

## 5. Vorlagen

| Kennung | Klasse | Inhalt |
|---|---|---|
| `T1_Oberschenkel` | T1 | `LThigh` 0,3; Blut 75 % |
| `T1_BauchArm` | T1 | `Abdomen` 0,3; `LArm` 0,8; Blut 80 % |
| `T1_Bauch` | T1 | `Abdomen` 0,6; Blut 75 % |
| `T1_Huefte` | T1 | `Hips` 0,3; Blut 75 % |
| `T1_Spannung` | T1 | Pneumothorax 22 % mit Spannung; `Chest` 0,6; Blut 85 % |
| `T1_Atemweg` | T1 | bewusstlos, Zunge verlegt; `Head` 0,6; Blut 85 % |
| `T2_Pneumothorax` | T2 | Pneumothorax 22 %; `Chest` 0,8; Blut 90 % |
| `T2_BeinArm` | T2 | `LCalf` 0,6; `LForearm` 0,6; Blut 85 % |
| `T3_Unterarm` | T3 | `LForearm` 0,8 |
| `T3_Hand` | T3 | `LHand` 0,8 |
| `T4_Mehrfach` | T4 | bewusstlos; Pneumothorax 44 % mit Spannung; `Chest`, `Abdomen`, `LThigh`, `LArm`, `Head` je 0,8; Blut 85 % |
| `Tot` | tot | `Head` und `Chest` 0,3; tot |

Die Klasse steht nur in dieser Datei. An der Figur gibt es sie nicht, gesichtet wird nach Befund.

## 6. Messliste

Alle Figuren haben ihre KI an, bis die Mod sie abschaltet. Zeiten beginnen nach dem Einrechnen, bei pausierten nach dem Wecken. Erwartete Zeiten aus `ev verlauf`, Werte beim Auffinden und Rettung aus `.wz/schritt2_t4c.mjs`, sonst aus dem Skript.

### 6.1 Jede Vorlage bis zum Tod (entscheidet über "Fertig")

Jede steht zuerst 1 min in der Pause. Dabei müssen die Werte beim Auffinden stimmen und sich nicht ändern. Dann wird sie geweckt. **Keine darf vor 0:45 min sterben.**

| Vorlage | Beim Auffinden: Puls, Blutdruck, SpO2 | Tot, normal | Tot, x10 | Erlaubt |
|---|---|---|---|---|
| `T1_Oberschenkel` | 80; 9,33 kPa; 97,1 % | 1:22 | 13:19 | ± 5 s; ± 30 s |
| `T1_BauchArm` | 80; 9,95; 97,1 | 0:54 | 8:35 | ± 5 s; ± 20 s |
| `T1_Bauch` | 80; 9,33; 97,1 | 1:40 | 16:18 | ± 5 s; ± 30 s |
| `T1_Huefte` | 80; 9,33; 97,1 | 0:58 | 9:20 | ± 5 s; ± 20 s |
| `T1_Spannung` | 88; 5,31; 92,6 | 1:34 | 15:07 | ± 5 s; ± 30 s |
| `T1_Atemweg` | 80; 10,58; 97,1; bewusstlos, Atemfrequenz 0 | 6:35 | 65:22 (Langlauf) | ± 15 s; ± 2 min |
| `T2_Pneumothorax`, 5 Figuren | 88; 12,35; 94,7 | zwischen 2:01 und 4:18, im Mittel rund 3:12 | zwischen 29:01 und 42:35 (Langlauf, 3 Figuren) | ± 5 s an den Grenzen |
| `T2_BeinArm` | 80; 10,58; 97,1 | 2:00 | 19:38 | ± 5 s; ± 30 s |
| `T3_Unterarm` | 80; 12,44; 97,1 | 9:53 | 98:29 (Langlauf) | ± 15 s; ± 3 min |
| `T3_Hand` | 80; 12,44; 97,1 | 16:27 | 164:07 (Langlauf) | ± 20 s; ± 4 min |
| `T4_Mehrfach`, 2 Figuren | 103; 6,19; 88,8; bewusstlos, Atemfrequenz 26 | 0:52 | 8:12 | ± 5 s; ± 20 s |
| `Tot` | tot | liegt nach 16 min noch da | - | - |

Erlaubt sind beim Auffinden ± 1 Schlag, ± 0,1 kPa und ± 0,5 % SpO2.

**Kontrollfiguren ohne unsere Klassen:** `KB` wie `T1_Bauch` (tot 1:40 ± 5 s) und `KH` wie `T1_Huefte` (tot 0:58 ± 5 s), beide nur mit Aufrufen von Spiel und ACE. `KT` ein Toter ohne Ausnahme: verschwindet nach 10 min.

### 6.2 Retten

Behandelt wird mit den echten Gegenständen über `ApplyItemEffect`, ein Handgriff alle 8 s.

| Figur | Aufbau | Erwartet |
|---|---|---|
| H1 | `T4_Mehrfach`, Beginn 0:10: Nadel, fünf Verbände, Brustpflaster, eine Infusion (25 % Blut in 90 s) | überlebt. Tiefstes Blut rund 50 %, am Ende rund 75 % (± 3), Pneumothorax 0 |
| H1b | dasselbe, geweckt kurz vor dem Minutenwurf von ACE, das Pflaster gleich nach der Nadel | überlebt, tiefstes Blut rund 42 % (± 3) |
| H2 | dasselbe wie H1, Beginn 0:40 | tot, am Blutverlust bei rund 1:10 (± 5 s) oder früher an der Lunge: Löst der Wurf von ACE bei rund 1:00 eine neue Spannung aus (10 %), stirbt er 1 s danach. Liegt auch das Wecken kurz vor einem Wurf, steht die Lunge schon bei 66 %, und der zweite Wurf bei 1:00 tötet zu 73 % sofort (ergänzt nach dem Messlauf, `.wz/schritt2_h2b.mjs`) |
| H3 | `T1_Huefte`, ein Verband bei 0:30 | überlebt, Blut bleibt bei 48,8 % (± 1,5) |

Bei H1 und H1b hält der Lauf den Atemweg frei. Beide bleiben bewusstlos, und ACE lässt Bewusstlose nach einigen Minuten erbrechen: In Probe 2 erbrach H1 3 min nach dem Wecken, ohne Absaugen wäre er später doch gestorben. Hier soll die Zeile nur Blutung und Lunge prüfen.

Gerechnet (`.wz/schritt2_h1b.mjs`): Fallen zwei Würfe in die Behandlung und kommt das Pflaster zuletzt, überlebt T4 nur in rund einem Viertel der Fälle, mit dem Pflaster gleich nach der Nadel immer. Über alle Lagen des Wurfs gemittelt: Mod-Plan, Abschnitt 7 (`.wz/t4_chancen.mjs`).

H1 und H2 zeigen, dass bei T4 allein die Behandlung entscheidet, H3 den Unterschied zu T1: ein Handgriff genügt.

### 6.3 Wecken

| Figur | Aufbau | Erwartet |
|---|---|---|
| W1 | Radius 5 m. Spielerfigur kommt auf 6 m, dann auf 4 m | bei 6 m Pause, bei 4 m geweckt nach höchstens 0,5 s, `GetOnGeweckt` nennt den Spieler |
| W2 | Radius 0, Spieler auf 1 m | bleibt in der Pause |
| W3 | Radius 5 m, ein anderer NPC auf 1 m, 3 min lang | bleibt in der Pause |
| W4 | Radius 5 m, der Spieler daneben ist bewusstlos | bleibt in der Pause |
| W5a bis d | Radius 0; je ein Verband, Tourniquet, Kochsalz, Morphin über `ApplyItemEffect` | geweckt im selben Moment, die Wirkung tritt ein: Blutung 0, Blut steigt, Schmerz sinkt |
| W6 | Radius 0, bewusstlos, `SetIsCPRPerformed(true)` | geweckt |

### 6.4 Eingefroren

| Figur | Aufbau | Erwartet |
|---|---|---|
| M1 | Morphin, 1 min später 5 min Pause | Alter der Gabe (`GetElapsedTime`) vor und nach der Pause gleich, ± 1 s |
| M1k | dasselbe ohne Pause | 5 min älter |
| E1 | Sperrzeit nach dem Erbrechen im Test gesetzt, 5 min Pause | restliche Sperrzeit gleich, ± 1 min |
| C1 | `T1_Oberschenkel`, 5 min Pause | Aufrufe von `AddBloodToClothes` durch den Takt: über 0 beim Einrechnen, 0 in der Pause |
| R1 | `T1_Oberschenkel` ohne Pause, `Pausiere` bei 0:30, `Wecke` bei 3:30 | Blut steht bei 56,7 %, `IstPausiert` wahr, tot bei 4:22 ± 5 s |
| R6 | Treffer in der Pause: 40 Punkte am Oberschenkel, 3 min später ein tödlicher am Kopf | Zone sinkt sofort, Blut steht bis zum zweiten Treffer, dann tot. **Seit dem Nachtrag (Abschnitt 11) weckt schon der erste Treffer, siehe S1** |

### 6.5 KI und Haltung

| Figur | Aufbau | Erwartet |
|---|---|---|
| A1 | `T1_Oberschenkel`, 5 min Pause | wach, liegt, bewegt sich höchstens 0,5 m, KI aus |
| A2 | nur bewusstlos, ohne Pause | wacht nach rund 2:15 auf, bleibt liegen, KI bleibt aus. Der Lauf hält den Atemweg frei, sonst würfelt ACE ihm in gut einem Drittel der Fälle vorher Erbrochenes |
| A3 | Verwundeter in einer Gruppe mit einem Sanitäter daneben, Radius 0, 5 min | niemand behandelt, bleibt in der Pause |
| A3k | dasselbe ohne unsere Klassen | der Sanitäter kommt. Tut er es nicht, sagt A3 nichts aus |

### 6.6 Heilen, Warnung und die Reste aus Schritt 1

| Figur | Aufbau | Erwartet |
|---|---|---|
| F1 | `T1_Bauch` in der Pause, dann `FullHeal` von außen | Eintrag weg, alle Werte normal, KI wieder an, nach 5 min unverändert gesund |
| F2 | Atemweg verlegt, `FullHeal` mitten im Einrechnen | Atemweg frei, bleibt frei |
| X1 | eigene Zusammenstellung: `Neck` 0,3 | Warnung im Log, Werte wie angegeben. Bei keiner Vorlage steht eine Warnung |
| R2 | `T1_Oberschenkel` ohne Pause, `SetzeZeitfaktor` 0,1 bei 0:30, 1 bei 3:00 | 47,5 % bei 3:00 (± 1), tot bei 3:37 ± 5 s |
| R3 | verwundete Figur, dann `T3_Unterarm` mit vorher heilen | nur noch eine Blutung, 3,7 Punkte je Sekunde |
| R3b | `T4_Mehrfach`, dann `T1_Oberschenkel` mit vorher heilen, danach wecken | blutet nur am Oberschenkel, tot nach 1:22 ± 5 s. Klärt, ob die alte Blutung derselben Zone die neue mitnimmt |
| R4 | Schmerz 50 % | Stärke 0,75, Puls 117,5, 18,3 kPa, bleibt. Vor Probe 2 stand hier Puls 105: Die Schwellen von ACE (0,8 und 0,333, `DamageManager_Character_Base.ct`:21) fehlten in der Rechnung |
| R5 | Erbrochenes | Atemfrequenz 0, SpO2 in der Pause unverändert |
| R7a bis c | Blut 35 %, bewusstlos, x10 | erstes Erbrechen nicht vor 9:00 |

### 6.7 Handprobe durch den Nutzer

Eigene Figuren am Rand der Testwelt, alle in der Pause mit Radius 0. Nur der zweite T4 wacht beim Näherkommen auf (5 m), denn beim ersten beginnt die Zeit erst mit dem ersten Handgriff, und er wirkt leichter als im Einsatz. Der Nutzer übernimmt einen Sanitäter mit Material:

1. Verband, Infusion, Medical Kit, Kopf überstrecken, Erbrochenes entfernen: Weckt jeder Handgriff, und läuft die Behandlung normal?
2. **`T4_Mehrfach` retten.** Dabei wird gestoppt, wie lange ein Verband, die Nadel und das Pflaster wirklich dauern. Danach steht fest, wie schwer der Fall ist.
3. **Sichten:** je eine Figur T1 bis T4 und ein Toter nebeneinander, ohne Beschriftung. Ist die Klasse am Befund zu erkennen?
4. Als Game Master eine pausierte Figur heilen: Steht sie auf und ist normal?
5. Ansehen: Liegen die Wachen glaubhaft? Ist Blut auf der Kleidung?

Die Liste zum Abhaken schreibe ich mit dem Messlauf.

## 7. Läufe im Spiel

| Lauf | Inhalt | Dauer |
|---|---|---|
| Probe 1 | nur Haltung, KI, Abstand, Pause der Medikamente (A1, A2, W1, M1) | rund 8 min |
| Probe 2 | alle Figuren aus 6.2 bis 6.6, zählt nicht als Messung | rund 10 min |
| Messlauf | alles aus 6.1 bis 6.6 ohne "Langlauf" | rund 23 min |
| Handprobe | 6.7 | rund 15 min |
| Langlauf | die vier Vorlagen über 20 min verlangsamt | rund 2:50 h, unbeaufsichtigt |

Der Langlauf hält Stopp 2 nicht auf. Ohne ihn stehen die vier Zeiten in der Doku als "gerechnet". Start und Ende macht wie bisher der Nutzer.

## 8. Offen und Risiken

| Unsicher | Ausweg |
|---|---|
| `SetStanceChange` wirkt nicht, wenn die KI gleich danach aus ist, oder die Figur steht nach dem Aufwachen auf | erst nach dem Hinlegen abschalten; sonst `ForceStance`; sonst kurz bewusstlos setzen und liegend aufwachen lassen |
| Das eigene System entsteht nicht, oder die Ergänzungsdatei verdrängt Einträge von ACE | der Lauf prüft zu Beginn, ob alle ACE-Systeme da sind. Notfalls den Abstand an einen `CallLater` hängen |
| Dauer der Handgriffe: 8 s sind angenommen | in der Handprobe stoppen. Ist T4 so zu leicht oder nicht zu schaffen, Wunden und Blut anpassen, die 45 s bleiben |
| T4 mit fünf leichten Wunden wirkt beim Sichten nicht schwer genug | andere Verteilung mit gleicher Blutung, etwa eine mittlere und zwei leichte |
| `modded` an einer Klasse, die in Konfigurationen steckt (`SCR_AIInfoReaction_Wounded`, `ACE_Medical_Dose`) | Attributzeile wiederholen; bei der KI sonst in `SCR_ChimeraAIAgent` und `SCR_AICombatComponent` schon das Melden sperren |
| Spielerfigur im Messlauf: übernommen wird ein NPC über `SCR_PlayerController.SetPossessedEntity`, bewegt über `SCR_Global.TeleportPlayer` | der Nutzer läuft selbst hin, W1, W2 und W4 wandern in die Handprobe |
| `HandleDamage` per Skript wirkt anders als ein Schuss | in der Handprobe schießen |
| KI-Sanitäter in A3k kommt nicht | A3 als "nicht geprüft" führen |
| Toter hat saubere Kleidung, weil keine Blutung läuft | in der Handprobe ansehen, dann entscheiden |
| Andere Missionen mit stärkerer Blutung (`m_fBleedingRateScale` über 1,15) | die 45 s gelten für die Einstellungen der Missionen, sonst warnt das Log. Kommt in die Grenzen |
| Über 60 Figuren mit anfangs aktiver KI bremsen die Workbench | nur Spielzeit zählt; sonst auf zwei Läufe teilen |

## 9. Abweichungen beim Bauen

Alle klein, an dem, was freigegeben ist, ändern sie nichts.

- Die Ereignisse hängen am `EV_VerwundeteSystem`. `GetOnGeweckt` meldet das Wecken, nicht das Ende der Pause durch Heilen, Tod oder einen neuen Fall.
- Neues Feld `m_bPauseNurNpc`: Vorlagen pausieren keine Spielerfiguren.
- `Pausiere` an einem bisher Unverletzten legt auch ihn hin und schaltet seine KI ab. Wacht ein Verwundeter auf, wird er erneut hingelegt.
- Ist die Zunge verlegt, liegt der Bewusstlose auf dem Rücken: Nur dort gibt es in ACE den Handgriff dagegen.
- "Vorher heilen" beendet auch laufende Infusionen (`FullHeal(false)`).
- Ein Merker `m_EV_bEingefroren` sagt auch den Clients, dass die Kleidung nicht weiter blutig wird.
- Probe 1 enthielt zwei Vergleichsfiguren zur Haltung: `HB` legt sich hin und verliert die KI erst 3 s später, `HC` wird mit `ForceStance` gezwungen. Letzteres wirkt nicht. Ab Probe 2 stattdessen die Kontrolle `HK`: hingelegt, aber mit laufender KI.
- Einzeln erzeugte Figuren haben keine laufende KI. Der Lauf schaltet sie ab Probe 2 vor dem Setzen ein und meldet, wie viele an sind (`EV_MESS KI_EIN`).
- Die fünf `T2_Pneumothorax` werden im Abstand von 12 s geweckt, weil ACE für alle im selben Minutentakt würfelt.

Grenzen, die in die Doku gehören:

- Übernimmt ein Game Master einen Verwundeten und gibt ihn wieder frei, schaltet das Spiel dessen KI ein (`SCR_PlayerController.c`:392). Gehört zu Schritt 3.
- Wird eine Figur erst verwundet und danach in eine Gruppe aufgenommen, schaltet das Spiel ihre KI ein (`SCR_AIGroup.c`:1941, nur gelesen): erst die Gruppe, dann `Setze`. Wichtig für Schritt 4.
- Ein versorgter NPC bleibt liegen, bis er geheilt wird (`FullHeal`). Kameraden kümmern sich so lange nicht um ihn.
- Wird der Atemweg in den ersten 5 s nach dem Setzen behandelt, ist er danach wieder verlegt.
- Schmerz ohne Verletzung klingt mit den Standardwerten von ACE ab, in den Missionen nicht.

## 10. Reihenfolge beim Bauen

Das Unsicherste zuerst, nach jedem Punkt übersetzen und Log lesen.

1. Felder zum Herzstillstand ausbauen, alten Messlauf anpassen, übersetzen.
2. System mit Konfigurationsdatei, Haltung und KI, Pause der Medikamente. Dann **Probe 1**.
3. Vorlagendatei und `AusVorlage`, `ev test` liest sie mit.
4. Wecken durch Behandlung und Abstand, Ereignisse.
5. Tote, Heilen durch andere, Sperrzeit nach dem Erbrechen, Blut auf der Kleidung, Warnung unter 45 s.
6. Messlauf fertigstellen, gegenlesen lassen, **Probe 2**, dann Messlauf.

## 11. Nachtrag: Schaden beendet die Pause

Vorgabe des Nutzers vom 01.01.2027 (Mod-Plan, Abschnitt 4). Sie ersetzt das bisherige Verhalten "Treffer wirken, die Pause bleibt" (R6) und braucht eine eigene Freigabe, weil die Mod danach etwas anderes tut und ein neuer Eingriff dazukommt.

### Eingriff

| Klasse, Methode | Fundstelle | Was sich ändert | Ohne Eintrag an der Figur |
|---|---|---|---|
| modded `SCR_CharacterDamageManagerComponent`: `protected override void OnDamage(notnull BaseDamageContext damageContext)` | Spiel, `SCR_CharacterDamageManagerComponent.c`:2111 | nach `super`: Ist die Figur pausiert und der Schaden zählt, `EV_Wecke(Verursacher)`. `GetOnGeweckt` nennt den Verursacher | nichts |
| dieselbe, `OnDamageEffectAdded` (gibt es schon) | ebenda :368 | Neuer anhaltender Schaden (Feuer, Gift: `DotDamageEffect` mit Schaden je Sekunde) weckt, statt angehalten zu werden | nichts |
| dieselbe, `override void ArmorHitEventDamage(EDamageType type, float damage, IEntity instigator)` | ebenda :361 | nach `super`: wecken. Beim Gegenlesen gefunden: Was die Weste abfängt, läuft an `OnDamage` vorbei (`generated/HitZone/HitZone.c`:66) | nichts |

**Schaden zählt**, wenn er auf dem Server ankommt, größer als 0 ist und keiner dieser Fälle vorliegt:

- `BLEEDING`, `HEALING`, `REGENERATION`: eigene Blutung und Behandlung
- `ACE_MEDICAL_HYPOXIA`: Damit schädigt ACE beim Herzstillstand das Gehirn (`ACE_Medical_CardiacArrestDamageEffect.c`:71), es kommt also aus dem eigenen Zustand
- `COLLISION` in den ersten 5 s nach dem Setzen und nach dem Beginn der Pause: der eigene Aufprall beim Umfallen
- `TRUE` an der Zone für Bewusstsein: So macht `ForceUnconsciousness` (ebenda :213) jemanden bewusstlos, das ist kein Treffer

Was Weste oder Helm abfängt, belastet nur das Bewusstsein und weckt auch. Wer schon brennt, wenn seine Pause beginnt, dessen Feuer steht mit still: Es wurde vor der Pause zugefügt.
Wird jemand beim Einrechnen getroffen, wird der Fall fertig gesetzt und läuft dann los, wie beim Wecken durch Behandlung. Eine Explosion weckt jeden, den sie verletzt. Die 45 s gelten für die gesetzten Wunden; wer zusätzlich getroffen wird, kann früher sterben.

### Messliste

Ein eigener kurzer Lauf, rund 7 min. Alle mit Radius 0, niemand in der Nähe.

| Figur | Aufbau | Erwartet |
|---|---|---|
| S1 | `T1_Oberschenkel`, bei 0:30 der Pause 40 Punkte `KINETIC` am anderen Oberschenkel | geweckt im selben Moment, das Ereignis nennt den Schützen, tot nach 0:35 ± 5 s (`.wz/s1_rechnung.mjs`) |
| S2, S3 | wie S1 mit `COLLISION` und `FIRE`, je 5 Punkte | geweckt im selben Moment |
| S3b | anhaltendes Feuer, 5 Punkte je Sekunde, 5 s lang | geweckt im selben Moment, die Zone ist 7 s später schlechter |
| S9 | Treffer, den die Weste abfängt (`ArmorHitEventDamage`) | geweckt im selben Moment |
| S4, S4b | `T1_Atemweg`, Treffer bei 0:20 und bei 0:02 des Einrechnens | S4 läuft sofort los, S4b nach 5 s. Beide mit verlegtem Atemweg |
| S4c | `T1_Atemweg`, `COLLISION` bei 0:02 des Einrechnens | bleibt in der Pause. Gegenprobe ist S2 |
| S5a bis c | `T4_Mehrfach`, `T1_Atemweg`, nur bewusstlos; niemand rührt sie an | bleiben 5 min in der Pause, das Umfallen weckt nicht |
| S6 | `ForceUnconsciousness` in der Pause | bleibt in der Pause, bewusstlos |
| S6b | `TRUE` an der Zone für Bewusstsein über `HandleDamage` | bleibt in der Pause, bewusstlos |
| S7, S7b | verlangsamt (x10), Treffer nach dem Wecken und in der Pause | S7 bleibt verlangsamt, S7b wacht auf und läuft verlangsamt |
| S8 | tödlicher Kopftreffer in der Pause | tot |
| SK | `T1_Oberschenkel` ohne Treffer, bei 1:00 per Skript geweckt | tot nach 1:22 ± 5 s, kein anderes Verhalten als vorher |
| L1 bis L8, LK1 bis LK8 | bewusstlos in Rückenlage mit freiem Atemweg, dann zweimal aufgeweckt. L mit unseren Klassen, LK nur mit Aufrufen von Spiel und ACE. Jeder Wechsel der Lage steht im Log | klärt die Beobachtung unten: Haben auch LK beim Aufwachen teils einen verlegten Atemweg, liegt es an ACE |

Von Hand (rund 5 min, läuft neben der Messung her, 60 m entfernt): auf einen Pausierten schießen, eine Granate neben zwei Pausierte werfen, den Koffer an einer schweren Wunde benutzen. Anleitung: `handprobe2.md`.

### Beobachtung aus der Handprobe

`Retten2` wachte 4:09 min nach dem Wecken auf und hatte von da an einen verlegten Atemweg (Atemfrequenz 0, SpO2 sinkt). Vermutung: ACE würfelt den Atemweg bei jedem Wechsel der Lage neu (30 %, `ACE_Medical_OnUnconsciousPoseChanged`), auch beim Aufwachen. **Gemessen: Das Aufwachen selbst ändert die Lage nicht** (0 von 32, `messung.md`). **Geklärt:** Der Nutzer hatte die Figur kurz davor gedreht, dabei würfelt ACE.
In den Missionen stirbt daran niemand, weil dort die SpO2-Schwellen fehlen, mit den Schwellen von ACE schon. Liegt es an uns, wird es behoben.

### Testwelt

`EV_Messwelt` bekommt eine Karte (`{731564B66F91B107}Prefabs/World/Game/MapEntity.et`, wie beim Anlegen neuer Welten im Spiel). Ohne sie bricht das Rollenmenü ab, sobald man die Ansicht des Game Masters ohne eigene Figur verlässt (V09).
