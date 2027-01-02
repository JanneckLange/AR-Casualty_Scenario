# Schritt 5: Messungen

Gemessen sind alle Läufe der Messliste, auch die mit dem Nutzer (2a und 2b) und E7. Offen ist nur N7, der Blick auf das Blut an der Kleidung.

## Probe mit dem Gastgeber, 01.01.2027

Aufbau: Diag-Ausgabe als Gastgeber ohne Client (`ev netz start probe --ruhig --clients=0`, danach mit `--laden`), Netzwelt, Vorlage `T1_Oberschenkel`, ACE mit allen 71 Werten der Missionen. Zweimal gemessen. Der Spieler ist die Figur des Gastgebers.

| Frage | gemessen |
|---|---|
| Server startet mit Mods von der Platte und Missionskopf | ja, rund 10 s bis zum Spiel |
| System der Mod ohne Figuren | aus (`system_an=0`) |
| System der Mod mit der Systemliste des Game Masters | läuft |
| NAH bei 4,5 m | wacht nach 0,57 s und 0,07 s auf |
| FERN mit Abstand 0 | bleibt pausiert, Blut unverändert 75 % |
| Speichern | gelingt in unter 0,1 s |
| Laden mit `-loadSessionSave` | gelingt, alle drei Figuren stehen am selben Ort |
| Client auf demselben PC neben dem Gastgeber | wird abgewiesen, dasselbe Steam-Konto |

**Nach dem Laden**, 40 s beobachtet. Die Tabelle zeigt den zweiten Lauf. Im ersten blieb das Blut ebenso stehen (62,5 %, 75 %, 56,3 %), die Zahl der Blutungen und Wunden wurde dort noch nicht mitgeschrieben:

| Figur | vorher | nachher |
|---|---|---|
| NAH (geweckt) | Blut 62,2 %, 1 Blutung, 1 Wunde | Blut 62,2 %, **keine Blutung**, 1 Wunde |
| FERN (pausiert) | Blut 75 %, 1 Blutung, 1 Wunde | Blut 75 %, **Pause weg, keine Blutung**, 1 Wunde |
| K (ohne die Mod verwundet) | Blut 56,1 %, 1 Blutung, 1 Wunde | Blut 56,1 %, **keine Blutung**, 1 Wunde |

- Die Blutung verschwindet auch bei K. Das liegt an Spiel oder ACE, nicht an unserer Mod.
- Erwartet war (S1), dass Pausierte nach dem Laden in rund 1:22 verbluten. Das ist widerlegt: Sie stehen ohne Pause da, verlieren aber kein Blut.
- Der Körper, den der Gastgeber beim Speichern hatte, steht nach dem Laden als herrenlose Figur da. Das macht das Spiel.

## Probe mit reinem Server und einem Client, 01.01.2027

Aufbau: `ArmaReforgerServerDiag.exe` und die Diag-Ausgabe des Spiels auf einem PC, sonst wie oben (`ev netz start probe --ruhig`). Einmal gemessen.

| Frage | gemessen |
|---|---|
| reiner Server mit Mods von der Platte | läuft (`RplMode.Dedicated`), ACE mit allen 71 Werten der Missionen |
| Client mit demselben Steam-Konto | kommt hinein und hat ohne Klick eine Figur |
| zwei Clients mit demselben Konto | der zweite wird abgewiesen |
| Weltzeit ohne Spieler | läuft in den ersten 4 s, länger war der Server nicht leer |
| Client sieht die Pause | ja, rund 0,25 s nachdem die Figur bei ihm erscheint |
| Client sieht das Wecken | 0,23 s nach dem Server (der Client schreibt alle 0,25 s) |
| Wunden und Blutungen | auf beiden Seiten gleich |
| Blut beim Client | das Spiel schickt es nur in Schritten von 5 Prozentpunkten, bis zu 4 s später, auch bei K |
| Server, Bildrate mit 3 Figuren | 30 von 30, längstes Bild 34 ms. Kein Leistungstest |

