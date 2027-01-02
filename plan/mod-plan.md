# Mod-Plan: Casualty Scenario, Verwundete für die Massenlage (ACE)

Stand 02.01.2027. Alle fünf Schritte sind fertig: gebaut, in der Workbench gemessen und in den wichtigsten Abläufen auf einem eigenen Server mit einem Client. Was offen ist, steht in Abschnitt 15.
Grundlage: Skripte des Spiels, ACE Dev 1.5.44 (ACE Core Dev 1.5.45) und installierte Vorbilder auf diesem Rechner, dazu die ACE-Einstellungen der Missionen (`ace_einstellungen.txt`).
Alle Zeiten gelten für diese Einstellungen. Was gemessen und was nur gerechnet ist, steht in Abschnitt 7 und in `schritte/*/messung.md`.

Teil A sagt, was die Mod kann. Teil B sagt, wie sie gebaut wird. Beide zusammen genügen für eine frische Sitzung.

---

# Teil A: Was die Mod kann

## 1. Ziel

Anrückende Truppen und Sanitäter finden zahlreiche Verletzte verschiedener Klassen vor und beginnen zu behandeln. Dazu gehören Tote und so schwer Verletzte,
dass sie nur überleben, wenn sich sofort jemand ausschließlich um sie kümmert. Bis die Truppe eintrifft, bleibt der Zustand jedes Verletzten stehen.

## 2. Grundsätze (Vorgaben des Nutzers)

1. **ACE ist Pflicht** und rechnet alles. Die Mod setzt vorhandene Werte und stellt Menüs dafür bereit. Sie erfindet keine Verletzungen und keine Formeln.
2. **Für Spieler ändert sich nichts:** keine Anzeige, keine Behandlung, keine Bedienung.
3. **Server-Einstellungen dürfen überschrieben werden, aber nur an der einzelnen Figur** und nur das Tempo der Verschlechterung (Abschnitt 5). Die Einstellungen der Mission und alle anderen
   Figuren bleiben unberührt.
4. **Alles geht auch per Skript.** Eine vorbereitete Mission läuft ohne Game Master, er kann aber jederzeit eingreifen.
5. **Kein Vorleben:** Ein gesetzter Verwundeter bringt keine Tourniquets und keine Medikamente aus der Vergangenheit mit. Was ab dann geschieht, darf angezeigt werden. Nutzer, 01.01.2027: "gemeint ist, dass die generierten patienten keinen verlauf haben. Der verlauf darf trotzdem angezeigt werden".
6. **Nur Verletzungen und die Pause.** Nutzer, 31.12.2026: "Die Mod soll keinen NPC zum sterben verurteilen. sie soll ihm nur die wunden geben die sehr wahrscheinlich zum tode führen." und
   "Die Mod soll also wirklich nur Wunden und verletzungen festlegen. Keine weiteren Medizinischen attribute."
   Prüffrage für jedes Feld: Setzt ACE diesen Wert nach einem echten Treffer selbst, und entscheidet danach allein ACE, wie es weitergeht? Nur dann gehört es in die Mod.
   - Ja: Wunden, bisheriger Blutverlust, Pneumothorax, verlegter Atemweg, Bewusstlosigkeit, Schmerz.
   - Nein, gestrichen: "nicht zu retten" mit Frist, wach halten, Herzstillstand, "Herzstillstand statt Tod", Regler für Blutungstempo, Erholung und Bewusstlosigkeit.
7. **Mindestens 45 Sekunden.** Nutzer, 31.12.2026: "Sobald der freeze aufhört, darf ein verwundeter nach frühestens 45 sekunden ohne behandlung sterben." Das gilt für jede Vorlage und wird über Wunden und Blutverlust erreicht, nie über einen Schutz an der Figur.
8. **Tote sind erlaubt, die Verteilung ist einstellbar.** Nutzer, 31.12.2026: "Die Mod darf auch tote spawnen. Es soll einstellbar sein wie die verteilung der unterschiedlichen verwundungen und tot ist."
9. **Sichten muss möglich sein.** Die Klasse (T1 bis T4) steht nur an der Vorlage, als Auswahlhilfe. Die Figur trägt sie nicht: Wer sichtet, erkennt sie am Befund.
   Reihenfolge: T1 sofort, T2 dringend, T3 leicht, T4 kaum zu retten (bestätigt vom Nutzer, 01.01.2027: "nur intern relevant", "bleiben wie bisher"). In der Auswahl stehen die deutschen Sichtungskategorien mit Farbe, nicht T1 bis T4: "SK I: Oberschenkel, starke Blutung" mit rotem Punkt, SK II gelb, SK III grün, SK IV blau, Tote schwarz mit "Tot:" (Nutzer, 01.01.2027: "können wir mit Deutschen texten und farbe arbeiten", "[farbpunkt] SK I: (Verletzung)"). Die Bedeutung steht im Beschreibungstext darunter.
10. **Keine Lags.** Nutzer, 01.01.2027: "Teste bitte auch noch mal was die Mod an perdormance vom server und vlient zieht. Es sollte zu keinen laggs kommen". Gemessen wird auf Server und Client, immer im Vergleich zu gleich vielen Figuren ohne unsere Werte. Ergebnis (`schritte/5_mehrspieler/messung.md`, Lauf 4): kein Unterschied zu gleich schwer Verwundeten ohne die Mod, Pausierte entlasten den Server.

## 3. Game Master

### 3.1 Weitere Reiter in "Eigenschaften bearbeiten"

Kein eigener Menüpunkt und kein eigenes Fenster. Nutzer, 01.01.2027: "unser menü kann weitere tabs im vorhandenen werden. dann brauchen wir keinen Verwuendungen menüpunkt und nemen eigenschaften bearbiten".
Drei Reiter neben "Charakter": Verwundung (Vorlage, tot, Pause, Verlangsamung), Wunden, Zustand (Atmung, bewusstlos, Schmerz). Bei jedem NPC und jedem Spieler, auch bei mehreren zugleich.

| Bereich | Einstellbar | Standard |
|---|---|---|
| Vorlage | fertige Fälle aus Abschnitt 7 | keine |
| Wunden | 17 Körperteile, je keine / leicht / mittel / schwer | wie vorgefunden |
| Blutverlust | der vorhandene Regler "Blut" im Reiter Charakter. Er zeigt direkt den Füllstand: 75 dort sind 75 % (gemessen 01.01.2027, vorher falsch als 69 gerechnet). 0 ist tot | wie vorgefunden |
| Atmung | Pneumothorax in %, Spannungspneumothorax, Zunge verlegt, Erbrochenes | wie vorgefunden |
| Zustand | bewusstlos (nur setzen, aufwachen lässt ihn ACE), Schmerz; tot | nach ACE |
| Pause | nein / bis ein Spieler näher kommt / bis von Hand oder per Skript geweckt; Radius | nein; Radius 5 m |
| **Verlangsamung** | **aus / an**, dazu Faktor 2 bis 50. Endet mit der ersten Blutstillung (Abschnitt 5) | **aus; Faktor 10, sobald sie an ist** |

