# Schritt 3: Oberfläche

Phase: fertig
Nächster Schritt: -

- Stopp 1 Plan des Schritts: **freigegeben** 01.01.2027 (Nutzer: "Freigegeben")
- Stopp 2 Test: **freigegeben** 01.01.2027 (Nutzer: "Ja, freigegeben")

**Inhalt:** drei Reiter in "Eigenschaften bearbeiten", medizinischer Überblick beim Überfahren, Ende der Verlangsamung (Mod-Plan, Abschnitte 3, 5 und 12).
**Fertig, wenn:** jede Einstellung aus 3.1 wirkt an NPC und Spieler, die fünf alten Werte sind aus dem Panel weg.

**Bilder für die Doku (Phase 4), vom Nutzer, 01.01.2027, Spiel auf Englisch:** `bilder/` mit Überblick und den drei Reitern.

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

## Gebaut

- Abschnitt 9, Punkt 1 und die Felder aus Punkt 2: in der Workbench ohne Fehlerzeile übersetzt (01.01.2027), Probe 1 siehe unten.
- Punkt 3 ist geschrieben: Figur, Legende, Bahnen für Blutstillung, Kochsalz, CPR und Medikamente, Tote wie Lebende. Gegengelesen, Befunde behoben. Um 06:41 ohne Fehlerzeile unserer Skripte übersetzt, vom Nutzer im Spiel angesehen, siehe "Vierte Runde".
- Für Punkt 4 steht `ev test` für die Texte. Der Messlauf für 6.1 bis 6.5 ist geschrieben (`EV_Messlauf3Voll.c`, rund 12 min, läuft Probe 1 mit), gegengelesen, Befunde behoben (die Behebung nicht noch einmal), am 01.01.2027 um 16:04 ohne Fehlerzeile unserer Skripte übersetzt, als Probe 2 gelaufen, siehe dort. Die Testwelt ist dafür gerade umgestellt (`default.layer`). Ausgewertet wird mit `.wz/probe2_auswerten.mjs <Log-Ordner> [alle] [lauf=n]`, die Erwartungen aus `plan.md` stehen fest darin. Am Log von Probe 1 erprobt: 57 Zeilen gut, keine Abweichung.

- Gegengelesen von `skript-pruefer`, zweimal: sieben Befunde, sechs behoben, einer und zwei kleine bei Mehrfachauswahl bleiben als Lücke (`plan.md`, Abschnitt 10). Die letzte kleine Nachbesserung danach ist nur übersetzt.

**Probe 1, zweiter Lauf (01.01.2027, `logs_2027-01-01_04-59-47`), durchgelaufen ohne Fehlerzeile.** Der erste Lauf (`logs_2027-01-01_04-46-57`) hatte zwei Arten Skriptfehler, V11 und V13.

| Zeile | Ergebnis |
|---|---|
| K1, K2 | 5 min nichts geändert, KI an. Am NPC 29 eigene Felder in drei Reitern hinter "Charakter", an Fahrzeug, Gruppe und Szenario keins |
| K3, F1 | tot 82,4 s und 81,9 s nach dem Wecken, erwartet 1:22 ± 5 s |
| F3, F5, F7, F7b | wie erwartet. F7 und F7b: Blut 50 %, sonst nichts geändert, F7b bleibt in der Pause. F5 ist bewusstlos: Das macht ACE bei Hals mittel oder schwer selbst (`ACE_Medical_NeckHitZone.c`:21) |
| F18, M1, M2, M3, M3b, M4 | wie erwartet, jetzt mit Reiterwechsel. M2: linker Arm überall 0,3, Brust von M2c bleibt 0,6. M3b: Haken erst aus, mit Vorlage an, danach wieder aus |
| F19 | Hals 21,8 s, Oberschenkel bei Regler 38: 18,0 s, Hüfte 55,0 s, verlangsamt 217,6 s. Nach dem Zurücksetzen gesund |
| U3 | übernommen ohne Fehler (mit `EV_AceSchutz.c`), liegt, KI aus, weiter in der Pause |
| P1 | Blut 75 %, keine Pause. Herzstillstand 83 s und Tod 123 s nach dem Beginn des Blutverlusts, erwartet 82 und 122. Der Verlust beginnt 4,6 s nach dem Bestätigen (Einrechnen) |
| Überblick | Werte wie am Server (höchstens 1 Abstand), F1 mit 8 und 18 Ständen, P1 mit 9. Am Fahrzeug keiner |
| `BLUTSCHWELLEN` | tot 0, bewusstlos 0,2, stark 0,7 (V14) |

