# Schritt 5: Messungen

Bisher nur die Probe. Die Messliste (`plan.md`, Abschnitt 6) ist offen.

## Probe, 01.01.2027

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

**Nicht geprüft:** reiner Server, Client, Beitritt, andere Vorlagen nach dem Laden, Marker, Leistung, K1 (Tourniquet abnehmen) im Spiel.