**Spielstand auf dem reinen Server** (`--laden`, 48 s beobachtet): wie beim Gastgeber. Blut 62,2 %, 75 % und 56,1 % bleiben stehen, alle drei ohne Blutung und ohne Pause, die Wunden sind da. Der Client sieht in allen Werten dasselbe wie der Server. Dazu steht der alte Körper des Spielers herrenlos da.

**In dieser Probe nicht geprüft:** zwei Clients zugleich (geht auf diesem PC nicht). Alles andere, was hier offen war, steht in den Läufen darunter.

## Lauf 1: Was der Client sieht, 01.01.2027

Aufbau: reiner Server und ein Client auf einem PC (`ev netz start netz --ruhig`), Netzwelt, ACE mit allen 71 Werten der Missionen. Der Client tritt erst 3:39 min nach dem Aufstellen bei. Einmal gemessen, 59 Prüfungen, alle gut, keine Fehlerzeile unserer Skripte auf beiden Seiten. Die Nachholliste (Lauf 5) lief daneben mit.

| Fall | erwartet | gemessen |
|---|---|---|
| N0 System ohne Figuren | aus | aus |
| N1, N2 pausiert, später Beitritt | Faktor 0, eingefroren, 75 %, auf beiden Seiten gleich | so, über 3 min unverändert, Blut beider Seiten gleich |
| N3 Spieler kommt auf 4,5 m | geweckt ≤ 1 s, beim Client ≤ 1 s später, tot 1:22 ± 5 s | geweckt beim nächsten Takt, beim Client 0,2 s später, tot nach 82,8 s |
| N4 verlangsamt | Faktor 0,1, ein Zehntel von K ± 10 % | 0,1 auf beiden Seiten, Anteil 0,100 |
| N5 Kontrollfigur | Faktor 1, tot wie in Schritt 2 (82 s ± 5) | Faktor 1, 82,4 s |
| N8 Massenlage 25 vor dem Beitritt | 25 nach 24 bis 28,5 s, 4 / 6 / 10 / 2 / 3 | 24,7 s, 4 / 6 / 10 / 2 / 3, der Client sieht alle 25 richtig |
| N9 Beitritt während des Einrechnens | Faktor 0 und nicht eingefroren, danach eingefroren | so, auf beiden Seiten im selben Takt |
| N10 Bewusstloser liegt | selber Ort ± 0,5 m | 0,00 m, liegt auf beiden Seiten |
| Blut beim Client | ± 2 Punkte | ruhend höchstens 0,3 Punkte daneben, beim Bluten bis 5 (das Spiel schickt nur 5er-Schritte, auch bei K) |

- **Im ersten Bild** nach dem Auftauchen zeigt der Client bei einer der Figuren noch Faktor 1, 0,26 s später den richtigen. Das passiert, bis der erste Wert ankommt, und hat keine Folge: Gerechnet wird nur auf dem Server.
- **Abweichung von der Messliste:** N2 war mit einem zweiten Client geplant. Der geht auf diesem PC nicht (dasselbe Steam-Konto), deshalb trat der einzige Client spät bei. N1 mit einem Client, der von Anfang an da ist, zeigt die Probe.

**N6, Figur weit weg** (`ev netz start fern --ruhig`, auf Arland, denn die flache Testkarte ist nur 200 m breit). `T1_Bauch` liegt pausiert am Ufer, der Spieler 2,8 km entfernt im Dorf. Einmal gemessen:

| Schritt | gemessen |
|---|---|
| Spieler kommt auf 50 m | 0,7 s später sieht der Client die Figur, gleich mit Faktor 0 und eingefroren. Sie ist weiter pausiert |
| Spieler geht auf 4,5 m | geweckt, auch beim Client |
| Spieler geht 2,8 km weg und kommt nach 20 s wieder auf 50 m | der Client sieht sie wieder, gleich mit Faktor 1. Ort und Wunden gleich, Blut höchstens 4,6 Punkte daneben (5er-Schritte des Spiels) |

Ob der Client die Figur schon aus 2,8 km kannte, zeigt der Lauf nicht: Der Messhelfer sucht nur im Umkreis des Spielers.