**Vom Nutzer im zweiten Lauf gesehen, behoben, gegengelesen und um 05:28 ohne neue Fehlerzeile übersetzt, im Spiel noch nicht geprüft:**

- "mir ist ein grafik gug aufgefallen": Panel als Balken über die ganze Breite, Überblick abgeschnitten (V15). Betraf jede Figur, nicht nur P1.
- "Hier ist das highliting auch faslch": Vorlagenliste beim Überfahren nur zum Teil hinterlegt (V16).
- Beim Ziehen eines Reglers 119-mal `OnValueChanged`: Fehler im Spiel, ohne Folge für den Wert (V17).
- Dabei aufgefallen: Texte im Überblick standen mittig statt links wie im Entwurf (V18).
- Vom Gegenlesen: Mit Controller ragte der Überblick ab 10 verletzten Zonen unten aus dem Bild. Behoben, aber nach dem Gegenlesen geschrieben und nur übersetzt.

**Dritter Lauf (01.01.2027, 05:29 bis 05:41, dasselbe Log), ohne neue Fehlerzeile.** V15 ist bestätigt: Panel bei F1, K1, F18a und P1 276 breit, alles im Bild. V18 auf den Bildern bestätigt. Gefunden: "Blood pressure" ist 83 breit, das Feld 72 (V19).

Anmerkungen des Nutzers dazu:

- Toter NPC: "fehlt da was oder soll das UI so leer wenn ein spieler tot ist. da wäre es besser irgendwelche infos zu haben, warum - wie ist es dazu gekommen". Die Zeile stand im Entwurf und war beim Bauen leer geblieben (V20). Inzwischen vereinfacht, siehe "Dritte Runde".
- "Im overview reicht körperregion wie man sie auch verbindet (oberkörper, unterkörper, bein, arm, kopf) die liste kann sonst zu lang werden". Gebaut.
- Eigene Spielerfigur: "wird das nur noch wegen pain angezeigt? Verletzung untersuchen ist eine leere liste". Schmerz und ein begonnener Verlauf hielten die große Ansicht offen, jetzt erscheint die kurze. Die leere Liste ist ACE: Der Eintrag erscheint schon bei Schmerz (`SCR_InspectCasualtyUserAction.c`:19), das Fenster zeigt ihn nicht.

Regionen, kurze Fassung und die breitere Spalte sind geschrieben und um 05:55 ohne neue Fehlerzeile übersetzt, **im Spiel noch nicht geprüft**. Die Workbench hat dafür nur die Skripte nachgeladen: Stehen im Überblick rohe Schlüssel wie `EV-Region_HEAD`, kennt sie die neuen Texte noch nicht und muss neu starten. Von `skript-pruefer` gegengelesen, zwei Befunde behoben, die Behebung selbst ist nicht noch einmal gegengelesen:

- Blutung aus der Leistenschlagader: ACE hängt sie an die Hüfte, auch wenn die heil ist (`ACE_Medical_FemoralArteryHitZone.c`:24). Sie fehlte in der Liste, jetzt steht dort "Unterkörper".
- Die kurze Fassung erscheint nur noch, wenn auch Puls, Blutdruck, SpO2 und Atmung unauffällig sind.

