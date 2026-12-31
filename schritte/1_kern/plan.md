# Plan Schritt 1: Kern messen

Stand 31.12.2026. Gebaut, Probe gelaufen, erwartete Werte danach berichtigt (Abschnitt 10), Abweichungen in Abschnitt 9. Alle Signaturen stehen so in den Skripten von ACE Dev 1.5.44 (Core 1.5.45) und des Spiels, gemessen ist davon nichts.

## 1. Ziel

Per Skript bekommt ein NPC eine Verletzung, und seine ACE-Zeit steht, läuft mit Faktor 1/10 oder normal. Der Schritt zeigt, ob Pause und Verlangsamung im Spiel so wirken wie gerechnet, bevor Menüs und Vorlagen darauf aufbauen.

**Fertig, wenn:** drei NPC mit Oberschenkel schwer und Blut 75 %: normal tot nach rund 1:20 min, x10 nach rund 13 min, pausiert nach 15 min unverändert und danach wie normal.

**Nicht in diesem Schritt:** Menü, Vorlagen, Wecken durch Abstand oder Behandlung, wach halten, "nicht zu retten", Tote (alles Schritt 2 und 3).

## 2. Dateien

`mod/` (wird später gepackt)

| Datei | Klasse | Aufgabe |
|---|---|---|
| `addon.gproj` | - | Name, eigene Kennung, Abhängigkeiten Grundspiel und ACE Dev nach Mod-Plan, Abschnitt 9. Hitzones ist nicht dabei, weil nicht zwingend |
| `Scripts/Game/EV/Kern/EV_Verwundung.c` | `EV_Verwundung` | Daten eines Falls: Zonen, Blut, Pneumothorax, Atemweg, bewusstlos, Schmerz, Herzstillstand, "Herzstillstand statt Tod", Pause, Faktor, Dauer des Einrechnens |
| `Scripts/Game/EV/Kern/EV_Verwundete.c` | `EV_Verwundete` | Aufrufe nur auf dem Server: `Setze(figur, verwundung)`, `Pausiere(figur)`, `Wecke(figur)`, `SetzeZeitfaktor(figur, faktor)`, `IstPausiert(figur)` |
| `Scripts/Game/EV/Ace/EV_Schadensverwaltung.c` | modded `SCR_CharacterDamageManagerComponent` | Zeitfaktor je Figur, Effekte anhalten und wieder starten |
| `Scripts/Game/EV/Ace/EV_Blutverlust.c`, `EV_Gehirnschaden.c`, `EV_Pneumothorax.c`, `EV_Erbrechen.c`, `EV_Zustandsautomat.c`, `EV_Herzstillstand.c` | je eine modded class aus Abschnitt 3 | Pause und Verlangsamung |

`mod-test/` (nie im Paket)

| Datei | Klasse | Aufgabe |
|---|---|---|
| `addon.gproj` | - | hängt von `mod/` und ACE Medical Hitzones ab |
| `Worlds/EV/EV_Messwelt.ent`, `.meta`, `EV_Messwelt_Layers/default.layer` | - | flache Welt auf `MpTest_Basic`, Game-Master-Modus mit `SCR_GameModeHealthSettings`, KI-Welt, Messlauf |
| `Missions/EV_Messwelt.conf` | `SCR_MissionHeader` | ACE-Werte aus `plan/ace_einstellungen.txt`, eins zu eins, auch mit der fehlenden SpO2-Schwelle |
| `Scripts/Game/EV_Test/EV_TestEinstellungen.c` | modded `ArmaReforgerScripted` | wendet den Missionskopf an (Abschnitt 4) |
| `Scripts/Game/EV_Test/EV_Messlauf.c` | `EV_Messlauf` (Entity in der Welt) | erzeugt die Figuren, setzt die Fälle, schreibt je Sekunde und Figur eine Zeile `EV_MESS`, weckt und behandelt nach Zeitplan |

## 3. Eingriffe in fremde Klassen

Pfade: `CI` = `.wz/ace/ACEMedicalCirculationDev/scripts/Game/ACE_Medical_Circulation/`, `BR` = `.wz/ace/ACEMedicalBreathingDev/scripts/Game/ACE_Medical_Breathing/`, `KO` = `.wz/ace/ACEMedicalCoreDev/scripts/Game/`, `CDM` = `scripts/Game/Components/Damage/SCR_CharacterDamageManagerComponent.c` des Spiels.