- Nur geänderte Felder werden geschrieben. Eine laufende Behandlung bleibt also erhalten.
- Ändert sich nur der Ablauf (Pause, Radius, Verlangsamung, Wecken), wird kein neuer Fall gesetzt, und ACE rechnet nichts neu ein.
- Ohne Pause wirkt ein neuer Fall nach 5 s, denn so lange fällt die Figur um. Mit Pause rechnet ACE vorher 60 s ein, damit die Werte beim Auffinden passen.
- Nach der Wahl einer Vorlage gilt genau das, was im Fenster steht, auch wenn danach noch Felder geändert werden.
- Eine Vorlage heilt zuerst alles und setzt dann ihren Fall. Sie schaltet die Pause auf 5 m ein, die Verlangsamung bleibt aus.
- Bei Spielerfiguren schaltet eine Vorlage keine Pause ein.
- **"Gemischt"** im Feld Vorlage verteilt die Fälle und Toten nach der Voreinstellung (Abschnitt 8) auf die ausgewählten NPC. Neue Figuren entstehen dabei nicht. Entscheidung des Nutzers vom 01.01.2027 auf die Frage, ob auch der Game Master in der laufenden Mission eine Massenlage setzen kann: "Auf Auswahl verteilen". Ein eigenes Objekt zum Platzieren gibt es nicht. Gemessen in Schritt 4. Es braucht mindestens zwei NPC, Spieler in der Auswahl bleiben unverändert.
- Heilen bleibt der Eintrag im Rechtsklick. Geweckt wird mit Pause "nein".

### 3.2 Was sich an den vorhandenen Anzeigen ändert

- **Das Rechtsklickmenü bleibt ganz, wie es ist**, auch Heilen, Bluten lassen und Blutung stoppen. In den Eigenschaften kommen nur unsere Reiter dazu.
- **Aus dem Panel beim Überfahren einer Figur verschwinden fünf Zeilen:** Gesundheit, Blut, Resilienz, Gehirn, Vitaldaten (Nutzer, 01.01.2027, rot markiert im Bild). Ihren Platz nimmt der medizinische Überblick ein (3.3). Bei Fahrzeugen bleibt alles.
- Die vier Regler "eigene Medizinwerte", Bewusstlosigkeit, Blutungstempo und Erholung bleiben überall sichtbar (Nutzer, 01.01.2027: "Überall sichtbar lassen").
  Folge, gehört in die Grenzen: Blutungstempo ersetzt an der Figur die 1,15 des Servers, dann gelten unsere Zeiten und die 45 s nicht. "Bewusstlosigkeit aus" tötet einen schon Bewusstlosen sofort (`SCR_CharUnconsciousnessEditorAttribute.c`:58).
- An einem Pausierten gelten die alten Einträge so: Heilen macht ihn gesund und beendet die Pause. Blut und "Blutung stoppen" wirken, die Pause bleibt. Eine neue Blutung durch "Bluten lassen" läuft erst nach dem Wecken. Gemessen am 01.01.2027 (A1).

### 3.3 Medizinischer Überblick beim Überfahren

Entwurf zum Ansehen: `schritte/3_oberflaeche/entwurf.html`. Der Nutzer hat ihn am 01.01.2027 angenommen ("Passt so"), gebaut wird nach Anordnung A, neben dem vorhandenen Panel.

- Bei jeder Figur, NPC und Spieler, nur für den Game Master. Wer keine Wunde hat und normale Werte, bekommt eine kurze Fassung. Schmerz steht dort dabei: ACE lässt ihn bis zu 15 min nachklingen, auch wenn alle Wunden zu sind.
- **Zustand:** pausiert, verlangsamt, normal oder tot; Bewusstsein, Atemweg, Lunge, Schmerz, Gehirn; Körperbild mit den Wunden und ihrer Blutung.
- **Die Wunden zeigt eine gezeichnete Figur, keine Liste** (Nutzer, 01.01.2027: "Ein blutungszeichen und farbe der region könnten blutung und verletzungsgrad anzeigen"). Farbe je Region für die schwerste Wunde, ein bis drei Tropfen für ihre Blutung, ein weißer Streifen quer über Arm oder Bein für das Tourniquet (Nutzer: "das war offensichtlicher"). Form nach dem Entwurf, dritte Runde, angenommen am 01.01.2027 ("der plan ist okay und kann starten").
- An der Figur ist auch zu sehen, was gerade angelegt ist: ein Kochsalzbeutel direkt am rechten Arm (Nutzer: "Saline geht nur eine, die ist dann direkt am arm, nie am bein"), Larynxtubus, Sauerstoffmaske (Nutzer, 01.01.2027: "können wir auch eine grafik mit einbauen, wenn wir saline, tubus, o2 maske haben").
- **Eingeteilt wird nach Körperregion**, so wie man verbindet: Kopf, Oberkörper, Unterkörper, linker und rechter Arm, linkes und rechtes Bein (Nutzer, 01.01.2027: "Im overview reicht körperregion wie man sie auch verbindet"). Je Region die schwerste Wunde und was die Region zusammen verliert.
- **Tote zeigen dasselbe wie Lebende:** Status "tot", alle Werte (Puls und Atmung 0) und den Verlauf bis zum Tod. Auch die Liste der Behandlungen bleibt stehen. Eine Todesursache oder einen Ablauf des Geschehenen gibt es nicht (Nutzer, 01.01.2027: "Wir brauchen keine funkiton zur ermittlung der ursache oder mehr infos die extra berechnet und gespeichert werden müssen").
- **Verlauf der letzten 10 Minuten ohne die Zeit in der Pause** (Nutzer, 01.01.2027): Kurven für Blut, Puls, Blutdruck, SpO2 und Atmung, darunter CPR und die Behandlungen.
- **Behandlungen stehen als Liste im Verlauf, nicht als Balken** (Nutzer, 01.01.2027: "Medication und bandage (ort) in den verlauf (wenn daten von ace vorhanden), keinen graphen. Saline mit in den blood graphen integieren"): Zeit, was, Körperregion, bei Medikamenten die Wirkstufe (Nutzer: "steigt an, höhepunkt, etc"). Zwei Spalten, höchstens 16 Einträge; darüber fallen zuerst Riechsalz, dann Verbände, dann Medikamente ohne Wirkung weg. Kochsalz ist eine Fläche in der Blutkurve. Wer ein Medikament bekommen hat, das noch wirkt, hat auch ohne Wunde die große Ansicht. Beide Spalten sind gleich lang. Form nach dem Entwurf, achte Runde, angenommen am 01.01.2027 ("Ja, so bauen"), gebaut und im Spiel angesehen ("Ja, alles passt").
- Der Verlauf beginnt mit dem Wecken, bei anderen Figuren mit der ersten Blutung oder Behandlung. Mit dem Tod bleibt er stehen, mit dem Heilen ist er gelöscht.
- Die Stärke der Blutung heißt so wie bei den Sanitätern (Schwellen des Spiels). Resilienz und Gesundheit stehen nicht mehr als Zahl da: "Bewusstsein" und die Wunden sagen dasselbe.

