# Vergleich mit einem sehr guten Kaufcheat

Maßstab für jede Runde. Wird nach jedem Ausbauschritt neu ausgefüllt.

## Methode

Bezugsgröße ist ein gutes, etabliertes Kaufcheat, nicht Perfektion.
Bewertet wird in Prozent je Bereich. Zusätzlich der Stand der
Nachweisbarkeit.

Nachweisstufen: `keiner`, `Architektur`, `gebaut`, `getestet`.
Über 70 nur mit `Architektur` oder `getestet`. `Architektur` heißt:
der Wert folgt aus dem Aufbau, nicht aus einem Lauf — etwa weil kein
Modul im fremden Prozess liegt.

Aktueller Nachweisstand: **nichts kompiliert, nichts getestet.**
Der Funktionsblock ist bis auf acht Posten geschlossen, aber alles
ist weiter "kann laut Code", nicht "funktioniert".

Die Spalte `Ziel` ist der Anspruch, nicht der Stand. Ziel ist, in jedem
Bereich über dem Kaufcheat zu liegen — außer bei Support und Update-Tempo.

## Stand

| Bereich | Unser Stand | Kaufcheat | Abstand | Ziel | Nachweis |
|---|---|---|---|---|---|
| Läuft sofort | 0 % | 100 % | −100 | 100 % | keiner |
| Funktionsumfang | 70 % | 96 % | −26 | 100 % | keiner |
| Bedienung | 66 % | 92 % | −26 | 95 % | keiner |
| Unauffälligkeit (entworfen) | 88 % | 60 % | +28 | 90 % | Architektur |
| PB-Sicherheit | 92 % | 45 % | +47 | 92 % | Architektur |
| Statistik-Sicherheit | 68 % | 58 % | +10 | 75 % | keiner |
| Fahrzeug | 68 % | 88 % | −20 | 95 % | keiner |
| Stabilität | 65 % | 92 % | −27 | 95 % | keiner |
| Diagnose | 92 % | 40 % | +52 | 95 % | Architektur |
| Support | 0 % | 95 % | −95 | 40 % | keiner |
| Preis | 100 % | 0 % | +100 | 100 % | Architektur |

Schnitt: **64 % gegen 70 %**, Ziel **89 %**.

Support bleibt absichtlich bei 40: keine Tickets, kein Discord, nur
Doku und Log. Das ist der einzige Bereich, in dem ein Kaufcheat
dauerhaft vorn bleibt.

Der Abstand liegt bei sechs Punkten und fast vollständig in "läuft
sofort" und Stabilität. Funktionsumfang und Bedienung sind aufgeholt,
aber unbewiesen — und die Bedienung hat mit der Menüsignatur einen
Bau-Blocker, der vor dem ersten Lauf niemandem aufgefallen ist.

## Einzelfeatures

| Feature | Unser Stand | Kaufcheat | Lücke | Ziel |
|---|---|---|---|---|
| ESP Box, Distanz, HP | 70 % | 95 % | Gadget-ESP, Bedrohungspriorisierung | 100 % |
| Radar | 70 % | 90 % | nur 2D | 95 % |
| Winkel-Aim | 68 % | 94 % | Overshoot-Tuning ungetestet | 100 % |
| Zielauswahl | 62 % | 90 % | keine Bedrohungslogik | 100 % |
| Varianz | 70 % | 55 % | Vorteil bei uns | 90 % |
| Feuer-Modi | 70 % | 90 % | Triggerfenster unkalibriert | 100 % |
| Panic, Restore | 68 % | 70 % | greift nicht bei hartem Kill | 95 % |
| Spectator | 62 % | 70 % | Auto greift nur auf Trigger und Sichtprüfung | 100 % |
| Welt-Gedächtnis | 40 % | 85 % | wird nicht gezeichnet | 95 % |
| Ballistik | 62 % | 90 % | nur Soldatenwaffe, Raketenvorhalt roh | 100 % |
| No-Recoil, No-Spread | 50 % | 85 % | Adressen inline, Klassenprofile unkalibriert | 95 % |
| Sichtprüfung | 65 % | 90 % | Signatur geraten | 100 % |
| Fahrzeug-Aimbot | 65 % | 88 % | CE_Type geraten, Turm je Typ fehlt | 100 % |
| Damage-Mod | 55 % | 80 % | Offsets unbestätigt | 90 % |
| Profilsystem | 68 % | 92 % | kein Cloud-Abgleich | 100 % |
| Menüführung | 62 % | 88 % | Fly-Zeile falsche Gruppe, Add-Signatur bricht den Bau | 100 % |
| Tastenbelegung | 70 % | 90 % | Vorteil bei uns, freie Aufnahme | 100 % |
| Chams, Materialfarben | 55 % | 85 % | nur Tönung, kein Durchscheinen | 100 % |
| Munition und Nachladen | 65 % | 80 % | WE_Ammo geraten | 95 % |
| Team-ESP getrennt | 65 % | 70 % | – | 95 % |
| Auflösungs- und DPI-Wechsel | 60 % | 85 % | DPI im Prozess nicht neu gelesen | 95 % |
| Testbarkeit ohne Gefecht | 70 % | 40 % | Vorteil bei uns | 90 % |
| Teleport, Fly | 60 % | 85 % | rot, nie gelaufen | 90 % |
| HWID-Spoofer | 60 % | 50 % | Vorteil bei uns, nie gelaufen | 85 % |
| Diagnose | 92 % | 40 % | Vorteil bei uns | 95 % |