**Ohne Eintrag an der Figur** ist der Faktor 1. Jede Methode fragt das zuerst ab und ruft dann nur `super` mit unveränderten Werten.

| Klasse, Methode | Fundstelle | Pause (Faktor 0) | Verlangsamt (Faktor f) |
|---|---|---|---|
| `SCR_CharacterDamageManagerComponent`: neue Felder `m_EV_fZeitfaktor` (`RplProp`), `m_EV_fEinrechnen`; `override void OnDamageEffectAdded(notnull SCR_DamageEffect dmgEffect)` | `CDM`:368 | `super`, dann neuen fortlaufenden Effekt anhalten: `SetActive(false)` | `super` |
| `ACE_Medical_BloodLossDamageEffect`: `protected override void EOnFrame(float timeSlice, SCR_ExtendedDamageManagerComponent dmgManager)` | `KO` ACE_Medical_Bleeding/.../ACE_Medical_BloodLossDamageEffect.c:18 | nicht ausführen | `super` mit `timeSlice * f` |
| `ACE_Medical_CardiacArrestDamageEffect`: `EOnFrame`, Signatur wie oben | `CI` .../ACE_Medical_CardiacArrestDamageEffect.c:58 | nicht ausführen | `super` mit `timeSlice * f`, auch die 10 s Vorlauf werden also 100 s |
| `ACE_Medical_PneumothoraxJob`: `override void OnUpdate(float timeSlice)` | `BR` Jobs/ACE_Medical_PneumothoraxJob.c:16 | nicht ausführen | `f` je Takt aufsummieren, ab 0,999 einmal `super` und 1 abziehen (0,1 zehnmal addiert ergibt nicht genau 1) |
| `ACE_Medical_VomitJob`: `override void OnUpdate(float timeSlice)` | `BR` Jobs/ACE_Medical_VomitJob.c:16 | nicht ausführen | wie Pneumothorax |
| `ACE_Medical_VitalStateMachine`: `override void OnUpdate(float timeSlice)` | `CI` FSM/ACE_Medical_VitalStateMachine.c:8 | nicht ausführen; während des Einrechnens `super` mit normaler Zeit | `timeSlice * f` nur bei verlegtem Atemweg und nicht bei Herzstillstand oder Wiederbelebung, sonst `super` unverändert |
| `ACE_Medical_CardiacArrestState`: `override void OnEnter(ACE_Medical_CharacterContext context)` | `CI` FSM/States/ACE_Medical_CardiacArrestState.c:5 | - | nur mit "Herzstillstand statt Tod": `m_bCardiacArrestForAIEnabled` während `super` auf wahr, danach sofort zurück |

An die Figur kommen Aufträge und Automat über `m_pContext.m_pDamageManager` (`CI` FSM/ACE_Medical_CharacterContext.c).

**Anhalten und Wecken:** `GetPersistentEffects` liefert alle laufenden Effekte. Beim Anhalten bekommt jeder aktive `SetActive(false)` und kommt in eine Liste, beim Wecken werden genau die aus der Liste wieder aktiv. Effekte, die das Spiel selbst angehalten hat (Tourniquet), bleiben aus.

**Ablauf von `Setze`:**
1. Faktor auf 0, Einrechnen an. Muss zuerst kommen, weil ACE beim Pneumothorax und Erbrechen sofort nach dem Anmelden würfelt.
2. Heilen, wenn verlangt. Dann Wunden (`SetHealthScaled`, `AddBleedingEffectOnHitZone`), Blut, Pneumothorax, Schmerz, Bewusstsein, Herzstillstand.
3. Der Zustandsautomat läuft 60 s allein und rechnet Puls, Blutdruck und Sättigung ein. Er zählt die Zeit selbst, ein eigenes System ist nicht nötig. Der Atemweg wird dabei vor jedem Takt frei gehalten.
4. Atemweg ausdrücklich setzen, auch auf frei. ACE würfelt ihn beim Umfallen neu (`BR` Character/SCR_CharacterControllerComponent.c:6). Ist er verlegt, dazu die Atemfrequenz auf 0, sonst zeigt die Figur in der Pause noch die alte.
5. In der Pause bleiben oder mit Faktor 1 oder f loslaufen. Ab hier zählt "tot nach".