## Lauf 2a: Handgriffe des Nutzers am Client, 02.01.2027

Eigener Server, der Nutzer spielt den Sanitäter. 17 Pausierte mit Abstand 0, jeder Handgriff ist der erste.

| Fall | erwartet | gemessen |
|---|---|---|
| H1 Verband, H5 Morphin, H8 Riechsalz | geweckt, steht im Überblick | beides, im selben Takt (0,25 s) |
| H4 Kochsalz, H6 Brustpflaster, H7 Nadel, H9 Larynxtubus, H10 Maske, H11 Kopf überstrecken, H12 Umlagern, H13 Erbrochenes entfernen, H14 Herzdruckmassage | geweckt | geweckt |
| H15 Koffer, H16 Koffer am Krankenwagen | geweckt | geweckt, Bein von 30 auf 34 % und auf 100 % |
| H17 danebenstehen und untersuchen | weckt nicht | weckt nicht |
| **H2 Tourniquet anlegen** | geweckt | **nicht geweckt.** Es saß und stand im Überblick, die Pause lief weiter. Erst der Verband weckte. Fehler der Mod, K7 |
| **H3 Tourniquet abnehmen** | geweckt | **ging nicht:** "Tourniquet entfernen" stand da, die Taste bewirkte nichts |

Der Nutzer sah H10, H11 und H13 zu früh grün. Das war die Anzeige des Messhelfers, sie nahm den wachen Nachbarn. Auf dem Server waren alle drei bis zu seiner Behandlung pausiert. Die Anzeige ist behoben.

### Nachtrag: Tourniquet vom Client aus, mit K7 (Lauf `griff`, 02.01.2027)

Ohne den Nutzer: Der Client löst dieselbe Aktion des Spiels aus wie die Taste F. `T2_BeinArm`, linkes Bein.

| Figur | Handgriff | gemessen |
|---|---|---|
| A1, pausiert | anlegen | sitzt, **geweckt**, bis dahin pausiert, genau ein Eintrag im Überblick. Dreimal gemessen, dreimal geweckt; die Pause bis dahin und den Eintrag prüft nur der letzte Lauf |
| A2, nie von der Mod berührt | anlegen | sitzt |
| N3, N4 (Verband in der Hand), R2 (vom Spieler angelegt), nie von der Mod berührt, lebend | abnehmen | **bleibt dran** |
| N2 wach, N1 und R1 pausiert, mit der Mod, lebend | abnehmen | **bleibt dran** |
| N5, nie von der Mod berührt, tot | abnehmen | geht ab |

Das Abnehmen scheitert also am Spiel, nicht an der Mod: Es scheitert an jedem Lebenden, gleich wer das Tourniquet angelegt hat und was der Spieler in der Hand hält. Ein belegter Platz in der Tasche ist es nicht, beim Toten war er auch belegt.
K1 (Abnehmen weckt) ist damit nur über den Server selbst belegt (Lauf 5), ein Spieler kommt auf einem eigenen Server bei Lebenden gar nicht so weit. **Nicht geprüft:** Bewusstlose, Spieler als Verwundete, das Spiel ganz ohne Mods.

Die Einzelfälle aus Lauf 5 sind mit der Korrektur wiederholt: 48 Prüfungen, alle gut, darunter K1 und K7.

## Lauf 2b: Game Master, 02.01.2027

Der Nutzer als Game Master an einem echten Client, eigener Server daneben (`ev netz start meister`).