Noch ohne Urteil des Nutzers: ob die Kurven lesbar sind, ob etwas flackert und ob die Vorlagenliste jetzt richtig hinterlegt ist.

**Anmerkungen zur zweiten Runde des Entwurfs (Nutzer, 01.01.2027):**

- "stehen im ablauf auch medikamente? da ist kein beispiel für": Die Liste "Ablauf" ist inzwischen weg, Medikamente stehen in ihrer Bahn unter den Kurven.
- "B. schmal im panel kann aus dem entwurf raus, das brauchen wir nicht": entfernt.
- "Der entwurf zeigt ein modell der figur, wenn wir das bauen können braiuchen wir die liste nicht. Ein blutungszeichen und farbe der region könnten blutung und verletzungsgrad anzeigen": dritte Runde, angenommen.
- "das TQ war vorher ein tatsächlicher streifen über bein oder arm und kein symol daneben. das war offensichtlicher": Streifen wieder da, auch für die Arme.
- "können wir auch eine grafik mit einbauen, wenn wir saline, tubus, o2 maske haben": gezeichnet, Beispiel "Herzstillstand". ACE und Spiel merken sich alle drei (`plan.md`, Abschnitt 10). Dort steht bei Atemweg jetzt "Larynxtubus", "Zunge verlegt" ist zu "Viele Wunden" umgezogen.
- "Saline geht nur eine, die ist dann direkt am arm, nie am bein": in den Spieldateien belegt (ein Platz, rechter Oberarm). Beutel jetzt direkt auf dem Arm, ohne Schlauch.
- "Die messwelt bedient selber menüs, dadruch kann ich erst testen wenn keine menüs merh automatisch bedient werden": Die Testwelt bedient jetzt nichts mehr von selbst. Sie stellt acht vorbereitete Figuren und drei Gesunde hin und öffnet nur einmal den Game Master.
  **Für einen Messlauf** in `mod-test/Worlds/EV/EV_Messwelt_Layers/default.layer` aus `EV_Messlauf3 Messlauf` `EV_Messlauf3Voll Messlauf` machen, darunter die Zeile `m_bVonSelbst 1` eintragen und beides danach wieder zurücknehmen. `m_sSprache "de_de"` stellt die Texte auf Deutsch, auch ohne Messlauf. Maus im Spielfenster lassen, aber auf keiner Figur: Sonst zeigt das Panel deren Werte (so geschehen im zweiten Lauf von Probe 1).

- Im Log seit 05:59 dreimal `Trying to use managed texture as widget's image`: Kartensymbol der Werkzeugleiste des Spiels (`ToolbarAction_Map.edds`), nicht von uns. Ob es auch ohne Mod kommt, ist nicht geprüft.


**Dritte Runde (Nutzer, 01.01.2027):**

- Entwurf mit Figur, Kochsalz, Tubus und Maske: **angenommen, "der plan ist okay und kann starten"**. Das ist die Bewertung des Entwurfs, nicht Stopp 2.
- Danach vereinfacht: "Wir verrennen uns glaube ich mit der Todesursache. Mir reicht, wenn der verlauf ordentlich dargestellt wird und der status "tot". Wir brauchen keine funkiton zur ermittlung der ursache oder mehr infos die extra berechnet und gespeichert werden müssen." und "Ich hatte auf dem Bild vom toten nur das gefühl das werte und labels fehlten, die beim lebenden noch da ware. 0 Atmun, 0 puls etc wäre ja auch ok". Todesursache, Ablauf und die dafür gedachten Ereignisse sind wieder ausgebaut.
- Kleine Abweichung vom Entwurf: Unter den Bahnen steht "Blau gestrichelt: Beginn des Verlaufs" statt "geweckt nach 14 min Pause". Die Dauer der Pause müsste sonst eigens gespeichert werden.
- Die Testwelt hat zwei Figuren mehr: eine wird in den ersten 75 s per Skript versorgt (Tourniquet und Kochsalz am selben Arm, Verband, Tubus, Maske, Morphin), eine stirbt nach rund 90 s.
- Gegengelesen von `skript-pruefer` (dritte Runde): nichts, was das Übersetzen verhindert, keine Wirkung auf die Rechnung von ACE. Acht Befunde, sechs behoben, zwei kleine stehen als Lücke in `plan.md`, Abschnitt 10. Die Behebung ist nicht noch einmal gegengelesen.