## 4. Einstellungen in der Testwelt

Ein Missionskopf greift im Spielmodus der Workbench vermutlich nicht, weil die Welt ohne Mission startet. `EV_TestEinstellungen` überschreibt deshalb `OnAfterInit(BaseWorld world)`: zuerst `super` (ACE lädt seine Vorgaben), dann `MissionHeader.ReadMissionHeader("...EV_Messwelt.conf")` und `ACE_ApplyToSettingsConfig(...)`.
Das ist derselbe Weg, den ACE in einer echten Mission geht (`.wz/ace/ACECoreDev/scripts/Game/ACE_Core/ArmaReforgerScripted.c:11` und `:23`), und er liegt vor allen Stellen, die Werte zwischenspeichern.
Der Messlauf vergleicht zu Beginn alle 71 medizinischen Werte mit der Datei und gibt Anzahl und Abweichungen aus, dazu die drei SpO2-Schwellen, den Blutungsfaktor und ob die vier ACE-Systeme laufen. Weicht einer von der Datei ab, wird nicht gemessen.

## 5. Messliste

Ein Lauf mit 32 Figuren im Abstand von 5 m, KI aus. Spielzeit statt Uhrzeit. `T` beginnt nach dem Einrechnen. Erwartete Werte aus dem Rechenmodell (`ev verlauf`, Einzelwerte `.wz/schritt1_erwartung*.mjs`) oder direkt aus dem Skript.

### Kern (entscheidet über "Fertig")

| Figur | Aufbau | Erwartet | Erlaubt |
|---|---|---|---|
| K1 Kontrolle | Oberschenkel links schwer (0,3), Blut 75 %, nur Aufrufe von Spiel und ACE, nichts von uns | tot bei 1:22 | ± 5 s |
| N1 | derselbe Fall mit `Setze`, Faktor 1 | tot bei 1:22 | ± 5 s, zu K1 ± 3 s |
| V1 | derselbe Fall, Faktor 1/10 | Blut 64,0 % bei 3:00, 56,7 % bei 5:00, 49,4 % bei 7:00; tot bei 13:19 | ± 1,5 Punkte; ± 30 s |
| P1 | derselbe Fall, 15:00 Pause, dann geweckt | in der Pause Blut 75,0 %, Puls 80, Blutdruck 9,33 kPa ohne Änderung; tot 1:22 nach dem Wecken | Pause: Blut ± 0,1 Punkte, Rest gleich; ± 5 s |

### Pause hält wirklich alles an (je 15:00, danach geweckt)

| Figur | Aufbau | Erwartet |
|---|---|---|
| P2 | wie P1, bei 5:00 neue Wunde Unterarm mittel | Blut bleibt stehen; nach dem Wecken tot nach 0:59 (± 5 s) |
| P3 | Blut 35 %, keine Wunde | bewusstlos, Puls 177, 9,65 kPa, Atemfrequenz über 0, unverändert |
| P4a bis c | nur bewusstlos, Atemweg frei | Resilienz bleibt 0, Atemweg frei und Atemfrequenz über 0, niemand wacht auf oder erbricht. Ohne Pause würden drei Figuren in 15 min fast sicher (99,9 %) erbrechen |
| P5 | Pneumothorax 22 % | bleibt 22 % |
| P6 | Atemweg verlegt | SpO2 bleibt 97,1 % |
| P7 | Herzstillstand statt Tod | Gehirn bleibt 100 %; nach dem Wecken 10 s Vorlauf, dann 0,1665 Punkte je Sekunde |
| P8 | Blut 60 %, Kochsalz (10 Punkte je Sekunde, 60 s) | Blut bleibt 60 %; nach dem Wecken in 60 s auf 80 %, nichts geht verloren (± 1) |

### Zweites Setzen, ohne zu heilen (nach dem Gegenlesen ergänzt)

| Figur | Aufbau | Erwartet |
|---|---|---|
| S1 | Atemweg verlegt, 10 s später, noch beim Einrechnen, eine Wunde Unterarm mittel | in der Pause Atemweg verlegt **und** Blutung über 0 |
| S2 | Atemweg verlegt, in der Pause auf frei gesetzt | danach Atemfrequenz über 0, Sättigung nicht gefallen |
| S3 | wie P1, in der Pause Oberschenkel auf heil gesetzt | Blutung 0; nach dem Wecken bleibt das Blut stehen |