## 4. Pause

- Der Zustand ist eingefroren (Nutzer, 31.12.2026: "Ist ein patient freezed ist sein zustand eingefroren"). Für diese Figur vergeht keine ACE-Zeit: kein Blutverlust, kein Gehirnschaden, keine Erholung, Kreislauf und Lunge stehen, Medikamente altern nicht und wirken nicht weiter, die Sperrzeit nach dem Erbrechen läuft nicht. Die ACE-Werte bleiben eingetragen.
- **Sie beginnt nur auf Befehl:** durch ein Skript, durch den Game Master oder durch die Einstellung eines vorbereiteten Falls in der Mission. Entfernt sich ein Spieler, setzt sie nicht wieder ein. Nutzer, 01.01.2027: "freeze setzt nicht wieder ein, wenn spieler sich entfernt. Freeze startet nur per befehl durch script oder gm".
- Hat eine Figur beim Pausieren schon Medikamente, steht auch deren Wirkung still und läuft nach dem Wecken an derselben Stelle weiter. Nutzer, 01.01.2027: "Hat ein NPC medikamente und wird dann eingefrohren, dann soll auch die wirklung still stehen".
- Kommt zum ersten Mal ein Spieler in den Radius, der lebt und wach ist, läuft ACE ab dort weiter: normal, oder verlangsamt, wenn das an ist. Ein Spieler, der selbst ein unversorgter Verwundeter ist, zählt nicht mit.
- Nicht geweckt wird durch die Kamera des Game Masters, den Verwundeten selbst und andere NPC. Eine Behandlung weckt immer.
- Die eigene Figur des Game Masters weckt wie jeder Spieler, auch solange er die Game-Master-Ansicht offen hat (Nutzer, 01.01.2027: "Ja, wie jeder Spieler"). Ein übernommener NPC auch.
- Der Abstand zählt räumlich, auch durch Wände und aus Fahrzeugen. Eine eigene Grenze für die Höhe gibt es nicht (Nutzer, 01.01.2027: "wir bleiben bei 5 in alle richtungen").
- **Jeder zugefügte Schaden beendet die Pause**, auch wenn kein Spieler in der Nähe ist. Nutzer, 01.01.2027: "jeder zugefügter schaden sollte freeze beenden auch wenn kein spieler nah genug". Das gilt für Schuss, Splitter, Explosion, Schlag, Feuer, Sturz und Fahrzeug, gleich von wem.
  Nicht gemeint sind die eigene Blutung, der Aufprall beim Umfallen gleich nach dem Setzen und das bloße Bewusstlosmachen per Skript. Auch ein Treffer, den die Weste abfängt, weckt. Brennt jemand schon, wenn seine Pause beginnt, steht das Feuer mit still. Gebaut und gemessen in Schritt 2 (`schritte/2_faelle/messung.md`, Nachtrag).
- Der Koffer (Medical Kit) geht im Spiel erst, wenn nichts mehr blutet, und heilt in den Missionen nur bis 50 %. Geweckt hat dann schon der Verband.
- Vor der Pause rechnet ACE Puls, Blutdruck und Sättigung kurz auf die Verletzung ein, das Blut steht dabei schon. So passen die Werte beim Auffinden.

## 5. Verlangsamung

Entscheidung des Nutzers vom 31.12.2026: ein Schalter, Standard **aus**. Ist er an, gilt **Faktor 10**. Beispiel: Oberschenkel schwer, 75 % Blut, ohne Hilfe tot nach 1:22 min, verlangsamt
nach 13:19 min.

- Sie wirkt auf alle Ursachen der Verschlechterung: Blutverlust, Pneumothorax, Erbrechen, sinkende Sättigung bei verlegtem Atemweg, Gehirnschaden.
- Sie wirkt nie auf die Behandlung: Verbände, Infusion, Medikamente, Wiederbelebung und Erholung laufen normal schnell. Ist der Atemweg frei, steigt die Sättigung normal.
- **Sie endet mit der ersten Blutstillung** und kommt von selbst nicht wieder. Nutzer, 01.01.2027: "verlangsamung wird deaktiviert, wenn erster verband oder TQ angelegt wird. also erste blutungsstillende maßnahmen eingeleitet werden". Gebaut und gemessen in Schritt 3.
  Es zählen Verband und Tourniquet, gleich ob Spieler oder NPC ihn anlegt. Danach läuft alles an dieser Figur normal, auch eine zweite Wunde oder ein Pneumothorax. Andere Handgriffe beenden sie nicht, auch nicht "Blutung stoppen" des Game Masters.
- Die Anzeige für Sanitäter bleibt richtig: Eine schwere Blutung heißt weiter "schwer", das Blut sinkt nur langsamer.

Verworfen: der vorhandene Regler "Blutungstempo". Er wirkt nur auf Blut, ersetzt an der Figur die 1,15 des Servers, und eine schwere Wunde erscheint den Sanitätern als "leichte Blutung".

## 6. Einstellungen der Missionen

An der Figur ändert die Mod nur das Tempo, und nur wenn die Verlangsamung an ist.

