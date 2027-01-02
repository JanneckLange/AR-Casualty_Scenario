# Missionen bauen

Mit zwei Markern legst du in der Workbench Verwundete in deine Welt, einzeln oder als ganze Massenlage. Beim Start der Mission sind sie da, ohne Skript und ohne Game Master. Wer mit dem Scenario Framework arbeitet, kann Figuren auch mitten in der Mission verwunden oder wecken.

Was jeder Fall bedeutet und wie lange er ohne Hilfe lebt, steht unter [Vorlagen](vorlagen.md).

## In drei Schritten zur Massenlage

1. Im Resource Browser `Prefabs/EV/EV_Massenlage.et` suchen und in die Welt ziehen.
2. Rechts bei den Eigenschaften Radius und Anzahl einstellen. Voreingestellt sind 25 Figuren im Umkreis von 20 m.
3. Welt speichern und starten.

Sobald das Spiel läuft, entsteht jede Sekunde eine Figur. Nach rund 25 Sekunden sind alle da. Bei den Lebenden stellt ACE danach eine Minute lang Puls, Blutdruck und Sättigung ein, dann steht ihr Zustand still, bis ein Spieler auf 5 m herankommt.

Zu sehen sind die Marker nur in der Workbench: die Massenlage als Kreis, der einzelne Verwundete als rote Kugel mit Pfeil in Blickrichtung.

## Marker "Massenlage"

`Prefabs/EV/EV_Massenlage.et`