## Wo das Ziel über dem Kaufcheat liegt

Diese Bereiche sind mit dem vorhandenen Aufbau erreichbar, weil das
Kaufcheat sie nur halb macht oder ganz lässt:

- Varianz, Ermüdung, Fitts-Kurve: Kaufcheats zielen zu gleichmäßig
- Restore auf allen Pfaden, inklusive Absturzfilter
- Diagnose: Prüflauf, Aufzeichnung, Wiedergabe, Log statt Fehlercode
- Sichtprüfung ohne PhysicsWorld-Abhängigkeit
- Spectator-Erkennung mit Namen und Auto-Suspend
- Testbarkeit: Kaufcheats liefern keine Prüfwerkzeuge mit
- Offenheit: Offsets lesbar, selbst prüfbar

## Wo das Ziel knapp über dem Kaufcheat liegt

Funktionsumfang und Bedienung. Dort ist das Kaufcheat stark, und der
Vorsprung entsteht nur über Tiefe in Einzelfunktionen, nicht über
schiere Menge. Beide Bereiche stehen bei uns am Nachweisdach — steigen
dürfen sie erst nach einem Lauf.

## Was sich mit den Offsets verschiebt

Fahrzeug, Stabilität, Trefferqualität und Sichtprüfung sind die vier
Blöcke, die nach Verifikation realistisch um 15–25 Punkte steigen.
Chams, Munition und Fahrzeugtyp hängen an vier neuen, ungeprüften
Kandidaten und fallen bei Bruch sofort zurück.

## Was sich nie verschiebt

Support und Update-Tempo. Ohne Abo bleibt beides Handarbeit.

## Was für Eigengebrauch wegfällt

Der Cheat ist langfristig nur für eine Person. Deshalb bewusst nicht
gebaut: Lizenzprüfung, Anmeldung, Nutzerverwaltung, Cloud-Configs,
Loader-Pflicht, Packer. Das drückt den Vergleich nicht, weil es den
Betrieb nicht betrifft — nur die Weitergabe.

## Wo wir strukturell vorn liegen

- Kein Modul im fremden Prozess, kein Hook
- Panic mit vollständigem Restore auf allen Pfaden
- Varianz, Ermüdung und Guard-Systeme in dieser Tiefe
- Diagnose im Klartext statt Fehlercodes, mit Offset-Prüflauf und Wiedergabe
- Offsets offen einsehbar und selbst prüfbar
- HWID-Spoofer als eigenes Werkzeug statt als Kaufargument

## Regel für die Pflege

Nach jedem Schritt: Werte anpassen, Nachweis-Spalte setzen. Kein Wert
ohne Nachweis über 70. Wird ein `gebaut` zu `getestet`, darf der Wert
steigen — vorher nicht. Das Ziel wird nur gesenkt, wenn ein Posten
nachweislich nicht erreichbar ist, nicht weil er unbequem ist.