| Nr | Was | erwartet | gemessen | Urteil |
|---|---|---|---|---|
| G1 | Fall über das Fenster setzen | `T1_Oberschenkel`, pausiert | genau das | gut |
| G2 | Fall an der eigenen Figur, über die Figur geöffnet | keine Pause, Herzstillstand 83 ± 5 s, tot 123 ± 10 s | keine Pause, 81,9 s und 122,9 s nach dem letzten Setzen | gut, siehe unten |
| G3 | Überblick nach über 10 min | voller Verlauf kommt an | 121 Stände beim Client, 124 aufgezeichnet, Zeichnen höchstens 3 ms | gut |
| G4 | Pausierten übernehmen, aufstehen, abgeben | liegt nach 2 s | **blieb stehen**, KI blieb aus | **Fehler der Mod, behoben (K8)** |
| L7 | Maus über die Massenlage, Überblick offen | höchstens 2 ms mehr im Mittel, kein Bild über 50 ms | 6,58 ms statt 5,94 ms im Mittel, längstes Bild 12 ms | gut |

**G2 im Einzelnen:** Der Messhelfer meldete zuerst 113 s und 154 s. Er zählte ab dem ersten Setzen. Der Verlauf im Überblick des Clients beginnt aber um 00:42:45 neu, das geschieht nur, wenn der Fall noch einmal gesetzt wird. Von dort an stimmen beide Zeiten. Wer oder was das zweite Setzen auslöste, steht in keinem Log. Der Nutzer hatte in der Zeit die Einstellungen des Spiels offen. Nachgestellt (Lauf `koerper`): Pausemenü und Einstellungen 32 s lang offen halten die Figur nicht an, das Blut sinkt im selben Tempo weiter. Der Messhelfer beginnt jetzt bei jedem Setzen neu.

**Nicht geprüft:** dasselbe aus der Spielerliste (Modus "Admin") auf einem eigenen Server. In der Workbench ging es (Schritt 3).

### Nachtrag: Abgeben und eigene Figur, ohne den Nutzer (Lauf `koerper`, 02.01.2027)

| Fall | ohne K8 | mit K8 |
|---|---|---|
| Pausierter, Client steht mit ihm auf und gibt ihn ab | steht nach 12 s noch | liegt nach 0,5 s und bleibt liegen, KI aus, weiter pausiert |
| Gesunder zur Kontrolle | - | das Spiel schaltet seine KI wieder ein, die Mod greift nicht ein |
| Pausierter, Game Master ohne eigene Figur | - | liegt nach 0,5 s und bleibt liegen |
| Pausierter, Gastgeber statt eigenem Server | - | liegt nach 0,3 s und bleibt liegen, auch ohne eigene Figur |
| Eigene Figur des Clients, `T1_Oberschenkel` | - | 75 % Blut am Anfang, Herzstillstand 81,9 s und 82,7 s (zwei Läufe), tot beide Male 122,7 s |

Ursache von G4, im Log zu sehen: Der Server besitzt die Figur erst 0,27 s nach dem Abgeben wieder, vorher verpufft der Befehl.

**Grenze:** Verliert der Game Master seine eigene Figur, während er einen Verwundeten steuert, und stellt ihm das Spiel sofort eine neue hin, dann gibt das Spiel den Verwundeten nicht an den Server zurück. Er bleibt stehen, seine Pause läuft weiter. Zweimal gemessen, die eigene Figur wurde dafür gelöscht, nicht getötet. Dagegen tut die Mod nichts.

Nicht geprüft: das Abgeben bei hoher Verzögerung im Netz, und wenn der Game Master dabei die Verbindung trennt.

### Vorprüfung, 01.01.2027

Beide Starts bauen sich auf, der Spieler bekommt die Gegenstände in den Rucksack und die Rechte eines Game Masters (`--fall=vorpruefung`). Dabei hat ein NPC auf dem Server alles angewendet, was über einen Gegenstand geht, dazu das Tourniquet abgenommen:

| Fall | geweckt | im Überblick geführt |
|---|---|---|
| H1 Verband, H2 Tourniquet anlegen, H5 Morphin, H8 Riechsalz | ja | ja |
| H3 Tourniquet abnehmen, H4 Kochsalz, H6 Brustpflaster, H7 Nadel, H9 Larynxtubus, H10 Maske | ja | wird dort nicht als Handgriff geführt |

17 Verwundete blieben davor 30 s lang unverändert pausiert.

## E7: Betrieb ohne ACE Medical Hitzones, 02.01.2027

