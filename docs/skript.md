# Skript-Aufrufe

Mit diesen Aufrufen bekommt eine Figur eine Verletzung, bleibt in ihrem Zustand stehen und läuft auf Befehl weiter. Gerechnet wird alles von ACE.

Alle Aufrufe wirken **nur auf dem Server** und nur auf lebende Figuren.

## Beispiel

Ein Verwundeter mit schwerer Wunde am linken Oberschenkel und 75 % Blut, der wartet, bis er geweckt wird:

```
IEntity figur = GetGame().GetWorld().FindEntityByName("Verwundeter1");

EV_Verwundung fall = new EV_Verwundung();
fall.SetzeWunde("LThigh", EV_Verwundung.WUNDE_SCHWER);
fall.m_fBlut = 0.75;
fall.m_bPause = true;

if (!EV_Verwundete.Setze(figur, fall))
	Print("Fall wurde nicht gesetzt", LogLevel.WARNING);
```

`Verwundeter1` ist der Name, den die Figur in der Welt trägt. Jede andere Spielfigur geht genauso.

Später, zum Beispiel aus einem Auslöser:

```
EV_Verwundete.Wecke(figur);
```

Im Test blieb ein NPC mit dieser Verletzung und abgeschalteter KI 15 Minuten lang unverändert. Nach dem Wecken starb er ohne Hilfe nach 1:22 Minuten, genauso schnell wie ohne Pause. Die Zeit gilt für einen Blutungsfaktor von 1,15 (`m_fBleedingRateScale`).

## Aufrufe

| Aufruf | Wirkung |
|---|---|
| `EV_Verwundete.Setze(figur, fall)` | setzt einen Fall. Danach pausiert die Figur oder läuft los, je nach `m_bPause` |
| `EV_Verwundete.Pausiere(figur)` | hält die Figur an. Stellt ACE sich gerade noch auf einen neuen Fall ein, läuft das erst zu Ende |
| `EV_Verwundete.Wecke(figur)` | lässt sie weiterlaufen, normal oder verlangsamt |
| `EV_Verwundete.SetzeZeitfaktor(figur, faktor)` | 1 = normal, 0.1 = zehnmal langsamer. Weckt eine pausierte Figur nicht |
| `EV_Verwundete.IstPausiert(figur)` | `true`, solange sie steht, auch in der ersten Minute nach `Setze` ([Ablauf](#was-nach-setze-geschieht)) |

Die ersten vier geben `false` zurück, wenn der Aufruf abgelehnt wurde: Die Figur ist tot, es ist keine Figur, oder er kam nicht vom Server. `Setze` lehnt auch Figuren ohne ACE Medical ab, `SetzeZeitfaktor` jeden Wert, der nicht über 0 und höchstens 1 ist.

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
| `m_bHerzstillstand` | `false` | löst den Herzstillstand aus |
| `m_bAtemwegSetzen` | `false` | muss `true` sein, damit die beiden nächsten Felder gelten |
| `m_bZungeVerlegt` | `false` | Atemweg durch die Zunge verlegt |
| `m_bErbrochenes` | `false` | Atemweg durch Erbrochenes verlegt |
| `m_bVorherHeilen` | `false` | heilt die Figur vollständig, bevor der Fall gesetzt wird |

Für die Schwere einer Wunde gibt es drei feste Werte: `WUNDE_LEICHT` (0.8), `WUNDE_MITTEL` (0.6) und `WUNDE_SCHWER` (0.3). Unter 0.1 geht es nicht, denn eine zerstörte Zone an Kopf, Brust oder Bauch kann einen NPC sofort töten.

### Ablauf

Diese Felder gelten bei **jedem** `Setze` neu. Ein zweiter Fall ohne `m_bPause = true` hebt eine Pause also auf, sobald ACE eingerechnet hat.

| Feld | Standard | Bedeutung |
|---|---|---|
| `m_bPause` | `false` | die Figur steht, bis sie geweckt wird |
| `m_fZeitfaktor` | 1 | Tempo, sobald sie nicht pausiert. 0.1 = zehnmal langsamer |
| `m_bHerzstillstandStattTod` | `false` | ein NPC geht in den Herzstillstand, statt sofort zu sterben |
| `m_fEinrechnenS` | 60 | Zeit zum Einrechnen in Sekunden: So lange stellt ACE Puls, Blutdruck und Sättigung auf die Verletzung ein. Mindestens 5 |

## Trefferzonen

`Head` `Neck` `Chest` `Abdomen` `Hips`
`LArm` `RArm` `LForearm` `RForearm` `LHand` `RHand`
`LThigh` `RThigh` `LCalf` `RCalf` `LFoot` `RFoot`

`L` ist links, `R` ist rechts. Bei einem falschen Namen steht eine Warnung im Log, der übrige Fall wird trotzdem gesetzt.

## Was nach `Setze` geschieht

1. Die Figur wird angehalten, dann werden die Werte gesetzt.
2. ACE stellt Puls, Blutdruck und Sättigung ein, in der Voreinstellung 60 Sekunden lang. Alles andere steht, die Figur verliert in dieser Zeit kein Blut.
3. Zuletzt wird der Atemweg gesetzt. Danach pausiert die Figur oder läuft los.

Alle Zeiten auf dieser Seite zählen ab diesem Moment, bei einer pausierten Figur ab dem Wecken.

Kommt `Wecke` schon beim Einrechnen, läuft die Figur früher los, frühestens 5 Sekunden nach dem Setzen.

## Pause

- Blut, Puls, Blutdruck, Sättigung, Pneumothorax und Gehirn bleiben stehen. Niemand wacht auf oder erbricht.
- Neue Blutungen und Infusionen in der Pause wirken erst nach dem Wecken. Es geht nichts davon verloren.
- **Die Figur ist nicht unverwundbar.** Ein Treffer beschädigt sie auch in der Pause sofort und kann sie töten.
- Die Pause endet mit `Wecke` oder mit einem neuen `Setze` ohne `m_bPause`. Annäherung und Behandlung wecken nicht.

## Verlangsamung

Gebremst wird nur, was die Figur schlechter macht: Blutverlust, Pneumothorax, Erbrechen, sinkende Sättigung bei verlegtem Atemweg und Gehirnschaden. Behandlung und Erholung laufen normal schnell. Nur solange der Atemweg verlegt ist, stellen sich auch Puls und Blutdruck langsamer um.

| Oberschenkel schwer, Blut 75 % | Tot ohne Hilfe nach |
|---|---|
| normal | 1:22 min |
| Faktor 0.1 | 13:19 min |

## Herzstillstand beim NPC

Hat die Mission den Herzstillstand für KI ausgeschaltet (`m_bCardiacArrestForAIEnabled`), stirbt ein NPC dabei sofort. Mit `m_bHerzstillstandStattTod = true` bleibt er am Leben, damit er wiederbelebt werden kann. Die Wiederbelebung selbst ist noch nicht geprüft. Die Einstellung der Mission bleibt für alle anderen Figuren, wie sie ist.

Ohne Hilfe stirbt er dann am Gehirnschaden, im Test nach 10:11 Minuten.
