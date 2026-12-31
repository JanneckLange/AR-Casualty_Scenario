---
name: erkenntnis
description: Hält einen Fehler, eine Anmerkung oder eine neue Vorgabe so fest, dass sie künftig von selbst beachtet wird. Immer verwenden, wenn der Nutzer etwas bemängelt oder eine Regel nennt ("ab jetzt", "immer", "nie"), wenn ein Fehler zum zweiten Mal auftritt, eine Ursache nach längerer Suche gefunden ist oder ein Werkzeug sich unerwartet verhält.
---

# Erkenntnis festhalten

1. **Beheben** und an allen gleichartigen Stellen nachsehen, nicht nur an der gezeigten.
2. **Nachsehen**, ob es in `wissen/fehlerkatalog.md` steht. Ja und trotzdem passiert: Das bisherige Mittel reicht nicht, eine Stufe stärker machen.
3. **Stärkstes sinnvolles Mittel:**
   - *Werkzeug:* aus Dateien oder Log erkennbar -> Prüfung in `werkzeug/` UND eine Gegenprobe in `werkzeug/test/`, die den eingebauten Fehler findet.
   - *Sperre:* gefährlicher Befehl -> `.claude/hooks/waechter.mjs` mit Gegenprobe, oder `deny`/`ask` in `.claude/settings.json`. Nie eine Sperre lockern oder Erlaubnisse eintragen, das macht der Nutzer.
   - *Checkliste:* nur im Spiel zu sehen -> Skill `testen` oder die Messliste des Schritts.
   - *Regel:* beim Schreiben zu beachten -> `.claude/rules/`.
   - *Notiz:* alles andere.
4. **Eintragen:** eine Zeile im Fehlerkatalog, nächste freie `V`-Nummer. Keine Erzählung, keine Doppelung in `CLAUDE.md`.
5. Betrifft es, was die Mod kann: `plan/mod-plan.md` ändern, mit Datum und Wortlaut des Nutzers.
6. Dem Nutzer in einem Satz sagen, wie es künftig verhindert wird.

Hat ein Werkzeug eine Regel ersetzt, die Regel kürzen oder streichen.