Server mit einer Kopie der Testwelt ohne diese Abhängigkeit. Geladen waren laut Log nur Core, Medical Core, Circulation, Breathing und die Mod. Zwei Läufe, alle Prüfungen gut (24 und 35), keine Skriptfehler, alle elf Vorlagen bluten, ein Pausierter blieb unverändert. Tot ohne Hilfe nach dem Wecken, erster Lauf, der zweite wich höchstens 0,8 s ab:

| Vorlage | ohne Hitzones | gerechnet, mit Hitzones |
|---|---|---|
| `T4_Mehrfach` | 52,5 s | 0:52 |
| `T1_BauchArm` | 53,6 s | 0:54 |
| `T1_Huefte` | 58,9 s | 0:58 |
| `T1_Oberschenkel` | 81,9 s | 1:22 |
| `T1_Spannung` | 93,3 s | 1:34 |
| `T1_Bauch` | 99,7 s | 1:40 |
| `T2_BeinArm` | 120,8 s | 2:00 |
| `T1_Atemweg`, `T2_Pneumothorax`, `T3_Unterarm`, `T3_Hand` | lebten nach 129 s noch | 6:35, 2:01 bis 4:18, 9:53, 16:27 |

Die Mod läuft also auch ohne Hitzones, mit denselben Zeiten. Niemand starb früher als nach 45 s.

## Lauf 3: Speichern und Laden, 01.01.2027

Aufbau: reiner Server ohne Client, Markerwelt (`ev netz start spielstand --ruhig --rein --clients=0`, danach mit `--laden`). Gespeichert 80 s nach dem Aufstellen, nach dem Laden 11:32 min beobachtet. Einmal gemessen. Kein Wert änderte sich in dieser Zeit noch.

| Fall | beim Speichern | nach dem Laden |
|---|---|---|
| S1 `T1_Oberschenkel` pausiert | 75 %, blutet, liegt | 75 %, **Pause weg, blutet nicht**, Wunde da, liegt |
| S2 `T3_Unterarm` verlangsamt | 99,1 %, Faktor 0,1 | 99,1 %, **Faktor 1, blutet nicht**, Wunde da |
| S3 Toter | 2 Wunden | liegt nach 11:32 min noch da, **ohne Wunden** |
| S4 Kontrollfigur | 62,8 %, blutet | 62,8 %, **blutet nicht**, Wunde da |
| S5 Massenlage 6 aus einem Marker | 6 Figuren | 6, keine zweite Lage. Die 4 Wachen **stehen auf, ihre KI ist an**, der Bewusstlose bleibt bewusstlos liegen, der Tote tot |
| S6 einzelner Marker, danach `Wecke()` | 1 Figur, pausiert | 1 Figur, steht. `Wecke()` wirkt nicht, der Marker kennt seine Figur nicht mehr |
| S7 Tourniquet und Kochsalz | Bein abgebunden, Kochsalz läuft | **Tourniquet ab**, Kochsalz noch da, blutet nicht |
| S7 `T2_Pneumothorax` mit Pflaster | 73,1 % | 73,1 %, kein Pneumothorax, blutet nicht |
| Pneumothorax in der Massenlage | zwei Figuren, eine davon mit Spannung | weg, auch der Spannungspneumothorax |

- Die Hinweiszeile "Spielstand geladen" steht im Log des Servers.
- **Für eine Mission heißt das:** Ein Spielstand mitten in der Massenlage macht aus den Verwundeten stehende Leute mit Wunden, die kein Blut mehr verlieren. Blutung und Pneumothorax verschwinden durch Spiel und ACE, das zeigt S4. Von unserer Mod fehlen Pause und Tempo.
- S1, S2 und S7 blieben liegen, weil sie im Test keine Gruppe und keine KI haben. Figuren aus Markern und vom Game Master haben eine, sie stehen auf.
- Nicht geprüft: Figuren, die der Game Master im Fenster verletzt hat. Sie haben wie S5 eine Gruppe und damit eine KI, vermutlich gilt für sie dasselbe.

