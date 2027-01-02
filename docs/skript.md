# Skript-Aufrufe

Mit diesen Aufrufen bekommt eine Figur Verletzungen, bleibt in ihrem Zustand stehen und läuft weiter, sobald jemand kommt, sie behandelt oder verletzt. Gerechnet wird alles von ACE.

Ganz ohne Skript geht es mit den Markern unter [Missionen bauen](mission.md).

Alle Aufrufe wirken **nur auf dem Server** und nur auf lebende Figuren. Sie gehören also in ein Skript, das dort läuft, zum Beispiel in eine eigene Komponente am Spielmodus oder in einen Auslöser.

## Beispiel: fertiger Fall

```
IEntity figur = GetGame().GetWorld().FindEntityByName("Verwundeter1");

EV_Verwundung fall = EV_Verwundung.AusVorlage("T1_Oberschenkel");
if (fall)
	EV_Verwundete.Setze(figur, fall);
```

`Verwundeter1` ist der Name, den die Figur in der Welt trägt. Jede andere Spielfigur geht genauso. Alle Kennungen stehen unter [Vorlagen](vorlagen.md).

Ein Fall aus einer Vorlage heilt die Figur zuerst und pausiert sie dann, bis ein Spieler auf 5 m herankommt. Spielerfiguren pausiert er nicht. Ausnahme ist die Vorlage `Tot`: Diese Figur ist sofort tot. Alle Felder lassen sich vor `Setze` noch ändern, zum Beispiel `fall.m_fWeckRadiusM = 15;`.

## Beispiel: eigener Fall

Ein Verwundeter mit schwerer Wunde am linken Oberschenkel und 75 % Blut, der wartet, bis er geweckt wird:

```
EV_Verwundung fall = new EV_Verwundung();
fall.SetzeWunde("LThigh", EV_Verwundung.WUNDE_SCHWER);
fall.m_fBlut = 0.75;
fall.m_bPause = true;

if (!EV_Verwundete.Setze(figur, fall))
	Print("Fall wurde nicht gesetzt", LogLevel.WARNING);
```

Später, zum Beispiel aus einem Auslöser:

```
EV_Verwundete.Wecke(figur);
```