| Einstellung | Wert | Folge | Verlangsamung wirkt darauf |
|---|---|---|---|
| `m_bCardiacArrestForAIEnabled` | 0 | NPC stirbt sofort beim Herzstillstand, keine Wiederbelebung möglich. Ein NPC ist also nur vorher zu retten. Mit 1 (gemessen 01.01.2027, Oberschenkel schwer): Herzstillstand nach 82 s, tot nach 123 s, mit Tourniquet, Kochsalz und Herzdruckmassage schlugen alle sechs Herzen wieder | nein |
| `m_fBleedingRateScale` | 1,15 | 15 % schnellere Blutung | ja |
| Pneumothorax je Minute | 70 %, Schritt 22 %, Ende bei 85 % | schneller als ACE-Standard | ja |
| Gehirnschaden bei Herzstillstand | 0,333 je Sekunde nach 10 s | im Spiel wirkt die Hälfte, weil die Gehirnzone Hypoxie nur mit Faktor 0,5 annimmt (gemessen 31.12.2026): tot nach 10:11 min. Trifft nur Spieler und Missionen mit Herzstillstand für KI | ja |
| `m_fBloodRegenScale` | 0 | Blut kommt nur per Infusion zurück | nein |
| `m_bInstantUnconOnMassiveBleeding` | 1 | Hals und Leistenschlagader: sofort bewusstlos | nein |
| `m_bSecondChanceForAIEnabled` | 0 | zerstörte Zone an Kopf, Brust oder Bauch tötet den NPC | nein, Wunden lassen mindestens 10 % der Zone stehen |
| Wiederbelebung, Defibrillator, Medikamente, Verbände | - | Sache der Sanitäter | nein |
| SpO2-Schwellen `m_fSpO2` (instabil, kritisch, Herzstillstand) | fehlen in `ace_einstellungen.txt` | sie gelten dann als 0 statt 85 / 75 / 65 (im Spiel ausgelesen 31.12.2026): Sinkende Sättigung macht niemanden bewusstlos oder tot, bei 71 % ist die Figur noch "stabil" | nein |

## 7. Vorlagen

Liste in einer Konfigurationsdatei, frei änderbar, auch die Namen der Klassen. "Tot nach" gilt ab dem Wecken, ohne Hilfe, für NPC mit den Einstellungen aus Abschnitt 6. Im Spiel gemessen (01.01.2027, `schritte/2_faelle/messung.md`): alle Werte beim Auffinden, alle Zeiten "normal" und sieben Zeiten "x10". Nur gerechnet sind die x10-Zeiten von Atemweg, Pneumothorax, Unterarm und Hand. Kein Fall liegt unter 45 s, das prüft `ev test`.

| Klasse | Fall | Beim Auffinden | Tot nach, normal | Tot nach, x10 |
|---|---|---|---|---|
| T1 | Oberschenkel schwer, Blut 75 % | wach, HF 80, 70 mmHg | 1:22 min | 13:19 min |
| T1 | Bauch schwer, Oberarm leicht, Blut 80 % | wach, HF 80, 75 mmHg | 0:54 min | 8:35 min |
| T1 | Bauch mittel, Blut 75 % | wach, 70 mmHg | 1:40 min | 16:18 min |
| T1 | Hüfte schwer, Blut 75 % | wach, HF 80, 70 mmHg | 0:58 min | 9:20 min |
| T1 | Spannungspneumothorax 22 %, Brust mittel, Blut 85 % | wach, HF 88, 40 mmHg | 1:34 min | 15:07 min |
| T1 | Atemweg verlegt, Kopf mittel, Blut 85 % | bewusstlos, atmet nicht | 6:35 min | 1:05 h |
| T2 | Pneumothorax 22 %, Brust leicht, Blut 90 % | wach, HF 88 | im Mittel 3:12 min (2:01 bis 4:18) | im Mittel 35 min (29 bis 42:35) |
| T2 | Unterschenkel und Unterarm mittel, Blut 85 % | wach, 79 mmHg | 2:00 min | 19:38 min |
| T3 | Unterarm leicht, Blut 100 % | wach, unauffällig | 9:53 min | 1:38 h |
| T3 | Hand leicht, Blut 100 % | wach, unauffällig | 16:27 min | 2:44 h |
| T4 | Brust, Bauch, Oberschenkel, Oberarm und Kopf leicht, Spannungspneumothorax 44 %, Blut 85 % | bewusstlos, HF 103, 46 mmHg, Atmung 26, SpO2 89 % | 0:52 min | 8:12 min |
| Tot | Kopf und Brust schwer | tot | - | - |

- **T4** heißt: stirbt sehr wahrscheinlich, ist aber zu retten, wenn sofort jemand nur für ihn da ist. Nötig sind Nadel, fünf Verbände und Brustpflaster, danach Infusionen.
  Gerechnet mit angenommenen 8 s je Handgriff (berichtigt 01.01.2027, vorher fehlte der Minutenwurf von ACE für die Lunge):
  Kommt das Brustpflaster gleich nach der Nadel, überlebt er fast immer (98 bis 100 %), wenn die Hilfe spätestens 25 s nach dem Wecken beginnt. Ab 30 s stirbt er am Blutverlust.
  Kommt das Pflaster zuletzt, überlebt er bei Beginn nach 10 s zu 92 %, nach 20 s zu 81 %, nach 35 s zu 60 %: Zwei Würfe vor dem Pflaster können die Lunge auf den Höchstwert bringen, das ist in ACE sofort Herzstillstand.
  In der Handprobe (01.01.2027) brauchte ein geübter Spieler 8,5 bis 9,6 s je Handgriff und rettete beide T4, obwohl er mit Verbänden begann.
  Ohne Verbände stirbt er. Bewusst gibt es keine Frist und keinen Schalter.
- **Keine offene Leistenschlagader.** Sie blutet in ACE erst unter 60 % der Zone und tötet dann selbst bei vollem Blut nach rund 0:31 min, also immer vor den 45 s. Dasselbe gilt für den Hals ab "mittel" (0:41 min), am Hals geht nur "leicht" (1:19 min).
- **Eigene Zusammenstellungen** können unter 45 s fallen. Die Mod ändert daran nichts, sie warnt: per Skript im Log mit "[Casualty Scenario]" davor, im Fenster des Game Masters mit einem Hinweis (Schritt 3).
- **Kein Schmerz in den Vorlagen.** Nutzer, 01.01.2027: "Schmerz nur bei spielern relevant im ui". Das Feld bleibt für eigene Fälle.
- **Tote** werden als Tote gesetzt. Das Spiel räumt Leichen nach 10 Minuten weg, diese sind davon ausgenommen. Wer erst später stirbt, wird wie üblich weggeräumt.
- Pneumothorax: ACE würfelt je Minute, der erste Wurf kommt 0 bis 60 s nach dem Wecken. Mit Spannung verschlechtert jeder Wurf, ohne 73 %. Beim Fall mit Spannung stirbt er vorher am Blutverlust, die Zeit ist deshalb fest.
- Beim verlegten Atemweg fehlen in den Missionen die SpO2-Schwellen (Abschnitt 6): Er stirbt an der Kopfwunde, ohne Wunde gar nicht. Mit den Schwellen von ACE wären es 5:30 min, verlangsamt 55 min.
- Wer nur bewusstlos gesetzt ist, kann nach ACE-Regeln von selbst wieder aufwachen. Das ist gewollt.

## 8. Vorbereitete Mission

Alles läuft auf dem Server und mit denselben Einstellungen wie im Menü.