### Verlangsamung

| Figur | Aufbau | Erwartet |
|---|---|---|
| V2a bis e | Pneumothorax 22 %, Faktor 1/10 | erster Schritt nicht vor 9:00, höchstens einer bis 18:00 |
| V3 | Atemweg verlegt, Faktor 1/10; bei 12:00 frei gemacht | SpO2 95,2 % bei 5:00, 89,4 % bei 10:00 (± 1,5); danach normal schnell: 91,6 % nach 30 s, 95,2 % nach 60 s (± 2) |
| V4 | Herzstillstand statt Tod, Faktor 1/10 | Gehirn 91,7 % bei 10:00, 86,7 % bei 15:00 (± 1) |
| V5 | wie V1, bei 3:00 Kochsalz wie P8 | Blut steigt in 60 s von 64,0 auf rund 80 %: Behandlung läuft normal schnell (± 2) |

### Vergleich ohne Pause

| Figur | Aufbau | Erwartet |
|---|---|---|
| K2 | Blut 35 %, keine Wunde, der Messlauf hält den Atemweg frei | bewusstlos, Puls 177, 9,65 kPa, lebt weiter |
| K3 | nur bewusstlos, der Messlauf hält den Atemweg frei (sonst erholt ACE niemanden) | Resilienz steigt. Kein Sollwert, die Zeit bis zum Aufwachen wird notiert |
| K4a bis c | Pneumothorax 22 % | tot im Mittel nach rund 3:50, gewürfelt: 2:00 bis 10:00 |
| K5 | Atemweg verlegt | SpO2 89,4 % bei 1:00, 73,5 % bei 3:00, 68,6 % bei 5:00 (± 1,5). Die Schwellen fehlen und gelten als 0: Er bleibt "stabil" und lebt |
| K6 | Herzstillstand ohne Feld | sofort tot (höchstens 2 s) |
| N2 | Herzstillstand statt Tod, Faktor 1 | lebt, Gehirn sinkt ab 0:10, tot bei 10:11 (± 5 s) |

Dazu eine Zeile Sprachprobe: `Math.Pow(0.5, 2/3)` ergibt 0,63, `2/3` ist also eine Kommazahl.

**Bewusst nicht gemessen:** V4 und V2 bis zum Tod (über 1 h 40 und rund 40 min). Das steht in `messung.md` als "nicht geprüft".

## 6. Reihenfolge beim Bauen

Das Unsicherste zuerst. Nach jedem Punkt übersetzen und Log lesen.

1. **Laden:** beide `addon.gproj` ohne Skripte. Findet die Workbench `mod/`, `mod-test/` und ACE Dev?
2. **Welt und Einstellungen:** Werte und Systeme ausgeben, noch keine Figur.
3. **Kontrollfigur und Messhelfer:** K1. Stimmt sie nicht mit der Rechnung überein, zuerst Mod-Plan und Modell klären.
4. **Pause:** `SetActive` an P1, P2 und P8.
5. **Rest:** Verlangsamung, Aufträge, Automat, Herzstillstand.

## 7. Läufe im Spiel

| Lauf | Wann | Dauer |
|---|---|---|
| Probe | alle 32 Figuren, Pause auf 2 min verkürzt (`m_fPauseS 120` in `default.layer`); zählt nicht als Messung | rund 6 min |
| Messlauf | danach mit `m_fPauseS 900`, alle 32 Figuren | rund 20 min |

Jeder nötige Fehlerlauf kommt dazu. **Start und Ende macht der Nutzer:** Welt `EV_Messwelt` öffnen, Spielmodus starten, Fenster offen lassen, am Ende Esc. Den Rest erledigt der Messlauf selbst. Der Grund: `wb_play` ist gesperrt, und ein Umweg über die Net API würde die Sperre umgehen.

## 8. Offen und Risiken