## Lauf 4: Leistung, 01.01.2027

Aufbau: reiner Server und ein Client auf einem PC (i7-10700KF, 8 Kerne), beide ohne Bildgrenze und ohne Bildschirmtakt (`ev netz start leistung --ruhig`). Der Client steht vor den Figuren und hat bei 25 Figuren 18 und bei 75 Figuren 65 im Bild. Vier Zustände im Wechsel, je viermal 20 s: gesund mit KI, pausiert, wach (`T3_Unterarm`) und `K` (dieselbe Wunde ohne die Mod).

**Server, ms je Bild** (L1 bis L3):

| Figuren | gesund | pausiert | wach | K | wach minus K | Grenze |
|---|---|---|---|---|---|---|
| 25 | 0,70 | 0,66 | 0,68 | 0,68 | +0,01 ± 0,01 | 0,5 |
| 75 | 0,92 | 0,77 | 0,86 | 0,86 | 0,00 ± 0,00 | 0,5 |

Die längsten 1 % der Bilder dauern wach so lange wie bei `K` (ab 1,5 und ab 2,5 ms, Grenze 2 ms mehr). **Pausierte sind am billigsten**, weil ihre KI ruht: bei 75 Figuren 0,16 ms je Bild weniger als gesunde.

**Client, ms je Bild** (L6):

| Figuren | gesund | pausiert | wach | K | wach gegen K | pausiert gegen K | Grenze |
|---|---|---|---|---|---|---|---|
| 25 | 5,57 | 5,65 | 5,62 | 5,54 | +1,4 % ± 2,3 | +1,9 % ± 3,2 | +3 % |
| 75 | 8,56 | 8,79 | 8,70 | 8,70 | −0,1 % ± 0,4 | +1,0 % ± 0,4 | +3 % |

± sind zwei Standardfehler aus vier Runden. Bei 25 Figuren wurde der Client ab der dritten Runde rund 5 % schneller, daher die größere Streuung: In dem Moment ging der Bildschirm aus.

**Wiederholung** mit frischem Start, weil im ersten Lauf ein Bild des Clients 260 ms dauerte. Differenz zu `K` in ms je Bild:

| | Server, wach | Server, pausiert | Client, wach | Client, pausiert |
|---|---|---|---|---|
| 25 Figuren | −0,01 | −0,04 | −0,03 (−0,5 %) | −0,01 (−0,1 %) |
| 75 Figuren, ohne Runde 2 | −0,01 | −0,10 | −0,05 (−0,6 %) | +0,06 (+0,7 %) |

**Lange Bilder des Clients**, in beiden Läufen zusammen (rund 23 min reine Messzeit). Alle fallen mit einem Ereignis am PC zusammen:

| Uhrzeit | längstes Bild | was Windows dazu meldet |
|---|---|---|
| 22:44:40 | 260 ms | Bildschirm geht nach 30 min Ruhe aus (Kernel-Power 566, Grund 12, eingetragen 5 s später) |
| 23:19:43 bis 23:19:46 | 246 ms | Eingabe am PC, Bildschirm geht an (Kernel-Power 566, Grund 32), das animierte Hintergrundbild startet neu |
| 23:20:09 | 609 ms | dieselben Meldungen wie beim Einschalten des Bildschirms (AppModel-State), 3 s später startet ein Programm |

Runde 2 mit 75 Figuren fiel in diese Zeit und ist oben nicht mitgezählt. Mit ihr: Client wach +0,14 ± 0,39 ms, pausiert +0,35 ± 0,57 ms. In allen übrigen Abschnitten beider Läufe dauerte kein Bild des Clients länger als 14 ms.

**L4, Kosten einzelner Aufrufe:**

| Aufruf | gemessen | Grenze |
|---|---|---|
| Abfrage des Tempos je Figur | 0,00005 ms | - |
| Takt, viermal je Sekunde, 75 Pausierte und 1 Spieler | 0,06 ms | 1 ms |
| Abstandssuche dabei mit 60 Spielern (gerechnet, 60 mal derselbe Ort) | 0,45 ms | 1 ms |