**Vierte Runde (Nutzer, 01.01.2027, Lauf 06:43 bis 07:01, dasselbe Log, keine Fehlerzeile unserer Skripte):**

Auf seinen drei Bildern zu sehen und wie im Entwurf: Figur mit Farben und Tropfen, Kochsalzbeutel, Legende, Toter mit allen Werten (0) und Verlauf, kurze Ansicht. Die neuen Texte sind da, ein Neustart war nicht nötig. Auf keinem Bild zu sehen und offen: Streifen für das Tourniquet, Tubus, Maske, CPR.

- "riechsalz, epi und morphin verabreicht. keine verlaufsliste": Riechsalz fehlte ganz, es ist in ACE kein Medikament (V23). Der Rest stand nur als Balken da.
- "zweiter gesunder (nur pain) hat morphin bekommen, auch hier kein verluaf - aktives medikament sollte umfangreichere übersicht haben": Der Verlauf begann nur mit dem Wecken oder einer Blutung.
- "Medication und bandage (ort) in den verlauf (wenn daten von ace vorhanden), keinen graphen. Saline mit in den blood graphen integieren".
- Entwurf dazu: `entwurf.html`, Beispiele "Viel behandelt" und "Nur Schmerz, Morphin". Tourniquets stehen mit in der Liste, weil sie im selben Balken standen.
- **Fünfte Runde**, Anmerkungen des Nutzers zur vierten: "Medikament genauerer status (steigt an, höhepunkt, etc)", "Können wir den verlauf auf zwei spalten und 16 einträge strecken?", "Wenn die 16 übersteigen, dann erst riechsalz, bandagen und nicht mehr wirkende Medikamente raus nehmen." Angenommen mit der achten Runde.
- **Sechste Runde**, Anmerkung des Nutzers zur fünften: "freier platz besser nutzen", "A: bewust, atemweg, lage, schmerz, gehirt über die grafen neben die figut und grafen dann tiefer", "B Legende für figur entfernen", "Zeige mir beide varianeen". Beide stehen untereinander in `entwurf.html`, gewählt ist B. Zu Liste und Wirkstufen hat er nichts mehr angemerkt, ausdrücklich angenommen sind sie nicht.
- **Siebte Runde**, Wahl des Nutzers: "Ich möchte B, nutze den freien platz durch höhere grafen", danach: "erst noch mal im entwurf zeigen". `entwurf.html` zeigt nur noch B, die Legende unter der Figur ist weg, die Kurven sind 39 statt 28 hoch und enden mit der Figur. Im Spiel sind sie zurzeit 40 hoch, der Entwurf hatte sie zu flach gezeichnet.
- **Achte Runde**, Anmerkung des Nutzers zur siebten: "Fülle den verlauf gelichmäßig", "2 einträge. 1l + 1r", "3 einträge: 2l + 1r", "volle höhe des ui also erst ab 15 einträgen". Zu Kurven und fehlender Legende hat er nichts angemerkt. Angenommen: "Ja, so bauen". Gebaut mit Liste, Wirkstufen, Kochsalz in der Blutkurve und ohne Legende, im Spiel angesehen: "Ja, alles passt".
- Angeboten, ohne Antwort und nicht gezeichnet: Nadel, Brustpflaster, Tubus und Maske in der Liste; Zeitachse, die mit 2 min beginnt und mitwächst.
- Selbst gesehen: Bei einem kurzen Verlauf drängen sich die Kurven am rechten Rand, und mehrere Verbände rutschten links vor den Beginn des Verlaufs. Das zweite erledigt die Liste.
- Das Gegenlesen hatte zwei Lücken im Verlauf genannt (erste 5 s, zwei gleiche Maßnahmen in 5 s). Mit der Liste fällt die zweite weg, die erste beim Bauen mit beheben.

