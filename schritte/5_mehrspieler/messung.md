# Schritt 5: Messungen

Bisher nur die Probe, mit Gastgeber und mit reinem Server. Die Messliste (`plan.md`, Abschnitt 6) ist offen.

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

**Nicht geprüft:** zwei Clients zugleich, später Beitretende, andere Vorlagen nach dem Laden, Marker, Leistung, K1 (Tourniquet abnehmen) im Spiel.