**L5, Ruckler bei der ersten Figur**, Gastgeber, je zwei frische Starts, längstes Bild:

| | 1. Figur | 2. Figur | 3. Figur |
|---|---|---|---|
| mit der Mod | 48 und 43 ms | 27 und 21 ms | 27 und 21 ms |
| nur mit Aufrufen des Spiels | 48 und 43 ms | 24 und 23 ms | 17 und 16 ms |
| mit der Mod, Dateien vorher geladen und festgehalten | 50 und 44 ms | 16 und 20 ms | 25 und 13 ms |

Der erste Ruckler kommt vom Spiel, nicht von der Mod. Die zweite Figur kostet gleich viel. Die dritte kostet mit der Mod im Mittel 24 statt 17 ms, sie wird ja auch verletzt. Das merkt niemand: Ein Bild bei 30 Bildern je Sekunde dauert 33 ms. Festhalten hilft beim ersten Ruckler nicht, K2 entfällt. In der Workbench waren es 90 bis 112 ms (Schritt 4), im Spiel ist es die Hälfte.

**L8, Massenlage 100 vor den Augen des Clients**, zum Vergleich 100 Zivilisten im selben Takt ohne die Mod:

| | mit der Mod | ohne |
|---|---|---|
| Dauer, Anzahl, Klassen | 99,1 s, 100, 16 / 24 / 40 / 8 / 12 | 99,0 s, 100 |
| Client, längstes Bild | 44 ms | 48 ms |
| Client, Bilder über 25 ms | 1 | 3 |
| Client, Mittel danach | 7,3 ms | 7,1 ms |
| Server, längstes Bild | 30 ms | 25 ms |
| Server, Mittel danach | 0,61 ms | 0,72 ms |

Kein Bild über 50 ms. Beide Läufe liefen mit dunklem Bildschirm, der Vergleich gilt also. Die Grenze für L5 und L8 (höchstens 10 % mehr als mit den Aufrufen des Spiels) hält der Client. Auf dem Server ist das eine längste Bild 5 ms länger als ohne die Mod, also über dieser Grenze. So viel schwankt es auch zwischen zwei gleichen Starts (L5: 43 und 48 ms).

**L9, lange Pause** (`ev netz start dauer --ruhig --rein --clients=0`): eine Figur mit `T1_Oberschenkel` und eine Massenlage mit 25, 30 min ohne Spieler.

| | erwartet | gemessen |
|---|---|---|
| Blut nach 30 min | 75 % ± 0,1 | 75,0 % |
| noch pausiert | die Figur und 22 der Lage, drei sind Tote | die Figur und 22 |
| Speicher des Servers | wächst nicht weiter | 804,2 MB nach dem Aufbau, 804,4 MB am Ende |

Bildzeiten zählen hier nicht, weil am PC nebenher gearbeitet wurde. Nach dem Aufbau dauerte ein einziges Bild des Servers länger als 50 ms (54 ms, 23:35).

- **Folge:** K2 und K5 sind nicht nötig.
- Die Zahlen gelten für diesen PC, der Vergleich auch anderswo. Nicht gemessen: viele Spieler zugleich, echte Leitung, die ganze Mod-Liste. Netzlast zeigt das Spiel nicht an.

## Lauf 5: Nachholliste, 01.01.2027

Aufbau: reiner Server ohne Client (`ev netz start nachhol --ruhig --rein --clients=0`), dazu einmal neben Lauf 1. E1 bis E3, E5, E10 und K1 sind damit fünfmal gemessen, dreimal davon mit je einer fremden Mod (E9).