**Log (Nutzer, 01.01.2027):** "dass die Mod den Lock nicht zu voll ballert", "soll jeder Lock Eintrag ein Präfix mit dem Namen haben". Gezählt am Log dieser Workbench: Von 42.297 Zeilen waren 34.495 Messwerte der Testwelt. Von der Mod kamen 8, davon 6-mal und 2-mal wortgleich dieselbe Warnung, künftig je einmal.

- Die Mod schreibt nur noch über `EV_Log`: "[Casualty Scenario]" davor, derselbe Satz einmal je Welt. Die Warnung vor frühem Tod nennt die Zeit in Stufen von 5 s, sonst wäre jede Sekunde ein neuer Satz.
- Die Testwelt schreibt über `EV_Mess`: "[Casualty Scenario Test] EV_MESS" davor. Messwerte, die stehen bleiben, kommen nur alle 30 s, an diesem Log gerechnet 6.048 statt 34.495 Zeilen.
- `ev test` findet jedes `Print`, das daran vorbeigeht (V24).
- Zugeordnet: `OverlayWidget ... invalid slot GridWidgetSlot` kommt vom Inventar des Spiels (alle 86 Zeilen innerhalb von 30 s nach dessen Öffnen), `EditBoxFilterComponent` vom Asset-Browser.
- Gegengelesen von `skript-pruefer` (zwei Runden, Liste und Log): in `mod/` zwei Fehler im Log-Umbau, dazu die Testwelt und die Kürzung in `ev log --suche`. Alle behoben, die Behebung ist nicht noch einmal gegengelesen.
- Verworfen: Ist die Vorlagendatei kaputt, lädt jeder Zugriff sie neu, und das Spiel könnte jedes Mal selbst melden. Die Datei liegt im Paket, der Fall tritt nicht auf.
- Noch zu tun in Phase 4: das Präfix in `docs/skript.md` und `docs/vorlagen.md` nennen.

Überblick und Log sind nach einem Neustart der Workbench übersetzt (07:48, `logs_2027-01-01_07-48-49`): 0 Fehlerzeilen, 6 bekannte von Spiel und ACE.

**Ansehen (Nutzer, Testwelt `mod-test/Worlds/EV/EV_Messwelt.ent`, nichts bedient sich von selbst):**

| Figur | Wann | Zu sehen |
|---|---|---|
| zweite Reihe, 1. (Versorgt) | ab 90 s | Kochsalz als blaue Fläche, Streifen am Arm, Tubus, Maske, CPR-Bahn zwischen 55 und 72 s, Liste mit Wirkstufen |
| zweite Reihe, 3. (Gesund mit Morphin) | ab 20 s | große Ansicht, Marke "keine Wunden" |
| zweite Reihe, letzte (Liste) | ab 100 s | 16 Einträge in zwei Spalten, "4 weitere nicht gezeigt" |
| vordere Reihe, letzte (Schmerz) | ab 25 s | Epinephrin steigt an, Höhepunkt |

**Angesehen (Nutzer, 01.01.2027, `logs_2027-01-01_15-09-01`, rund 2 1/2 min): "Ja, alles passt".** Dazu aus dem Log, gelesen alle 10 s am Server:

| Zeile | Ergebnis |
|---|---|
| V3, Versorgt | 2 Tourniquets, Verband, Morphin, Epinephrin, Riechsalz: je einmal, Ort stimmt, Zeitpunkt auf 1 s. Kochsalz von 50 bis zwischen 140 und 150 s, CPR bei 60 und 70 s |
| V5, Schmerz | Epinephrin 99 % nach 19 s, 85 % nach 39 s, 24 % nach 89 s. Zwischen 109 und 119 s nicht mehr wirksam, erwartet 118 s |
| V6, Stirbt | Riechsalz 17 s vor dem Tod steht in der Liste und bleibt nach dem Tod stehen. Ob ACE es verworfen hat, steht nicht im Log |
| V7, Liste | bei 90 s 16 Einträge und 2 weggefallen (beide Riechsalz), bei 100 s 4 (dazu Brust und Kopf), danach gleich |
| Gesund mit Morphin | Höhepunkt zwischen 54 und 64 s, erwartet 58 s |
| Log | ganze Sitzung 984 Zeilen, von der Mod eine, von der Testwelt 138. Keine Fehlerzeile unserer Skripte |

- Das zählt als Probe. Gemessen wird im Messlauf mit dem fertigen Code.
- `ZU_BREIT` hat alle 16 Zeilen der Liste gemeldet, das war ein Messfehler (V25). Umgerechnet ist die breiteste 169 von 228 breit. Die Messung ist berichtigt, aber noch nicht übersetzt.
- Der Lauf war auf Englisch. Deutsche Texte in der Liste hat im Spiel noch niemand gesehen.
- Neu im Log und von ACE: dem Tubus fehlt ein Material (`material/metal.gamemat`, `UTM_KingLT`), zwei Fehlerzeilen beim ersten Benutzen.

- **Entschieden (Nutzer, 01.01.2027, "ACE Bug in der mod absichern"):** `EV_AceSchutz.c` ist aus der Testwelt in die Mod gezogen, Eintrag in `plan.md`, Abschnitt 4.

**Probe 2 (01.01.2027, 16:08 bis 16:19, `logs_2027-01-01_16-04-26`, ganze Messliste 6.1 bis 6.5, zählt nicht als Messung):** durchgelaufen ohne Skriptfehler, 156 Prüfungen gut, keine Abweichung. Spiel auf Englisch.

- Zwei Erwartungen waren falsch und sind berichtigt, nicht die Mod: Bei einem per Skript gesetzten Verwundeten beginnt der Verlauf mit dem Ende des Einrechnens, nicht mit der Gabe (V5, so steht es im Mod-Plan, Abschnitt 3). Für K4 suchte die Auswertung im falschen Zeitfenster.
- P7, nur festgehalten: Ist der Schaden abgeschaltet, tut der Blutregler des Spiels nichts, unsere Wunde wird trotzdem gesetzt. Blut verliert die Figur so lange nicht, danach ist es nicht gemessen.
- Log des ganzen Laufs: 2 Zeilen von der Mod (Warnung vor frühem Tod, bei M2 und F5 zu Recht), 13.462 von der Testwelt.
- Nicht geprüft: echter Client und Dedicated Server, Panel an den Rändern des Bildschirms.

**Probe 1 (nur mit `m_bVonSelbst 1`):** Welt `mod-test/Worlds/EV/EV_Messwelt.ent`, rund 5 1/2 min, bis der Hinweis "Die Messung ist fertig" kommt. Das Fenster geht dabei 23 Mal von selbst auf und zu, nicht klicken und die Maus ruhig lassen. Danach von Hand: Maus über liegende und stehende Figuren, "Eigenschaften bearbeiten" an einer Figur, Vorlagenliste aufklappen. Auswerten mit `node werkzeug/ev.mjs log --suche=EV_MESS`, geplant ist der Lauf in `EV_Messlauf3.PlaneProbe1`.

Erwartet über die Messliste hinaus: M1 (drei verschiedene, alle Reiter angesehen) und M4 (krumme Werte) unverändert, M2 (Haken am linken Arm, Reiter gewechselt) linker Arm überall 0,3 und sonst nichts, M3 (Vorlage, dann zurückgesetzt) unverändert, M3b (drei verschiedene, Vorlage und wieder "keine") unverändert und in den Zeilen `ANZEIGE` erst ohne, dann mit, dann wieder ohne Haken, F7b Blut 50 % und weiter in der Pause.