| Unsicher | Ausweg |
|---|---|
| Workbench lädt ACE nicht über `-addonsDir` (V01) | Log unter "Addon dirs" lesen, Ordner einzeln angeben |
| `mod-test/` zieht `mod/` nicht als Abhängigkeit nach | Testteile beim Testen in `mod/` legen und vor dem Packen herausnehmen, wie bei `NDS_Schilder` |
| ACE-Systeme fehlen in einer Welt ohne Mission | Systemliste in `mod-test/` ergänzen, wie ACE es tut (`Configs/Systems/ChimeraSystemsConfig.conf`) |
| `ReadMissionHeader` liefert in der Workbench nichts | die Felder der ACE-Einstellungen einzeln per Skript setzen |
| `SetActive(false)` hält einen Effekt nicht an, oder der hinzugefügte Effekt ist eine andere Kopie | Schaden in `HijackDamageHandling` (`CDM`:418) verwerfen. Dann laufen Infusion und Wartezeit der Erholung in der Pause weiter, das wäre dem Nutzer vorzulegen |
| NPC verbindet sich selbst, wird abgeschaltet oder steht wieder auf | KI aus (`AIControlComponent.DeactivateAI()`), Lebenszustand mitschreiben |
| Workbench läuft im Hintergrund langsamer | nur Spielzeit zählt, dazu die Uhrzeit im Log |
| Schadenseffekte rechnen auch auf Clients | in der Workbench nicht prüfbar, Schritt 5. Der Faktor wird schon jetzt repliziert |

## 9. Abweichungen beim Bauen (31.12.2026)

| Was | Warum |
|---|---|
| Alles auf einmal geschrieben statt in fünf Teilen, eine Probe statt zwei | spart dem Nutzer einen Start des Spielmodus. Die Kontrollfigur ist in der Probe dabei und wird zuerst ausgewertet |
| Einrechnen dauert mindestens 5 s, auch beim Wecken mittendrin | ACE würfelt den Atemweg beim Umfallen neu und würde unseren überschreiben. Ob 5 s reichen, zeigt die Probe |
| Zweites Setzen während des Einrechnens behält den gemerkten Atemweg | Befund beim Gegenlesen, sonst ginge er verloren |
| Zone auf 1 gesetzt beendet ihre Blutung | Befund beim Gegenlesen, ACE rechnet eine vorhandene Blutung nicht von selbst neu |
| Figuren S1 bis S3 dazu | messen genau diese Stellen |

**Nicht gebaut, weil nicht freigegeben:** Heilt der Game Master eine Figur mit der Aktion des Spiels, bleibt unser Eintrag stehen (Pause, Faktor, gemerkter Atemweg). Das braucht einen Eingriff in `FullHeal` und steht bei Schritt 2.

## 10. Probe vom 31.12.2026 und was sie geändert hat

32 Figuren, Pause 2 min, Log `logs_2026-12-31_21-40-37`. Zählt nicht als Messung.

| Was | Ergebnis |
|---|---|
| Einstellungen und Systeme | 71 von 71 Werten stimmen, alle vier ACE-Systeme laufen, Blutungsfaktor 1,15 |
| Pause | bei allen 13 Figuren bleibt jeder Wert exakt gleich, auch mit neuer Wunde und Infusion |
| Nach dem Wecken | P1 tot nach 82,2 s, Kontrolle K1 ohne unseren Code nach 82,6 s, N1 nach 82,8 s |
| Verlangsamung | Blut, Atemweg und Gehirn laufen genau zehnmal langsamer, Infusion und Erholung normal schnell |
| S1 bis S3 | wie erwartet |

**Falsch waren nur Werte der Rechnung**, auch bei den Figuren ohne unseren Code:

| Annahme | Wirklich |
|---|---|
| jede Zone blutet mit 32,5 | die Rate hängt am Höchstwert der Zone: Oberschenkel 22,75, Unterarm 16,25 (Mod-Plan, Abschnitt 10) |
| Gehirnschaden 0,333 je Sekunde | es wirkt genau die Hälfte: Die Gehirnzone nimmt Hypoxie nur mit Faktor 0,5 an (im Messlauf ausgelesen) |
| Atemweg bei Faktor 1/10: nur die Sättigung ist gebremst | der ganze Takt ist gebremst, also genau zehnmal so lange |

Die erwarteten Werte in Abschnitt 5 sind danach neu gerechnet (`.wz/schritt1_erwartung3.mjs`, `4.mjs`).