| Fall | erwartet | gemessen |
|---|---|---|
| K1 Tourniquet abnehmen an einem Pausierten | weckt | weckt, in allen Läufen. Anlegen ebenso |
| E1 `IstPausiert`, `IstVerwundeter`, `IstAmLeben` vor dem Setzen, im Einrechnen, in der Pause, wach, geheilt, tot, und `IstGeweckt` der Massenlage | wie in `docs/skript.md` | so, 25 Abfragen |
| E2 `Wecke` und Verband 20 s nach `Setze` | bricht das Einrechnen ab, tot 82 s ± 10 nach dem Wecken | beides bricht ab, tot nach 82,1 bis 82,4 s |
| E3 zweiter Fall ohne Pause auf einen Pausierten | läuft nach 5 s ± 1 | 4,3 bis 5,3 s |
| E4 Szenario-Aktion auf eine Ebene mit drei Slots und auf eine Liste mit zwei | alle verwundet | alle fünf |
| E5 `m_fEinrechnenS` 20 und 120 | 20 und 120 s | 20,0 bis 21,1 s und 120,3 bis 120,8 s |
| E5 Tempo 0,25 | ein Viertel des Blutverlusts von K | 0,250 |
| E8 kleine Mod überschreibt `Vorlagen.conf` | neue Liste gilt | 13 statt 12 Fälle, der geänderte Blutwert (65 statt 75 %) gilt |
| E10 neuer Fall auf ein Bein mit Tourniquet | Tourniquet bleibt dran | bleibt dran, das Bein blutet nicht, die Werte des neuen Falls gelten sonst |

- **E5, Grenze geändert:** Die Messliste erlaubte ± 1 s. ACE rechnet jede Figur nur einmal je Sekunde, das Einrechnen endet deshalb bis gut 1 s zu spät, nie zu früh. Erlaubt sind jetzt 0 bis + 2 s. Im ersten Lauf war diese eine Prüfung mit 21,09 s durchgefallen.
- **E8:** Beim ersten Versuch galt weiter die alte Liste. Der kleinen Mod fehlte die `resourceDatabase.rdb`, die legt erst die Workbench an. Wer wie in `docs/vorlagen.md` beschrieben in der Workbench überschreibt, hat sie von selbst. Geprüft ist die Liste auf dem Server, nicht im Fenster.
- **E9, andere Mods auf dem Server:**

| dazu geladen | Prüfungen der Nachholliste | Fehlerzeilen in Skripten |
|---|---|---|
| GameMasterEnhanced | 43 von 43 gut | keine |
| NIRE Advanced GM (mit MikesUI) | 43 von 43 gut | keine |
| Advanced Medical Interface (mit ACE Carrying und Expanded Saline Bags) | 43 von 43 gut | keine |

  Geprüft sind damit nur die Werte auf dem Server. Ihre Oberflächen neben unserem Fenster sieht erst Lauf 2 oder die Mission des Nutzers.

**E6, Herzstillstand für KI** (Kopf `EV_Netzwelt_Herz.conf`, `ev netz start herz --ruhig --rein --clients=0`), `T1_Oberschenkel`:

| | erwartet | mit der Mod | Kontrollfigur |
|---|---|---|---|
| Herzstillstand | 83 s ± 5 | 81,9 und 82,1 s | 82,4 und 82,7 s |
| tot ohne Hilfe | 123 s ± 10 | 122,9 s, zweimal | 122,9 s, zweimal |
| nur Tourniquet, 5 s nach dem Stillstand | wie Kontrollfigur | lebt nach 200 s noch, Gehirn 68,3 % | ebenso, 68,3 % |
| Tourniquet, Kochsalz und Herzdruckmassage | ein Teil überlebt | alle sechs Herzen schlagen wieder, nach 61 bis 275 s, Gehirn 100 % | nicht gemessen |

- Ohne Hilfe stirbt die Figur, weil das Blut bei 0 ankommt. Deshalb hilft nur, zuerst die Blutung zu stillen: Mit Massage, aber ohne Tourniquet, starb sie auf die Sekunde genauso.
- Ob das Herz wieder schlägt, würfelt ACE alle 30 s, die Chance wächst mit dem Blutstand. In einem Lauf davor blieb eine einzelne Figur nach 120 s Massage ohne Erfolg.
- Die Herzdruckmassage setzt der Messhelfer am Vitalwert von ACE. Den Handgriff eines Spielers prüft Lauf 2 (H14).