## Hinweise

- Entschieden (Nutzer 31.12.2026, "Keine weiteren Medizinischen attribute"): Die Mod bietet keine Regler für Blutungstempo, Erholung und Bewusstlosigkeit an.
- Entschieden (Nutzer 01.01.2027, "Überall sichtbar lassen"): Diese drei Regler und "eigene Medizinwerte" des Spiels bleiben sichtbar. Die Folgen kommen in die Grenzen (Mod-Plan, 3.2).
- Entschieden (Nutzer 01.01.2027, "Ja, wie jeder Spieler"): Die eigene Figur des Game Masters weckt auch, solange er die Ansicht offen hat (Mod-Plan, Abschnitt 4).
- MikesUI (`B3F91C6A4E275D08`) auf Frage des Nutzers angesehen, nur die Workshop-Seite: Bibliothek für Oberflächen per Code, für 1.8.0.13, ohne Doku. Empfehlung: selbst bauen.
- Beim ersten Öffnen der Testwelt nachsehen, ob die Kartenfehler weg sind (V09).
- Doku danach: `docs/index.md` nennt die Seite Game Master noch leer, README und `workshop/TEXTE.md` sagen "no Game Master interface yet".

## Nachgeschlagen für die Reiter (01.01.2027, nur gelesen)

- Ein Reiter ist eine Kategorie (`SCR_EditorAttributeCategory` mit Name, Symbol, `m_iPriority`; Charakter 90). Ab zwei Reitern zeigt nur der aktive seinen Namen, 250 breit, die anderen nur ihr Symbol (`AttributesDialog.layout`:8, `SCR_AttributesEditorUIComponent.c`:489). Jeder Reiter braucht also ein gutes Symbol.
- Es entfallen gegenüber `plan.md`: Kontextaktion, Modus, Filter in `GetVariables`, Fenstertitel, Ausblenden und das Risiko der zwei Anfragen in falscher Reihenfolge. Es bleiben Attribute, Anwenden nach `GetOnAttributesConfirm`, Rechteprüfung, Hinweis unter 45 s.
- `SCR_BloodEditorAttribute` (.c:8 und :42) zählt ab `GetDamageStateThreshold(DESTROYED)`. Das ist mit ACE 0, der Regler zeigt also direkt den Füllstand (gemessen in Probe 1, V14). Kein Eingriff nötig: Das Spiel schreibt ihn vor unserem Anwenden, und nicht gesendete Felder liest der Server vor dem Heilen aus der Figur.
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
- 01.01.2027: Stopp 1 freigegeben.
- 01.01.2027: Punkt 1 gebaut und übersetzt, Messlauf für Probe 1 vorbereitet.
- 01.01.2027: Probe 1 dreimal gelaufen. Entwurf um Tote, Ausgeheilte und viele Wunden ergänzt.
- 01.01.2027: Entwurf der dritten Runde angenommen und danach ohne Todesursache und Ablauf vereinfacht. Punkt 3 geschrieben.
- 01.01.2027: Überblick vom Nutzer im Spiel angesehen. Entwurf, vierte Runde: Liste der Behandlungen.
- 01.01.2027: Probe 2 und Messlauf (16:39 bis 16:51, auf Deutsch) ohne Abweichung, `messung.md` geschrieben. Handprobe ohne Probleme, nur der Hinweis bei zu frühem Tod wurde gekürzt.
- 01.01.2027: Schutz vor dem ACE-Absturz in die Mod übernommen, mit dem gekürzten Hinweis im Spiel angesehen. Stopp 2 vorgelegt.
- 01.01.2027: Stopp 2 freigegeben, dokumentiert: `docs/game-master.md` mit vier Bildern (aus `bilder/` zugeschnitten), übrige Seiten, README, Änderungsliste und Workshop-Text nachgeführt.