1. **Marker in der Workbench, ohne Skript.**
   - "Verwundeter": Figur, Vorlage oder eigene Werte, Pause, Verlangsamung. Er kann auch eine schon platzierte Figur nehmen.
   - "Massenlage": Fläche, Gesamtzahl und **Verteilung**. Einstellbar ist je Eintrag ein Anteil: für jeden einzelnen Fall der Vorlagendatei, für eine ganze Klasse oder für Tote. Die Plätze sind trocken, frei und höchstens rund 30 Grad steil, auch einen Meter ringsum (gemessen auf Arland).
     Voreinstellung bei 25 Figuren: 4x T1, 6x T2, 10x T3, 2x T4, 3 Tote. Sie steht in `Vorlagen.conf` und gilt auch für "Gemischt" beim Game Master (Abschnitt 3.1). Die Anteile werden genau eingehalten, gewürfelt wird nur, wer wo liegt. Per Skript geht dasselbe. Die Figuren erscheinen nacheinander, nicht alle auf einmal.
   - Die Pause heißt in den Feldern `NONE`, `DISTANCE`, `TREATMENT` (Nutzer, 01.01.2027: "Dann bieten sich NONE, DISTANCE, TREATMENT an"). Die Workbench speichert diese Namen in den Missionen, sie werden nie umbenannt.
2. **Scenario Framework:** zwei eigene Aktionen "Verwundung setzen" und "Wecken", etwa nach einem Auslöser. Ziel ist eine Figur, eine Gruppe oder ein Marker.
3. **Skript**, beschrieben in `docs/skript.md`. Alles davon ist gebaut:

```
EV_Verwundung v = EV_Verwundung.AusVorlage("T1_Oberschenkel");
v.SetzeWunde("LThigh", EV_Verwundung.WUNDE_SCHWER);
v.m_bPause = true;
v.m_fWeckRadiusM = 5;                          // 0 = nur von Hand oder durch Behandlung
v.m_fZeitfaktor = 0.1;                         // zehnmal langsamer, bis zum ersten Verband oder Tourniquet

EV_Verwundete.Setze(figur, v);                 // NPC oder Spieler
EV_Verwundete.Spawne(prefab, position, v);
EV_Verwundete.SpawneMassenlage(mitte, radius, anzahl);   // Verteilung, Ablauf und Figuren nach Wunsch dazu
EV_Verwundete.Pausiere(figur, 0);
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

ACE Medical Hitzones (65B343F799FB521B) wird nicht gebraucht, seit es die offene Leistenschlagader nicht mehr gibt. Die Missionen laden es trotzdem, Tests laufen deshalb mit Hitzones. Ohne Hitzones gelten dieselben Zeiten (gemessen 02.01.2027, E7).
Das sind die Ausgaben mit "Dev" im Namen. Entscheidung des Nutzers vom 31.12.2026: "wir nutzen dev". Die Release-Ausgabe hat andere Kennungen und wird nicht unterstützt.

```
Scripts/Game/EV/Kern/        EV_Verwundung (Daten), EV_Verwundete (Aufrufe), EV_VerwundeteSystem (Abstand)
Scripts/Game/EV/Ace/         die modded classes aus Abschnitt 11
Scripts/Game/EV/Editor/      Attribute, Anwenden, medizinischer Überblick
Scripts/Game/EV/Mission/     Marker, Szenario-Aktionen
Configs/EV/Vorlagen.conf     Fälle
Configs/Editor/...           Ergänzung von AttributeLists/Edit.conf, drei Reiter
UI/layouts/EV/               medizinischer Überblick
Prefabs/EV/                  Marker "Verwundeter" und "Massenlage"
```

## 10. Zustand setzen (nur Server)

Reihenfolge: anhalten -> heilen (nur bei Vorlage) -> Wunden -> Blut -> Pneumothorax -> Bewusstsein -> einrechnen lassen -> Atemweg -> Pause oder loslaufen.

- Zuerst anhalten: ACE würfelt beim Pneumothorax und beim Erbrechen sofort nach dem Anmelden, nicht erst nach einer Minute.
- Der Atemweg kommt zuletzt und wird immer ausdrücklich gesetzt, auch auf frei: Fällt eine Figur auf den Rücken, würfelt ACE ihn neu (30 % in den Missionen) und überschreibt unseren Wert.

| Was | Aufruf |
|---|---|
| Heilen | `FullHeal(false)`, beendet auch eine laufende Infusion |
| Wunde | `GetHitZoneByName(name).SetHealthScaled(x)`, dann `AddBleedingEffectOnHitZone(zone)`; leicht 0,8, mittel 0,6, schwer 0,3 |
| Blut | `GetBloodHitZone().SetHealthScaled(x)` |
| Pneumothorax | `ACE_Medical_VitalsComponent.SetPneumothoraxScale(x)`, `SetHasTensionPneumothorax(b)`. Nur `SetPneumothoraxScale` meldet die Figur beim ACE-System an, ein Spannungspneumothorax braucht deshalb immer auch einen Wert über 0 |
| Atemweg | `SetIsAirwayObstructed(b)` Zunge, `SetIsAirwayOccluded(b)` Erbrochenes |
| Bewusstlos | `GetResilienceHitZone().SetHealthScaled(0)` und `UpdateConsciousness()` |
| Schmerz | `ACE_Medical_GetPainHitZone().SetHealthScaled(1 - x)`. ACE rechnet nicht geradlinig: unter x = 0,2 kein Schmerz, darüber Stärke x / 0,667, ab 0,67 voll. Bei 0,5 also Stärke 0,75 und Puls 117,5 (gemessen 01.01.2027) |
| Tot | zuerst `SCR_GarbageSystem.GetByEntityWorld(e).UpdateBlacklist(e, true)`, dann `Kill(GetInstigator())` |

- Zonen: `Head Neck Chest Abdomen Hips LArm RArm LForearm RForearm LHand RHand LThigh RThigh LCalf RCalf LFoot RFoot`. "LeftArm" gibt es nicht.
- Zonen nie auf 0 setzen, sonst stirbt der NPC (Abschnitt 6).
- Blut unter etwa 26 % führt über den Puls (mehr als 220) sofort zum Herzstillstand. Ein Lebender braucht mindestens 27 %, im Menü 30 %.
- Blutung in ACE je Sekunde: 0,325 x Höchstwert der Zone x (1 - Zustand), bezogen auf 3000 Blutpunkte, dazu die 1,15 des Servers. Höchstwerte: Brust, Bauch, Hüfte 100, Oberarm und Oberschenkel 70, Unterarm und Unterschenkel 50, Kopf, Hand und Fuß 30.
  Voll zerstört also 32,5 / 22,75 / 16,25 / 9,75. Hals 125, Leistenschlagader 200 (nur zum Vergleich, die Mod setzt sie nicht). Oberschenkel und Unterarm sind im Spiel gemessen, die übrigen aus den Prefabs gelesen.

## 11. Pause und Verlangsamung

Je Figur ein Zeitfaktor `f`: 0 = Pause, 1/10 = verlangsamt, 1 = normal. Er liegt als `RplProp` an `SCR_CharacterDamageManagerComponent`, weil Schadenseffekte auch auf Clients laufen könnten.
Ohne Eintrag ist `f` = 1, und der ACE-Code läuft unverändert.

| Klasse (modded) | Stelle | Pause | Verlangsamt |
|---|---|---|---|
| `SCR_CharacterDamageManagerComponent` | eigener Aufruf zum Anhalten und `OnDamageEffectAdded(dmgEffect)` | alle fortlaufenden Effekte mit `SetActive(false)` anhalten, auch neu hinzukommende; beim Wecken nur die selbst angehaltenen wieder an | - |
| `ACE_Medical_BloodLossDamageEffect` | `EOnFrame(timeSlice, mgr)` | nicht ausführen | `super` mit `timeSlice * f` |
| `ACE_Medical_CardiacArrestDamageEffect` | `EOnFrame(timeSlice, mgr)` | nicht ausführen | `super` mit `timeSlice * f` |
| `ACE_Medical_PneumothoraxJob` | `OnUpdate(timeSlice)` | nicht ausführen | `f` aufsummieren, nur bei 1 `super` aufrufen (jeder zehnte Takt zählt) |
| `ACE_Medical_VomitJob` | `OnUpdate(timeSlice)` | nicht ausführen; danach `m_fNextVomitUpdateTime` um die Pause verschieben | wie Pneumothorax |
| `ACE_Medical_VitalStateMachine` | `OnUpdate(timeSlice)` | nicht ausführen | nur bei verlegtem Atemweg und nicht bei Herzstillstand oder Wiederbelebung: `timeSlice * f`, sonst normal |
| `ACE_Medical_Medication_SimulationJob`, `ACE_Medical_Dose` | `OnUpdate(timeSlice)`, `m_iAdministrationTimeMS` | nicht ausführen; beim Wecken den Zeitpunkt der Gabe um die Dauer der Pause nach hinten schieben | - |

- ACE führt je Figur einen eigenen Auftrag und merkt sich die Zeit auch bei übersprungenem Takt. Nach dem Wecken gibt es deshalb keinen Nachhol-Sprung.
- `SetActive` ist der Pausenschalter des Spiels für fortlaufende Effekte (das Tourniquet benutzt ihn). Er hält auch deren Uhren an: Eine Infusion läuft in der Pause nicht ab, und die Wartezeit der Erholung läuft nicht weiter.
  Ausweg, falls er nicht wirkt wie beschrieben: den Schaden in `HijackDamageHandling` verwerfen. Dann laufen diese Uhren weiter.
- Nicht `Unregister`/`Register` benutzen: Das legt den Zustand neu an und beginnt bei "stabil".
- Der ACE-Zustandsautomat rechnet jede Sekunde, der Pneumothorax jede Minute, und zwar für alle Betroffenen im selben Takt (gemessen).
- Einrechnen vor der Pause: Alles steht, nur der Zustandsautomat läuft etwa 60 s normal, dann steht auch er. Der Atemweg wird so lange frei gehalten und erst am Ende verlegt, sonst sinkt die Sättigung schon. Mindestens 5 s, weil ACE ihn beim Umfallen neu würfelt.
- Auch die Sperrzeit nach dem Erbrechen, das Abklingen von Medikamenten und das Blut auf der Kleidung stehen in der Pause (gemessen 01.01.2027).
- `EV_VerwundeteSystem` (`GameSystem`, nur Server): viermal je Sekunde Abstand der pausierten Figuren zu lebenden Spielerfiguren. Liste nur aus eingetragenen Figuren.
- Das System muss zusätzlich in `Configs/Systems/ChimeraSystemsConfig.conf` stehen, mit der Kennung des Originals `{86E953538A28A98D}` in der `.meta`. So macht es ACE.
- Behandlung weckt, immer vor dem `super`-Aufruf, sonst hält die Pause die neue Wirkung gleich wieder an:
  alle Verbrauchsgegenstände über `SCR_ConsumableItemComponent.ApplyItemEffect`, Medical Kit und Heilstationen über `SCR_HealSupportStationComponent.OnExecutedServer`, Wiederbelebung über `ACE_Medical_VitalsComponent.SetIsCPRPerformed(true)`, die drei Handgriffe am Atemweg über `PerformAction`.
  Dazu `SCR_CharacterDamageManagerComponent.SetTourniquettedGroup`: Legt ein Client ein Tourniquet an, kommt auf dem Server nur das an, ohne den Helfer (gemessen 02.01.2027, K7). Dort weckt auch das Abnehmen (K1).
- Schaden weckt: `SCR_CharacterDamageManagerComponent.OnDamage(damageContext)` für Treffer, Aufprall und Feuer, `ArmorHitEventDamage(type, damage, instigator)` für das, was die Weste abfängt (das Spiel meldet es nicht über `OnDamage`), `OnDamageEffectAdded` für anhaltendes Feuer und Gift.
  Nicht gezählt werden Blutung, Heilung, Erholung, Sauerstoffmangel, das Bewusstlosmachen per Skript (`TRUE` an der Resilienz) und der Aufprall in den ersten 5 s nach dem Setzen und nach Beginn der Pause.
- Heilen (`FullHeal`) und Tod löschen den Eintrag, die Figur gehört dann wieder ganz dem Spiel.

## 12. Game-Master-Oberfläche

Gebaut und im Spiel gemessen (01.01.2027, `schritte/3_oberflaeche/messung.md`), Vorlage setzen, Überblick und Übernahme auch auf einem echten Client (02.01.2027, `schritte/5_mehrspieler/messung.md`). Signaturen und Fundstellen: `schritte/3_oberflaeche/plan.md`.

| Teil | Weg |
|---|---|
| Reiter | drei eigene Kategorien (`SCR_EditorAttributeCategory`) und unsere Attribute in `AttributeLists/Edit.conf`. Ab zwei Reitern zeigt das Spiel nur beim aktiven den Namen, sonst das Symbol (`AttributesDialog.layout`:8). Geöffnet wird mit "Eigenschaften bearbeiten", ohne Eingriff. Aus der Spielerliste kommt dabei nicht die Figur, sondern ein Stellvertreter (`SCR_EditablePlayerDelegateComponent`): Unsere Attribute holen sich die Figur aus `GetControlledEntity()`, der Reiter Charakter fehlt dort. |
| Blut | `SCR_BloodEditorAttribute` bleibt der einzige Regler. Die Vorlage stellt ihn. Er zählt ab `GetDamageStateThreshold(DESTROYED)`, und das ist mit ACE 0 und nicht 20 % (gemessen 01.01.2027). Ein Eingriff ist nicht nötig: Das Spiel schreibt den Regler, bevor wir unseren Fall anwenden, und wir lesen das Blut vor dem Heilen aus der Figur. |
| Felder | eigene Attribute mit `ReadVariable`, `WriteVariable`. Jede Wunde ist eine eigene kleine Klasse: Das Spiel rät bei Figuren von mehrfach benutzten Klassen ab (`SCR_BaseEditorAttribute.c`:102), und `SetAttributeVariable` trifft je Klasse nur die erste. Die Vorlage füllt die anderen Felder über `UpdateInterlinkedVariables`. |
| Setzen | Der Server bekommt nur geänderte Felder, und zwar Feld für Feld, nicht Figur für Figur. `WriteVariable` sammelt daher nur, gesetzt wird einmal je Figur nach dem letzten Feld (`GetOnAttributesConfirm`). Was nicht geändert wurde, kommt aus dem Zustand der Figur. |
| Hinweis unter 45 s | eigene `SCR_BaseAttributeDynamicDescription` an Vorlage, Wunden, Blut, Pneumothorax, Spannung und Verlangsamung. Die Blutungsrate je Zone schickt der Server mit: ACE setzt die 1,15 nur dort. |
| Werte aus dem Panel | `SCR_EntityTooltipDetailType.CreateDetailType`: bei `CHARACTER` die fünf Einträge vor `super` aus `m_aDetails` nehmen, dazu den Trennstrich, der dann lose am Ende steht. Nur die Zeile abzulehnen reicht nicht, das Spiel aktualisiert auch abgelehnte und liefe bei den Vitaldaten auf `null`. |
| Überblick | `SCR_TooltipManagerEditorUIComponent`: ein zweites Widget neben dem ersten, weg in `ResetInfo`, aktualisieren in `OnMenuUpdate`. Gezeigt wird die Figur unter der Maus, denn das vorhandene Panel gehört bei Figuren in Gruppen der Gruppe. In das vorhandene Panel passt er nicht: Es ist 276 breit und darf höchstens 720 hoch werden. Kurven und Körperbild zeichnet ein `CanvasWidget` (Vorbilder im Spiel: `SCR_InputHelper.c`, `SCR_WaypointLinesEditorUIComponent.c`), eine fertige Silhouette gibt es nicht. |
| Daten dafür | alles vom Server, nur solange die Maus darüber steht: beim Überfahren einmal der ganze Verlauf, danach jede Sekunde der neue Stand. So bekommt kein anderer Spieler etwas davon, und es gibt nur eine Quelle. Aufgezeichnet wird am Server alle 5 s, höchstens 121 Werte je Figur, in der Pause nicht. |
| Rechte | Der Server prüft bei jeder Anfrage `GetManager().IsLimited()`. Das Spiel selbst prüft an diesen Stellen nicht. |
| Übernahme | Gibt ein Game Master einen übernommenen Verwundeten frei, schaltet `SCR_PlayerController.SetPossessedEntity` dessen KI ein. Danach legt die Mod ihn wieder hin und schaltet sie ab. Auf einem eigenen Server wirkt das Hinlegen erst nach rund 0,3 s, vorher gehört die Figur noch dem Rechner des Game Masters. Der Befehl wird deshalb alle 0,5 s wiederholt, bis sie liegt, höchstens 5 s (K8). |
| Fehler in ACE beim Übernehmen | ACE Dev bricht ab, wenn ein Game Master ohne eigene Figur einen Blutenden übernimmt: `SCR_BleedingScreenEffect` benutzt die Vitalwerte, bevor ACE sie setzt. Die Mod setzt sie vorher (Nutzer, 01.01.2027: "ACE Bug in der mod absichern"). Entfällt, sobald ACE es behebt. |
| Spielerfiguren | Für ACE ist ein übernommener NPC weiter ein NPC (`ACE_EntityUtils.IsPlayer`). Ein echter Spieler stirbt beim Herzstillstand nicht sofort, er wird bewusstlos und blutet weiter. |
| Texte | Sprachtabelle `Language/EV_localization`, angemeldet in der `addon.gproj`, deutsch und englisch. Die übrigen 11 Sprachen zeigen auf die englische. |

Damit sind Mehrfachauswahl, Gamepad und Netzwerk des Fensters schon vorhanden. `GameMasterEnhanced` ersetzt `ConfirmEditing` ohne `super`: Dort hängen wir uns deshalb nicht ein.

## 13. Marker und Szenario-Aktionen

- Marker: unsichtbare Entity mit den Feldern aus 3.1, arbeitet beim Missionsstart auf dem Server. Symbol nur in der Workbench.
- Spawnen: Figur stehend setzen, in eine eigene Gruppe aufnehmen, nach 1 s den Fall setzen. Hingelegt wird sie vom Fall selbst, ein Umwerfen vorher gibt es nicht (berichtigt 01.01.2027: `EV_Setze` setzt Wunden und legt hin in einem Aufruf). Nächste Figur nach 1 s. Liegend gespawnte Figuren hängen lange (Erfahrung aus MASCAS Trainer Plus).
- In einem geladenen Spielstand legen die Marker nichts nach: Das Spiel speichert erzeugte Figuren selbst (gemessen 01.01.2027). Die Marker kennen ihre Figuren danach nicht mehr, `Wecke()` wirkt nicht.
- **Spielstände sind eine Grenze der Mod** (Stopp 2 von Schritt 5, 02.01.2027: Die Pause wird nicht mitgespeichert). Nach dem Laden fehlen Pause, Verlangsamung, Blutung, Pneumothorax und Tourniquets, Blut und Wunden bleiben. Blutungen verlieren auch Figuren ohne die Mod. Wache stehen auf, ihre KI ist an.
- Szenario-Aktionen: abgeleitet von `SCR_ScenarioFrameworkActionBase` (berichtigt 01.01.2027: Die Sanitätsaktion des Spiels nimmt nur genau eine Figur und meldet bei Gruppen einen Fehler). Einzelheiten: `schritte/4_mission/plan.md`.
- An einem Auslöser gehören die Aktionen in "Trigger Actions" und brauchen ein Ziel. "Activation Actions" laufen schon beim Laden (gemessen 01.01.2027).
- KI: Bei Bewusstlosen schaltet das Spiel die KI selbst ab. Bei wachen Verwundeten `DeactivateAI()` und liegen lassen. Wacht jemand auf, schaltet das Spiel sie wieder ein (`SCR_ChimeraAIAgent.OnLifeStateChanged`): danach erneut abschalten.
- Kameraden: Eine neue Blutung ruft in der Gruppe von selbst einen Sanitäter (`SCR_AIInfoReaction_Wounded`). Für unsere Verwundeten wird das unterbunden, sonst weckt ein NPC sie.
- Feinde: Bewusstlose gelten dem Spiel als entwaffnet, wache Verwundete nicht. Feindliche NPC schießen also auf sie, wie auf jeden Verwundeten im Spiel.

## 14. Schritte

| Schritt | Inhalt | Fertig, wenn |
|---|---|---|
| 1 Kern messen (fertig) | Setzen, Pause, Verlangsamung nur per Skript, ohne Menü | drei NPC mit Oberschenkel schwer und Blut 75 %: normal tot nach rund 1:20 min, x10 nach rund 13 min, pausiert nach 15 min unverändert und danach wie normal |
| 2 Fälle (fertig) | alle Vorlagen, Tote, KI und Haltung, Wecken durch Abstand und Behandlung, Pause vollständig (Medikamente, Erbrechen, Kleidung), Felder zum Herzstillstand wieder ausbauen | jede Zeile aus Abschnitt 7 einmal gemessen, Tabelle berichtigt |
| 3 Oberfläche (fertig) | Entwurf, Reiter in den Eigenschaften, medizinischer Überblick mit Verlauf, Ende der Verlangsamung | jede Einstellung aus 3.1 wirkt an NPC und Spieler, die fünf alten Werte sind aus dem Panel weg |
| 4 Mission (fertig) | Marker, Szenario-Aktionen, "Gemischt", Beispielwelt mit 25 Verletzten (nur in `mod-test/`) | Welt läuft ohne Game Master, Eingriff geht |
| 5 Mehrspieler (fertig) | Spieler auf einem anderen Rechner, später Beitretende, Dedicated Server, Speichern und Laden, Leistung auf Server und Client | gemessen, was ohne Mitspieler geht. Mitspieler und ganze Mod-Liste prüft der Nutzer mit seiner Mission (01.01.2027) |

Stimmt die Messung in Schritt 1 nicht mit der Rechnung überein, zuerst diesen Plan ändern.
Hochgeladen wird nur mit dem Ja des Nutzers.

## 15. Noch nicht geprüft

- Mehrere Spieler oder Game Master zugleich, echte Leitung, ganze Mod-Liste: prüft der Nutzer mit seiner Mission (`schritte/5_mehrspieler/plan.md`, 6.7, Merkzettel `abend.md`). Zwei Clients mit einem Steam-Konto gehen auf diesem PC nicht.
- Fälle an echten Mitspielern (Missionstest des Nutzers). Die eigene Spielerfigur ist in der Workbench und auf einem Client gemessen.
- Blut auf der Kleidung bei später Beitretenden (N7). Nach dem Skript sehen sie in der Pause sauberere Kleidung als die anderen. Nur Optik.
- Auf einem eigenen Server: einzelne Felder der drei Reiter, mehrere Figuren auf einmal, "Gemischt" und die Spielerliste. In der Workbench ging alles.
- Freigeben eines Übernommenen bei hoher Verzögerung im Netz oder wenn der Game Master dabei die Verbindung verliert.
- Tourniquet abnehmen an Bewusstlosen und an Spielern auf einem eigenen Server. An lebenden NPC scheitert es am Spiel, auch ohne unsere Werte (gemessen).
- Wiederbelebung eines NPC mit Herzstillstand durch einen Spieler. Im Test setzte ein Skript die Herzdruckmassage.
- x10-Zeiten von Atemweg, Pneumothorax, Unterarm und Hand: nur gerechnet. Der Langlauf von rund 3 h ist freiwillig.
- Warum gesunde Figuren aus einem Slot des Scenario Framework weglaufen (Fehlerkatalog V32). Unsere Mod ist nicht beteiligt.
- Mehr als 100 Verwundete zugleich, andere Karten als Arland.
- Eigene Liste der Vorlagen in einem anderen Addon: gilt auf dem Server (gemessen), im Fenster nicht geprüft.
- SpO2-Schwellen der Missionen (Abschnitt 6): Der Nutzer hat außer `ace_einstellungen.txt` keine weiteren Einstellungen (31.12.2026). Es ist also davon auszugehen, dass sie fehlen. Dann gelten sie als 0: Eine Figur mit verlegtem Atemweg blieb auch unter 65 % "stabil" (gemessen).
- Defibrillator-Mod (`m_ACE_Medical_Defibrillation`): auf diesem Rechner nicht installiert, nicht gelesen. Betrifft Spieler, NPC nur in Missionen mit Herzstillstand für KI.
- Die Fenster von NIRE Advanced GM, GameMasterEnhanced und Advanced Medical Interface neben unserem. Die Werte auf dem Server sind mit allen dreien dieselben (gemessen).
- Spielstand mit Figuren, die der Game Master im Fenster verletzt hat. Vermutlich wie bei Markern (Abschnitt 13).
- Nach jedem ACE-Update die Klassen aus Abschnitt 11 ansehen.

Geklärt, aber nach einem ACE-Update neu anzusehen:

- Halber Gehirnschaden: geklärt, Faktor 0,5 der Gehirnzone für Hypoxie (im Spiel ausgelesen). In Skripten und Prefabs von ACE steht er nicht, ein Update kann ihn ändern.
- `Math.Pow(x, 2/3)` in ACE (Durchblutung bei Pneumothorax): `2/3` wird als Kommazahl gerechnet (Probe: `Pow(0.5, 2/3)` = 0,63). Die Rechnung hatte das richtig.

## 16. Vorbilder

- **MASCAS Trainer Plus** (684B2E4B5C7A1ECA): Klassen, Fälle, Ablauf beim Spawnen, Setzer von ACE.
- **NIRE Advanced GM:** Rechtsklick öffnet ein eigenes Fenster für NPC und Spieler.
- **BCM Casualty Simulator** (6A15B0C0D1E2F301): Wunden nach Körperteil und Schwere. Benutzt Zonennamen, die es nicht gibt, Arme und Beine bluten dort vermutlich nicht.
- Pause bis zur Annäherung, Verlangsamung je Figur und ein Menü am einzelnen NPC habe ich in keiner gefunden.
- MikesUI (`B3F91C6A4E275D08`, Oberflächen nur per Code): angesehen 01.01.2027 auf der Workshop-Seite, nicht genommen. Gebaut für 1.8.0.13, ohne Doku, und unser Fenster ist ohnehin das des Spiels.

Hilfsdateien: ausgelesene Skripte in `.wz/ace/` und `.wz/spiel/` (nur auf diesem Rechner, nicht im Git, 31.12.2026 bytegleich mit den installierten Paketen).
Rechenmodell `werkzeug/modell/verlauf.mjs`, Zeiten der Vorlagen `node werkzeug/ev.mjs verlauf`.