| Feld | Standard | Bedeutung |
|---|---|---|
| `m_fRadius` | 20 | Radius der Fläche in Metern, 1 bis 200 |
| `m_iAnzahl` | 25 | so viele Figuren, Tote mitgezählt, 1 bis 100 |
| `m_aFiguren` | leer | welche Figuren entstehen. Je Verwundetem wird eine aus der Liste gewürfelt. Leer: zufällige Zivilisten |
| `m_EigeneVerteilung` | leer | wie sich die Fälle verteilen, siehe [Verteilung](#verteilung). Leer: die Voreinstellung |
| `m_Ablauf` | Pause bis 5 m | siehe [Ablauf](#ablauf) |

**Wo sie liegen**, ist bei jedem Start anders. Die Mod sucht freie Plätze, mindestens 2 m auseinander. Gemieden werden Wasser, Gebäude, Hänge ab rund 30 Grad, Fahrzeuge und andere Hindernisse. Gemessen ist das auf Arland an einem Hang, in einem Dorf und am Ufer, bei Fahrzeugen nur im Skript gelesen.

**Ist zu wenig Platz**, entstehen weniger Figuren. Im Log steht dann, wie viele es sind, und die Verteilung gilt für die, die Platz haben. Wähle den Radius größer.

**Wie viel Leistung** viele Verwundete kosten, steht unter [Grenzen](grenzen.md#leistung).

## Marker "Verwundeter"

`Prefabs/EV/EV_Verwundeter.et`

| Feld | Standard | Bedeutung |
|---|---|---|
| `m_sFigur` | leer | Figur, die entsteht. Leer: ein zufälliger Zivilist |
| `m_sVorhandeneFigur` | leer | Name einer Figur, die schon in der Welt steht. Dann entsteht keine neue |
| `m_sVorlage` | `T1_Oberschenkel` | fertiger Fall, auswählbar aus der Liste |
| `m_EigenerFall` | leer | eigener Fall mit denselben Feldern wie eine [Vorlage](vorlagen.md). Ist er angelegt, gilt er statt der Vorlage |
| `m_Ablauf` | Pause bis 5 m | siehe [Ablauf](#ablauf) |

Die Figur entsteht genau dort, wo der Marker steht, und schaut in seine Richtung. Platz sucht die Mod hier nicht, achte also selbst darauf, dass nichts im Weg ist.

Gibt es die Figur aus `m_sVorhandeneFigur` nicht oder lebt sie nicht, steht eine Warnung im Log, und es geschieht nichts.

## Verteilung

Jede Zahl ist ein **Anteil**, keine Stückzahl. Die Voreinstellung ergibt bei 25 Figuren genau diese Zahlen:

| Feld | Standard | Bedeutung |
|---|---|---|
| `m_iT1` | 4 | SK I, sofort behandeln |
| `m_iT2` | 6 | SK II, dringend |
| `m_iT3` | 10 | SK III, kann warten |
| `m_iT4` | 2 | SK IV, abwartend |
| `m_iTote` | 3 | Tote |
| `m_aEinzelne` | leer | bestimmte Fälle zusätzlich, je mit Kennung und Anteil |

- **Die Anteile werden genau eingehalten**, soweit es aufgeht. Zwölf Figuren ergeben mit der Voreinstellung 2 / 3 / 5 / 1 / 1. Gewürfelt wird nur, wer welchen Fall bekommt und wo er liegt.
- **Innerhalb einer Klasse wechseln sich die Fälle ab.** Bei vier SK I sind es vier verschiedene.
- **Nur eine Klasse:** alle anderen Anteile auf 0. Mit `m_iT1` auf 1 und dem Rest auf 0 sind alle SK I.
- **Ohne Tote:** `m_iTote` auf 0.
- **Nur ein bestimmter Fall:** die fünf Klassen auf 0 und unter `m_aEinzelne` einen Eintrag mit seiner Kennung, zum Beispiel `T2_BeinArm`.

Stehen alle Anteile auf 0, entsteht niemand, und im Log steht eine Warnung.

Die Voreinstellung selbst steht in `Configs/EV/Vorlagen.conf` bei den Vorlagen. Sie gilt auch für "Gemischt" beim [Game Master](game-master.md#gemischt-viele-auf-einmal).

## Ablauf

Bei beiden Markern und bei der Aktion `EV_SzenarioVerwunde`:

| Feld | Standard | Bedeutung |
|---|---|---|
| `m_ePause` | `DISTANCE` | siehe unten |
| `m_fAbstandM` | 5 | so nah muss ein Spieler kommen, 1 bis 50 m. Gilt nur mit `DISTANCE` |
| `m_bVerlangsamung` | aus | nach der Pause verschlechtert sich der Zustand langsamer, bis zum ersten Verband oder Tourniquet |
| `m_fFaktor` | 10 | 10 heißt zehnmal langsamer, 2 bis 50. Gilt nur mit Verlangsamung |

| Pause | Der Verwundete wartet |
|---|---|
| `NONE` | gar nicht. Er läuft los, sobald er liegt, nach 5 Sekunden |
| `DISTANCE` | bis ein Spieler nah genug ist |
| `TREATMENT` | bis zur ersten Behandlung, egal wie nah jemand ist |

Behandlung, neuer Schaden, die Aktion `EV_SzenarioWecke` und Skripte beenden jede Pause, auch bei `DISTANCE`. Auch die Aktion des Scenario Framework, die ein Tourniquet anlegt oder abnimmt, weckt (im Skript gelesen, nicht gemessen). Alles Weitere steht unter [Skript-Aufrufe](skript.md#pause). Spielerfiguren werden hier nie pausiert.

## Scenario Framework

Zwei Aktionen stehen neben denen des Spiels:

| Aktion | Wirkung |
|---|---|
| `EV_SzenarioVerwunde` | gibt allen Figuren des Ziels einen Fall, eine Sekunde nach dem Auslösen |
| `EV_SzenarioWecke` | beendet die Pause bei allen Figuren des Ziels. Bei einem Marker auch für die, die erst noch entstehen |

| Feld | Aktion | Bedeutung |
|---|---|---|
| `m_Ziel` | beide | wen es trifft: Figur, Gruppe, Slot, Layer, einer der beiden Marker oder eine Liste davon |
| `m_sVorlage` | Verwunde | Kennung des Falls, voreingestellt `T1_Oberschenkel` |
| `m_EigenerFall` | Verwunde | gilt statt der Vorlage |
| `m_Verteilung` | Verwunde | verteilt auf alle Figuren des Ziels, gilt statt Vorlage und eigenem Fall |
| `m_Ablauf` | Verwunde | leer: Pause, bis ein Spieler auf 5 m herankommt |

**Wer schon verwundet ist, bleibt bei `EV_SzenarioVerwunde`, wie er ist.** Löst die Aktion ein zweites Mal aus, bekommt also niemand, der gerade versorgt wird, einen neuen Fall. Ein Marker lohnt sich deshalb nur als Ziel von `EV_SzenarioWecke`: Seine Figuren haben ihren Fall schon.

### Direkt am Slot

Soll ein Trupp von Anfang an verwundet sein, kommt `EV_SzenarioVerwunde` am Slot unter **Activation Actions**. Das Ziel bleibt leer: Dann trifft es alle, die dieser Slot erzeugt. Ein ganzer Trupp geht ohne Umweg, auch mit Verteilung.

### An einem Auslöser

So werden vier Soldaten verwundet, sobald ein Spieler den Auslöser betritt:

1. Wie im Scenario Framework üblich eine `Area` und darin einen `Layer` anlegen.
2. Im Layer einen `SlotAI` setzen und benennen, zum Beispiel `Trupp`. Bei `m_sObjectToSpawn` die Gruppe wählen, etwa `Group_US_FireTeam.et`.
3. Im selben Layer einen `SlotPlayerTrigger` setzen.
4. Dort unter **Trigger Actions** die Aktion `EV_SzenarioVerwunde` anlegen.
5. Als `m_Ziel` ein `SCR_ScenarioFrameworkGetLayerBase` wählen und bei `m_sLayerBaseName` den Namen `Trupp` eintragen.

Zwei Dinge sind dabei wichtig:

- **Trigger Actions, nicht Activation Actions.** Activation Actions laufen schon beim Laden der Mission, nicht erst beim Betreten.
- **Das Ziel muss ausgefüllt sein.** Ohne Ziel geschieht an einem Auslöser nichts, und im Log steht eine Warnung (im Skript gelesen, nicht gemessen).

Eine Massenlage weckst du genauso, mit `EV_SzenarioWecke` und als Ziel `SCR_ScenarioFrameworkGetEntityByName` mit dem Namen des Markers.

### Eigenheiten des Spiels

- **Fehlerzeile beim Verlassen eines Auslösers:** Im Log steht dann `Incompatible parameter '0', expected 'IEntity', got 'void' (method 'OnActivate')`. Sie kommt auch mit den Aktionen des Spiels und hatte im Test keine Folgen.
- **Gesunde Figuren aus einem `SlotAI` können weglaufen.** Im Test liefen sie mehr als 50 m weit weg, auch ohne eine Aktion dieser Mod. Die Ursache ist nicht geklärt. Das Spiel gibt ihnen ohne eigenen Wegpunkt einen zum Verteidigen (im Skript gelesen). Sollen sie stehen bleiben, versuche am Slot das Feld `m_sWPToSpawn` zu leeren. Ob das hilft, ist nicht gemessen. Wer verwundet ist, bleibt liegen.
- **Patrouillen des Spiels** löschen Mitglieder, die weit von allen Spielern entfernt sind, samt ihrem Zustand (im Skript gelesen, nicht gemessen). Nimm für Verwundete lieber die Marker.

## Während der Mission

Der Game Master sieht diese Figuren wie jede andere und kann sie ändern, wecken, wieder pausieren oder heilen. Skripte erreichen sie über den Marker, siehe [Skript-Aufrufe](skript.md#marker-ansprechen).

Wer geheilt wird, steht auf, und seine KI läuft wieder.

**Lade keinen Spielstand, in dem Verwundete warten.** Danach ist ihre Pause weg, niemand blutet mehr, und wache Verwundete aus Markern stehen auf. Starte die Mission lieber neu. Einzelheiten stehen unter [Grenzen](grenzen.md#beim-laden-eines-spielstands).