Im Test blieb ein NPC mit dieser Verletzung 15 Minuten lang unverändert. Nach dem Wecken starb er ohne Hilfe nach 1:22 Minuten, genauso schnell wie ohne Pause. Die Zeit gilt für die Einstellungen unter [Grenzen](grenzen.md#womit-gemessen-wurde).

## Beispiel: neue Figuren

Ein einzelner Verwundeter und eine Massenlage mit 25 Figuren im Umkreis von 20 m:

```
EV_Verwundung fall = EV_Verwundung.AusVorlage("T3_Unterarm");
IEntity figur = EV_Verwundete.Spawne(string.Empty, "100 1 135", fall);

EV_Massenlage lage = EV_Verwundete.SpawneMassenlage("150 1 135", 20, 25);
```

Ohne Prefab entstehen zufällige Zivilisten. `Spawne` stellt die Figur sofort und genau an diesen Ort, ihr Fall kommt eine Sekunde später. Eine Massenlage sucht freie Plätze, und ihre Figuren entstehen nacheinander, eine je Sekunde. Das gilt über alle Massenlagen und Marker zusammen.

Mit eigener Verteilung, eigenem Ablauf und eigenen Figuren:

```
EV_Verteilung verteilung = EV_Verteilung.Standard();
verteilung.m_iTote = 0;

EV_Ablauf ablauf = EV_Ablauf.Standard();
ablauf.m_ePause = EV_EPausenwahl.TREATMENT;

array<ResourceName> soldaten = {"{26A9756790131354}Prefabs/Characters/Factions/BLUFOR/US_Army/Character_US_Rifleman.et"};
EV_Massenlage lage = EV_Verwundete.SpawneMassenlage("150 1 135", 20, 10, verteilung, ablauf, soldaten);
```

**Immer mit `Standard()` beginnen, nicht mit `new`.** Ein mit `new` angelegtes Objekt hat keine Voreinstellungen, alle Anteile wären 0. Was die Felder bedeuten, steht unter [Verteilung](mission.md#verteilung) und [Ablauf](mission.md#ablauf).

## Marker ansprechen

Ein Marker lässt sich über seinen Namen in der Welt wecken, hier einer mit dem Namen `Massenlage`:

```
EV_Marker marker = EV_Marker.Cast(GetGame().GetWorld().FindEntityByName("Massenlage"));
if (marker)
	marker.Wecke();
```

`marker.GetLage()` liefert seine `EV_Massenlage`, auch bei einem einzelnen Verwundeten. Solange das Spiel nicht läuft und auf Clients ist sie `null`.

## Aufrufe

| Aufruf | Wirkung |
|---|---|
| `EV_Verwundung.AusVorlage(kennung)` | liefert einen fertigen Fall, `null` bei unbekannter Kennung |
| `EV_Verwundete.Setze(figur, fall)` | setzt einen Fall. Danach pausiert die Figur oder läuft los, je nach `m_bPause` |
| `EV_Verwundete.Spawne(prefab, ort, fall)` | stellt eine neue Figur hin und gibt sie zurück. `null`, wenn das Prefab keine Figur ist oder der Aufruf nicht vom Server kommt |
| `EV_Verwundete.SpawneMassenlage(mitte, radius, anzahl, verteilung, ablauf, prefabs)` | erzeugt eine Massenlage. Die letzten drei Angaben dürfen fehlen. `null`, wenn der Aufruf nicht vom Server kommt |
| `EV_Verwundete.Pausiere(figur, radius)` | hält die Figur an. `radius` in Metern darf fehlen und ist dann 0: Kein Spieler weckt sie durch Näherkommen. Stellt ACE sich gerade noch auf einen neuen Fall ein, läuft das erst zu Ende |
| `EV_Verwundete.Wecke(figur)` | lässt sie weiterlaufen, normal oder verlangsamt |
| `EV_Verwundete.SetzeZeitfaktor(figur, faktor)` | 1 = normal, 0.1 = zehnmal langsamer. Weckt eine pausierte Figur nicht |
| `EV_Verwundete.IstPausiert(figur)` | `true`, solange sie steht, auch in der ersten Minute nach `Setze` ([Ablauf](#was-nach-setze-geschieht)) |
| `EV_Verwundete.IstVerwundeter(figur)` | `true`, sobald ein Fall gesetzt oder die Figur pausiert wurde, bis sie geheilt wird oder stirbt |
| `EV_Verwundete.IstAmLeben(figur)` | `true`, solange die Figur lebt, auch bewusstlos |

`Setze`, `Pausiere`, `Wecke` und `SetzeZeitfaktor` geben `false` zurück, wenn der Aufruf abgelehnt wurde: Die Figur ist tot, es ist keine Figur, oder er kam nicht vom Server. `Setze` lehnt auch Figuren ohne ACE Medical ab und meldet `false`, wenn eine Figur mit `m_bTot` nicht stirbt, weil die Mission sie unsterblich macht. `SetzeZeitfaktor` lehnt jeden Wert ab, der nicht über 0 und höchstens 1 ist.

### Massenlage: `EV_Massenlage`

| Aufruf | Wirkung |
|---|---|
| `GetFiguren(liste)` | füllt die Liste mit allen Figuren, die schon da sind |
| `IstVollstaendig()` | `true`, sobald alle entstanden sind |
| `Wecke()` | beendet die Pause bei allen, auch bei denen, die erst noch entstehen |
| `IstGeweckt()` | `true` nach `Wecke()`. Wer einzeln aufwacht, zählt hier nicht |

## Der Fall: `EV_Verwundung`

### Verletzung

Was du hier nicht angibst, bleibt an der Figur, wie es ist. Einzige Ausnahme: Wer `m_fPneumothorax` setzt, legt damit auch den Spannungspneumothorax neu fest.

| Feld | Standard | Bedeutung |
|---|---|---|
| `SetzeWunde(zone, zustand)` | - | Wunde an einer Trefferzone, mehrere sind möglich. 1 = heil, die Blutung dort endet |
| `m_fBlut` | unverändert | Blutmenge, 0 bis 1 |
| `m_fPneumothorax` | unverändert | Lungenverlust, 0 bis 1 |
| `m_bSpannungspneumothorax` | `false` | wirkt nur zusammen mit `m_fPneumothorax` über 0 |
| `m_fSchmerz` | unverändert | 0 = keiner, ab 0,2 spürbar, ab 0,67 am stärksten |
| `m_bBewusstlos` | `false` | macht bewusstlos. ACE lässt die Figur später von selbst aufwachen, wenn ihr Zustand es zulässt |
| `m_bAtemwegSetzen` | `false` | muss `true` sein, damit die beiden nächsten Felder gelten |
| `m_bZungeVerlegt` | `false` | Atemweg durch die Zunge verlegt |
| `m_bErbrochenes` | `false` | Atemweg durch Erbrochenes verlegt |
| `m_bVorherHeilen` | `false` | heilt die Figur vollständig, bevor der Fall gesetzt wird. Auch eine laufende Infusion endet, ein Tourniquet bleibt dran |
| `m_bTot` | `false` | die Figur bekommt Wunden und Blutverlust und ist dann tot. Sie pausiert nicht und wird nicht weggeräumt |

Für die Schwere einer Wunde gibt es drei feste Werte: `WUNDE_LEICHT` (0.8), `WUNDE_MITTEL` (0.6) und `WUNDE_SCHWER` (0.3). Unter 0.1 geht es nicht, denn eine zerstörte Zone an Kopf, Brust oder Bauch kann einen NPC sofort töten.

Außer bei `m_bTot` legt kein Feld fest, wie es ausgeht, das entscheiden ACE und die Helfer. Verblutet ein Fall ohne Behandlung voraussichtlich früher als 45 Sekunden nach dem Wecken, steht eine Warnung im Log, wie alle Meldungen der Mod mit `[Casualty Scenario]` davor. Gleiche Warnungen stehen nur einmal da, die Zeit ist auf 5 Sekunden gerundet. Gesetzt wird er trotzdem. Lunge und Atemweg rechnet die Warnung nicht mit.

### Ablauf

Diese Felder gelten bei **jedem** `Setze` neu. Ein zweiter Fall ohne `m_bPause = true` hebt eine Pause also auf, sobald ACE eingerechnet hat.

| Feld | Standard | Aus einer Vorlage | Bedeutung |
|---|---|---|---|
| `m_bPause` | `false` | `true` | die Figur steht, bis sie geweckt wird |
| `m_bPauseNurNpc` | `false` | `true` | Figuren, die ein Spieler steuert, werden nicht pausiert |
| `m_fWeckRadiusM` | 0 | 5 | so nah muss ein Spieler kommen, damit die Pause endet, in Metern. 0 = Näherkommen weckt nicht |
| `m_fZeitfaktor` | 1 | 1 | Tempo, sobald sie nicht pausiert, bis zur [ersten Blutstillung](#verlangsamung). 0.1 = zehnmal langsamer |
| `m_fEinrechnenS` | 60 | 60 | Zeit zum Einrechnen in Sekunden: So lange stellt ACE Puls, Blutdruck und Sättigung auf die Verletzung ein. Mindestens 5 |

## Trefferzonen

`Head` `Neck` `Chest` `Abdomen` `Hips`
`LArm` `RArm` `LForearm` `RForearm` `LHand` `RHand`
`LThigh` `RThigh` `LCalf` `RCalf` `LFoot` `RFoot`

`L` ist links, `R` ist rechts. Bei einem falschen Namen steht eine Warnung im Log, der übrige Fall wird trotzdem gesetzt.

## Was nach `Setze` geschieht

1. Die Figur wird angehalten, dann werden die Werte gesetzt. Ein NPC legt sich hin, seine KI wird abgeschaltet.
2. ACE stellt Puls, Blutdruck und Sättigung ein, in der Voreinstellung 60 Sekunden lang. Alles andere steht, die Figur verliert in dieser Zeit kein Blut.
3. Zuletzt wird der Atemweg gesetzt. Danach pausiert die Figur oder läuft los.

Alle Zeiten in diesem Handbuch zählen ab diesem Moment, bei einer pausierten Figur ab dem Wecken.

Spieler in der Nähe wecken erst, wenn das Einrechnen fertig ist. `Wecke`, eine Behandlung und zugefügter Schaden brechen es ab, frühestens 5 Sekunden nach dem Setzen.

## Pause

Blut, Puls, Blutdruck, Sättigung, Pneumothorax und Gehirn bleiben stehen. Niemand wacht auf oder erbricht, Medikamente wirken nicht weiter und klingen nicht ab, die Kleidung wird nicht blutiger.

**Die Pause beginnt nur auf Befehl**, mit `Setze` oder `Pausiere`. Ist sie einmal zu Ende, setzt sie nicht wieder ein, auch nicht, wenn sich der Spieler entfernt.

Sie endet, sobald eines davon geschieht:

- **Ein Spieler kommt näher** als der Weckradius. Er muss leben und wach sein. Wer selbst pausiert oder nach einem gesetzten Fall noch blutet, zählt nicht. NPC wecken durch Näherkommen nie.
- **Jemand behandelt die Figur:** Verband, Tourniquet (anlegen oder abnehmen), Infusion, Injektor, Riechsalz, Brustpflaster, Nadel, Tubus, Maske, Koffer (Medical Kit), Heilstation, Wiederbelebung, Umlagern, Kopf überstrecken oder Erbrochenes entfernen. Untersuchen weckt nicht. Alles davon ist auf einem eigenen Server gemessen, das Abnehmen des Tourniquets nur per Skript, siehe [Grenzen](grenzen.md#auf-eigenen-servern).
- **Die Figur bekommt Schaden ab**, gleich von wem und auch ohne Spieler in der Nähe: Schuss, Splitter, Aufprall, Feuer. Ein Treffer, den die Weste abfängt, zählt mit. Nicht gezählt wird ein Aufprall in den ersten 5 Sekunden nach `Setze` und nach Beginn der Pause, denn da fällt die Figur gerade um. Auch das bloße Bewusstlosmachen per Skript zählt nicht.
- Ein Skript ruft `Wecke` auf oder setzt einen neuen Fall ohne `m_bPause`.
- Die Figur wird vollständig geheilt, zum Beispiel vom Game Master. Dann ist sie gesund, steht auf, und ihre KI läuft wieder.

**Die Figur ist nicht unverwundbar:** Ein Treffer in der Pause verletzt sie wie sonst und kann sie töten.

Nach dem Wecken bleibt ein NPC liegen und seine KI aus, auch wenn er versorgt ist oder aus der Bewusstlosigkeit aufwacht. Erst vollständiges Heilen gibt ihn dem Spiel zurück.

## Ereignisse

```
void Anmelden()
{
	if (EV_Verwundete.GetOnGeweckt())
		EV_Verwundete.GetOnGeweckt().Insert(BeiGeweckt);

	if (EV_Verwundete.GetOnGestorben())
		EV_Verwundete.GetOnGestorben().Insert(BeiGestorben);
}

void BeiGeweckt(IEntity verwundeter, IEntity wecker)
{
	// wecker: Spieler in der Nähe, Helfer oder Verursacher des Schadens
}

void BeiGestorben(IEntity verwundeter)
{
}
```

- Beide Aufrufe liefern `null` auf Clients und solange keine Welt läuft.
- `wecker` ist `null` bei `Wecke`, bei einer Wiederbelebung, beim Abnehmen eines Tourniquets und bei Schaden ohne Verursacher. Auf einem eigenen Server ist er es auch, wenn ein Spieler ein Tourniquet anlegt.
- Endet die Pause durch Heilen oder einen neuen Fall ohne Pause, kommt `GetOnGeweckt` nicht.
- `GetOnGeweckt` kann mitten in einem Treffer kommen. Lösche oder töte die Figur darin nicht sofort, sondern mit `CallLater`.
- Als Tote gesetzte Figuren lösen `GetOnGestorben` nicht aus.

## Verlangsamung

Gebremst wird nur, was die Figur schlechter macht: Blutverlust, Pneumothorax, Erbrechen, sinkende Sättigung bei verlegtem Atemweg und Gehirnschaden. Behandlung und Erholung laufen normal schnell. Nur solange der Atemweg verlegt ist, stellen sich auch Puls und Blutdruck langsamer um.

Einschalten: `fall.m_fZeitfaktor = 0.1;` vor `Setze` oder später `EV_Verwundete.SetzeZeitfaktor(figur, 0.1);`. Die Zeiten der fertigen Fälle stehen unter [Vorlagen](vorlagen.md).

**Sie endet mit der ersten Blutstillung**, also mit dem ersten Verband oder Tourniquet, auch wenn es an einem Pausierten angelegt wird. Danach läuft alles normal schnell, bis ein Skript oder der Game Master sie neu einschaltet. Morphin und Kochsalz beenden sie nicht. Medikamente wirken und verklingen auch verlangsamt in normaler Zeit.

## Herzstillstand beim NPC

Steht der Herzstillstand für KI in der Mission auf 0 (`m_bCardiacArrestForAIEnabled`, so ist es auch voreingestellt), stirbt ein NPC dabei sofort. Retten lässt er sich also nur vorher. Die Mod ändert daran nichts. Was sich mit 1 ändert, steht in der [README](https://github.com/JanneckLange/AR-Casualty_Scenario#optional-cardiac-arrest-for-ai).
