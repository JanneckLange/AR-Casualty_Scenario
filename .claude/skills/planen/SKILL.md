---
name: planen
description: Phase 1 eines Schritts der Mod Casualty Scenario - schreibt schritte/<nr>_<name>/plan.md mit nachgeschlagenen ACE-Klassen und Signaturen, Dateien und Messliste und legt ihn zu Stopp 1 vor. Verwenden, wenn der Nutzer "Schritt n", "weiter", "fang an", "planen" oder "als Nächstes" sagt und der Schritt in Phase 1 steht, oder wenn eine neue Funktion in die Mod soll.
---

# Phase 1: Planen

Der Mod-Plan sagt, was entsteht. Hier wird daraus ein Bauplan für **einen** Schritt, an dem nichts mehr zu raten ist. Es entsteht kein Code in `mod/`.

1. **Stand:** `node werkzeug/ev.mjs stand`, dann `schritte/<nr>_<name>/stand.md` und die dort genannten Abschnitte von `plan/mod-plan.md` lesen. Ist der Schritt davor nicht fertig, das sagen und fragen.
2. **Nachschlagen:** Jede Klasse, Methode und jedes Feld, das der Schritt anfasst, mit dem Agenten `ace-leser` in den Skripten belegen: Datei und Zeile, genaue Signatur, wer ruft auf, Server oder Client.
   Mehrere unabhängige Fragen gleichzeitig an mehrere Agenten. Meldet `ev stand` eine geänderte ACE-Version, zuerst die sieben Klassen aus Abschnitt 11 neu ansehen.
3. **Widersprüche** zwischen Mod-Plan und Skript: Der Mod-Plan wird berichtigt, bevor weitergeplant wird. Ändert sich dadurch, was die Mod kann, den Nutzer fragen.
4. **`plan.md` schreiben:**
   - *Ziel* in zwei Sätzen und "Fertig, wenn" aus `stand.md`.
   - *Dateien:* Pfad, Klasse, Aufgabe in einem Satz.
   - *Eingriffe:* Tabelle fremde Klasse, Methode mit Signatur, Fundstelle, was sich ändert, was ohne Eintrag an der Figur passiert.
   - *Messliste:* Fall, Aufbau, Messgröße, erwarteter Wert mit Herkunft (`ev verlauf` oder Skriptstelle), erlaubte Abweichung, Dauer. Immer eine Kontrollfigur ohne unsere Mod-Werte.
   - *Offen und Risiken:* was nur im Spiel zu klären ist, mit Ausweg. Das Unsicherste kommt beim Bauen zuerst.
5. **STOPP 1.** `stand.md`: "Nächster Schritt: Freigabe Stopp 1". Dem Nutzer in wenigen Sätzen vorlegen: was entsteht, was unsicher ist, wie lange die Messungen im Spiel laufen. Dann warten.

Nach dem Ja: Freigabe mit Datum als `**freigegeben**` eintragen, Phase auf "2 Bauen", committen, Skill `bauen`.
