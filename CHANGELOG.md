# Änderungen

Aus Sicht dessen, der die Mod benutzt. Neues kommt unter "Unveröffentlicht" und wandert mit einer Version unter ihre Nummer.

## Unveröffentlicht

## 0.9.1 (Testversion)

Korrekturen für eigene Server. Gemessen zusätzlich auf einem eigenen Server mit einem Spieler und ohne ACE Medical Hitzones. Was ein geladener Spielstand verliert und was offen ist, steht im Handbuch unter "Grenzen".

- Behoben: Auf einem eigenen Server weckte ein angelegtes Tourniquet den Verwundeten nicht, er blieb pausiert
- Behoben: Auf einem eigenen Server blieb ein Verwundeter stehen, nachdem der Game Master ihn übernommen und wieder freigegeben hatte. Jetzt legt er sich wieder hin
- Auch das Abnehmen eines Tourniquets beendet die Pause. Auf eigenen Servern geht das an Lebenden nur per Skript, das Spiel lässt es den Spieler dort nicht abnehmen

## 0.9.0 (Testversion)

Die erste Version. Gemessen in der Workbench mit einem Spieler, noch nicht im Mehrspieler, nicht auf einem eigenen Server und nicht nach Speichern und Laden.

- Game Master: drei neue Reiter in "Eigenschaften bearbeiten" für Vorlagen, Wunden, Atmung, Bewusstlosigkeit, Schmerz, Pause und Verlangsamung, bei NPC und Spielern, auch bei mehreren zugleich
- Game Master: medizinischer Überblick beim Überfahren einer Figur mit Körperbild, Werten, Verlauf der letzten 10 Minuten und Behandlungen. Er ersetzt fünf Zeilen im Panel des Spiels
- Game Master: "Gemischt" verteilt eine Mischung aus Fällen und Toten auf alle ausgewählten NPC
- Marker "Massenlage" für die Workbench: bis zu 100 Verwundete im Umkreis (gemessen bis 25), mit einstellbarer Verteilung nach Sichtungskategorie, einzelnen Fällen und Toten. Die Figuren entstehen nacheinander auf freien Plätzen
- Marker "Verwundeter": eine neue oder eine schon vorhandene Figur, mit Vorlage oder eigenem Fall
- Scenario Framework: zwei Aktionen, um Figuren zu verwunden und zu wecken
- Skripte: neue Verwundete und ganze Massenlagen erzeugen
- Texte im Spiel auf Deutsch und Englisch, Feldbeschreibungen in der Workbench nur auf Deutsch
- Zwölf fertige Fälle von der leichten Handwunde bis zum Toten, für Game Master, Marker und Skripte
- Eigene Fälle per Skript: Wunden, Blut, Pneumothorax, Atemweg, Schmerz, Bewusstlosigkeit und Tote
- Pause: Der Zustand einer Figur bleibt stehen, auch Medikamente und Blut auf der Kleidung. Sie endet, wenn ein Spieler nahe kommt, jemand die Figur behandelt, sie Schaden nimmt oder ein Skript sie weckt
- Verwundete NPC legen sich hin und bleiben liegen, ihre KI ist aus, auch nachdem ein Game Master sie übernommen hatte. Vollständiges Heilen gibt sie dem Spiel zurück
- Verlangsamung: Eine Figur verschlechtert sich langsamer, bis der erste Verband oder das erste Tourniquet angelegt ist. Behandlung und Erholung laufen normal schnell
- Ereignisse für Skripte: Verwundeter geweckt, Verwundeter gestorben
- Warnung im Log und Hinweis im Fenster, wenn ein eigener Fall ohne Behandlung voraussichtlich in weniger als 45 Sekunden verblutet
- Behoben: ACE Dev brach mit einem Skriptfehler ab, wenn ein Game Master ohne eigene Figur einen Blutenden übernahm
