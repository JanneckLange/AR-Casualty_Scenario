# Game Master

Als Game Master gibst du einer Figur über **Eigenschaften bearbeiten** ihre Verletzungen und hältst ihren Zustand an. Fährst du mit der Maus über eine Figur, zeigt ein medizinischer Überblick, wie es ihr geht.

Im Rechtsklickmenü ändert sich nichts, und Spieler sehen von all dem nichts. Die Bilder stammen aus dem englischen Spiel. Die Texte gibt es auf Deutsch und Englisch, in allen anderen Sprachen erscheinen sie englisch.

## In drei Schritten zum Verwundeten

1. Rechtsklick auf eine Figur, **Eigenschaften bearbeiten**, Reiter **Verwundung**.
2. Bei **Vorlage** einen Fall wählen, zum Beispiel "SK I: Oberschenkel, starke Blutung".
3. Fenster schließen.

Der NPC legt sich hin. ACE stellt eine Minute lang Puls, Blutdruck und Sättigung ein, danach steht sein Zustand still, bis ein Spieler auf 5 m herankommt. Was die Helfer vorfinden und wie lange jeder Fall ohne Hilfe lebt, steht unter [Vorlagen](vorlagen.md).

Mehrere Figuren gleichzeitig gehen genauso: erst alle auswählen, dann die Eigenschaften öffnen. Sollen sie verschiedene Fälle bekommen, nimm ["Gemischt"](#gemischt-viele-auf-einmal).

## Die drei Reiter

### Verwundung (englisch: Casualty)

![Reiter Verwundung mit Vorlage, Tot, Pause, Abstand, Verlangsamung und Faktor](bilder/game-master-verwundung.png)

| Feld | Bedeutung |
|---|---|
| Vorlage | ein fertiger Fall. Er füllt alle Felder in allen Reitern aus, auch den Regler "Blut" des Spiels. Danach kannst du noch alles ändern |
| Tot | die Figur ist sofort tot und bleibt liegen |
| Pause | hält den Zustand an: nein, bis ein Spieler näher kommt, oder bis von Hand geweckt |
| Abstand | 1 bis 50 m, voreingestellt 5 m, gemessen in alle Richtungen. Nur für die Pause, bis ein Spieler näher kommt |
| Verlangsamung bis zur ersten Blutstillung | der Zustand verschlechtert sich langsamer, bis der erste Verband oder das erste Tourniquet angelegt ist |
| Faktor | 2 bis 50, voreingestellt 10. 10 heißt: zehnmal langsamer |

Der Punkt vor jeder Vorlage hat die Farbe ihrer Sichtungskategorie: rot, gelb, grün, blau, und dunkelgrau für Tote. Unter den Feldern steht, was die Kategorie bedeutet.

### Wunden (englisch: Wounds)

![Reiter Wunden mit einem Feld je Körperteil](bilder/game-master-wunden.png)

17 Körperteile, jeweils keine, leicht, mittel oder schwer. Die Stufe bestimmt, wie stark dieser Körperteil blutet. "Keine" heilt ihn.

Die Blutmenge stellst du im ersten Reiter des Spiels ein, mit dem Regler "Blut". Er zeigt die Füllung in Prozent, 0 ist tot.

### Zustand (englisch: Condition)

![Reiter Zustand mit Pneumothorax, Atemweg, Bewusstlos und Schmerz](bilder/game-master-zustand.png)

| Feld | Bedeutung |
|---|---|
| Pneumothorax | 0 bis 85 % der Lunge zusammengefallen |
| Spannungspneumothorax | schaltest du ihn ohne Pneumothorax ein, setzt das Fenster diesen auf 22 % |
| Zunge verlegt den Atemweg | gedacht für Bewusstlose. Kopf überstrecken hilft |
| Erbrochenes im Atemweg | der Atemweg muss freigemacht werden |
| Bewusstlos | lässt sich nur einschalten. Wann die Figur aufwacht, entscheidet ACE. Ist sie schon bewusstlos, ist das Feld grau |
| Schmerz | 0 bis 100 %, erhöht den Puls |

Den Atemweg verlegt die Mod frühestens 5 Sekunden nach dem Schließen, denn so lange fällt die Figur um.

## Was beim Schließen geschieht

- **Ohne Vorlage** wird nur geschrieben, was du geändert hast. Eine laufende Infusion läuft weiter, andere Wunden bleiben. Jede Änderung an Wunden oder Zustand zählt als neuer Fall: Auch wer nur Schmerz bekommt, legt sich hin, und seine KI ist aus.
- **Mit einer Vorlage** wird die Figur zuerst vollständig geheilt. Danach gilt genau das, was im Fenster steht.
- **Nur ansehen** und schließen ändert nichts.
- **Mit Pause** rechnet ACE bei einem neuen Fall vorher eine Minute ein, ohne Pause 5 Sekunden. Änderst du nur Pause, Abstand oder Verlangsamung, wird nichts neu eingerechnet.

**"Stirbt ohne Hilfe voraussichtlich nach rund 22 s."** So ein Hinweis erscheint unter den Feldern, wenn der eingestellte Fall ohne Behandlung in weniger als 45 Sekunden tot wäre. Der Fall wird trotzdem gesetzt. Zu sehen ist der Hinweis bei Vorlage, Wunden, Pneumothorax, Spannungspneumothorax und Verlangsamung samt Faktor, nicht beim Regler "Blut". Gerechnet werden Blutverlust, Spannungspneumothorax und Verlangsamung, nicht aber Atemweg und einfacher Pneumothorax. Bei keiner der zwölf Vorlagen erscheint er.

## Mehrere Figuren auf einmal

Haben die ausgewählten Figuren in einem Feld verschiedene Werte, ist es grau und hat einen Haken. Geändert wird es nur, wenn du den Haken setzt, und dann bei allen. Eine Vorlage setzt die Haken selbst.

## "Gemischt": viele auf einmal

Hast du mindestens zwei NPC ausgewählt, steht am Ende der Liste "Vorlage" der Eintrag **Gemischt auf die Auswahl verteilen** (englisch: Mixed across the selection). Damit verteilst du eine Mischung aus schweren und leichten Fällen und Toten auf die NPC. Neue Figuren entstehen nicht.

- **Was herauskommt**, steht gleich darunter. Bei zwölf NPC sind es 2× SK I, 3× SK II, 5× SK III, 1× SK IV und 1 Toter. Gewürfelt wird nur, wer welchen Fall bekommt. Wie die Anteile zustande kommen, steht unter [Verteilung](mission.md#verteilung).
- **Grau** sind Tot, Blut, Wunden und Zustand, denn die bestimmt jeder Fall selbst. Pause, Abstand, Verlangsamung und Faktor stellst du für alle gemeinsam ein.
- **Spieler in der Auswahl** bleiben ganz unverändert.
- Wählst du wieder "keine" oder eine andere Vorlage, ist alles wie vorher bedienbar.

Gesetzt wird erst beim Schließen des Fensters.

## Verwundete aus der Mission

Hat der Missionsbauer [Marker](mission.md) gesetzt, liegen beim Start schon Verwundete da. Du behandelst sie wie selbst gesetzte: ändern, wecken, wieder pausieren, heilen.

Steht ihre Pause auf "bis von Hand geweckt", weckt sie kein Spieler durch Näherkommen, eine Behandlung aber schon.

## Pause und Wecken

Was die Pause anhält und wodurch sie endet, steht unter [Skript-Aufrufe](skript.md#pause). Für dich als Game Master heißt das:

- **Selbst wecken:** Pause auf "nein" stellen.
- **Heilen** im Rechtsklickmenü macht die Figur gesund und beendet die Pause. Erst dann steht ein NPC wieder auf. Auch wer fertig versorgt ist, bleibt bis dahin liegen.
- **Blutung stoppen** wirkt auch in der Pause, die Pause bleibt. Eine neue Blutung durch "Bluten lassen" läuft erst nach dem Wecken.
- **Deine eigene Figur weckt auch**, selbst wenn du gerade die Ansicht des Game Masters offen hast. Stell sie nicht zu nah an deine Verwundeten.

## Verlangsamung

Sie ist dafür da, dass viele Verwundete gleichzeitig auf Hilfe warten können. Sie endet, sobald die Figur den ersten Verband oder das erste Tourniquet bekommt, und kommt nicht von selbst wieder. Du kannst sie neu einschalten. Morphin und Kochsalz beenden sie nicht. Medikamente wirken und verklingen auch verlangsamt in normaler Zeit.

## Spielerfiguren

Die drei Reiter gibt es auch bei Spielern, an der Figur und in der Spielerliste. Zwei Dinge sind anders:

- **Eine Vorlage pausiert Spieler nicht.** Stellst du die Pause selbst ein, gilt sie auch für Spieler.
- **Ein Spieler stirbt nicht sofort, wenn sein Herz stehen bleibt.** Mit "Oberschenkel, starke Blutung" kam der Herzstillstand im Test nach 1:23 Minuten, der Tod nach 2:03 Minuten. Bis dahin lässt er sich noch heilen.

Aus der Spielerliste geöffnet fehlt der Regler "Blut". Die Blutmenge kommt dann aus der Vorlage.

## Einen Verwundeten übernehmen

Du kannst einen Verwundeten übernehmen und wieder freigeben. Seine Pause läuft dabei weiter. Nach dem Freigeben legt er sich wieder hin, seine KI bleibt aus. Eine seltene Ausnahme auf eigenen Servern steht unter [Grenzen](grenzen.md#auf-eigenen-servern).

## Medizinischer Überblick

![Panel einer Figur und daneben der medizinische Überblick mit Körperbild, Kurven und Behandlungen](bilder/game-master-ueberblick.png)

Er erscheint neben dem Panel des Spiels, sobald die Maus auf einer Figur liegt, und wird jede Sekunde erneuert. Ihn sehen nur Game Master mit vollen Rechten. Dafür fehlen bei Figuren im Panel des Spiels die Zeilen Gesundheit, Blut, Resilienz, Gehirn und die Vitaldaten. Bei Fahrzeugen bleibt alles, wie es war.

- **Oben rechts** steht, was gerade gilt: pausiert, wird vorbereitet, verlangsamt, läuft normal, Herzstillstand, tot, "keine Wunden" oder "unverletzt".
- **Körperbild:** grau ohne Wunde, gelb leicht, orange mittel, rot schwer. Ein bis drei Tropfen zeigen, wie stark die Region blutet. Ein weißer Streifen ist ein Tourniquet. Kochsalz, Larynxtubus und Sauerstoffmaske sind zu sehen, solange sie angelegt sind.
- **Kurven** für Blut, Puls, Blutdruck, SpO2 und Atmung, darunter CPR. Sie zeigen die letzten 10 Minuten, Zeit in der Pause zählt nicht mit. Der Verlauf beginnt mit dem Wecken, bei anderen Figuren mit der ersten Blutung oder Behandlung. Die blaue Fläche in der Blutkurve zeigt, wann Kochsalz lief.
- **Behandlung:** die letzten Behandlungen mit Zeit, bei Verband und Tourniquet mit Körperregion, bei Medikamenten mit ihrer Wirkung (steigt an, Höhepunkt, lässt nach, klingt aus, wirkt nicht mehr). Es sind höchstens 16. Werden es mehr, fallen zuerst Riechsalz, dann Verbände, dann Medikamente ohne Wirkung weg. Rechts neben der Überschrift steht dann, wie viele fehlen.
- **Tote** zeigen dieselbe Ansicht mit ihrem Verlauf bis zum Tod, nur ohne die Wirkung der Medikamente. Wer als Toter gesetzt wurde, hat keinen Verlauf.
- **Gesunde** zeigen eine kurze Fassung mit ihren Werten, solange alle unauffällig sind und kein Medikament mehr wirkt. Ist nur noch Schmerz übrig, steht er dabei.

Neben einem Wert steht ein Wort, wenn er auffällt:

| Wert | niedrig oder hoch | kritisch |
|---|---|---|
| Blut | bis 70 % | bis 40 % |
| Puls | unter 40 oder über 130 | unter 30 oder über 200 |
| Mittlerer Blutdruck | unter 53 mmHg | unter 39 mmHg |
| SpO2 | unter 85 % | unter 75 % |
| Atmung | unter 8 oder über 28 je Minute | 0 |

Angezeigt wird der Blutdruck als oberer und unterer Wert, beurteilt wird der mittlere: der untere Wert plus ein Drittel des Abstands zum oberen.

## Gut zu wissen

Seltene Sonderfälle und was noch nicht geprüft ist, stehen unter [Grenzen](grenzen.md).
