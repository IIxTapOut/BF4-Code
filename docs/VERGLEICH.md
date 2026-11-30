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
Alle Werte unten sind "kann laut Code", nicht "funktioniert".

Die Spalte `Ziel` ist der Anspruch, nicht der Stand. Ziel ist, in jedem
Bereich über dem Kaufcheat zu liegen — außer bei Support und Update-Tempo.

## Stand

| Bereich | Unser Stand | Kaufcheat | Abstand | Ziel | Nachweis |
|---|---|---|---|---|---|
| Läuft sofort | 0 % | 100 % | −100 | 100 % | keiner |
| Funktionsumfang | 62 % | 96 % | −34 | 100 % | keiner |
| Bedienung | 60 % | 92 % | −32 | 95 % | keiner |
| Unauffälligkeit (entworfen) | 88 % | 60 % | +28 | 90 % | Architektur |
| PB-Sicherheit | 92 % | 45 % | +47 | 92 % | Architektur |
| Statistik-Sicherheit | 55 % | 58 % | −3 | 75 % | keiner |
| Fahrzeug | 45 % | 88 % | −43 | 95 % | keiner |
| Stabilität | 25 % | 92 % | −67 | 95 % | keiner |
| Diagnose | 88 % | 40 % | +48 | 95 % | Architektur |
| Support | 0 % | 95 % | −95 | 40 % | keiner |
| Preis | 100 % | 0 % | +100 | 100 % | Architektur |

Schnitt: **57 % gegen 70 %**, Ziel **87 %**.

Support bleibt absichtlich bei 40: keine Tickets, kein Discord, nur
Doku und Log. Das ist der einzige Bereich, in dem ein Kaufcheat
dauerhaft vorn bleibt.

## Einzelfeatures

| Feature | Unser Stand | Kaufcheat | Lücke | Ziel |
|---|---|---|---|---|
| ESP Box, Distanz, HP | 55 % | 95 % | keine Namen, kein Skelett, keine Stile | 100 % |
| Radar | 45 % | 90 % | keine Höhe, keine Reichweite, keine Fahrzeuge | 95 % |
| Winkel-Aim | 60 % | 94 % | Frame-Timing, Muzzle-Origin, kein Triggerbot | 100 % |
| Zielauswahl | 65 % | 90 % | keine Bedrohungslogik | 100 % |
| Varianz | 65 % | 55 % | Vorteil bei uns | 90 % |
| Feuer-Modi | 45 % | 90 % | kein Triggerbot, kein Fire-Delay | 100 % |
| Panic, Restore | 80 % | 70 % | greift nicht bei Absturz | 95 % |
| Spectator | 60 % | 70 % | keine Namen, kein Auto-Suspend | 100 % |
| Welt-Gedächtnis | 35 % | 85 % | wird nicht gezeichnet | 95 % |
| Ballistik | 55 % | 90 % | nur Soldatenwaffe | 100 % |
| No-Recoil, No-Spread | 40 % | 85 % | Adressen inline, kein Klassenprofil | 95 % |
| Sichtprüfung | 25 % | 90 % | PhysicsWorld fehlt | 100 % |
| Fahrzeug-Aimbot | 45 % | 88 % | kein Flug, kein Heli, kein Boot | 100 % |
| Damage-Mod | 50 % | 80 % | Offsets unbestätigt | 90 % |
| Profilsystem | 55 % | 92 % | kein Export, keine Cloud | 100 % |
| Menüführung | 55 % | 88 % | starres Raster, keine Suche | 100 % |
| Tastenbelegung | 65 % | 90 % | nur feste Listen | 100 % |
| Chams, Materialfarben | 0 % | 85 % | fehlt komplett | 100 % |
| Munition und Nachladen | 0 % | 80 % | feuert auf leere Kammer | 95 % |
| Team-ESP getrennt | 0 % | 70 % | Teammitglieder werden gefiltert | 95 % |
| Auflösungs- und DPI-Wechsel | 0 % | 85 % | bricht Overlay und W2S | 95 % |
| Testbarkeit ohne Gefecht | 10 % | 40 % | nur zehn Rechenprüfungen | 90 % |
| Diagnose | 88 % | 40 % | Vorteil bei uns | 95 % |

## Wo das Ziel über dem Kaufcheat liegt

Diese Bereiche sind mit dem vorhandenen Aufbau erreichbar, weil das
Kaufcheat sie nur halb macht oder ganz lässt:

- Varianz und Aussetzer: Kaufcheats zielen zu gleichmäßig
- Restore auf allen Pfaden, inklusive Absturz
- Diagnose: Prüflauf und Log statt Fehlercode
- Sichtprüfung ohne PhysicsWorld-Abhängigkeit
- Spectator-Erkennung mit Namen und Auto-Suspend
- Testbarkeit: Kaufcheats liefern keine Prüfwerkzeuge mit
- Offenheit: Offsets lesbar, selbst prüfbar

## Wo das Ziel knapp über dem Kaufcheat liegt

Funktionsumfang und Bedienung. Dort ist das Kaufcheat stark, und der
Vorsprung entsteht nur über Tiefe in Einzelfunktionen, nicht über
schiere Menge.

## Was sich mit den Offsets verschiebt

Fahrzeug, Stabilität, Trefferqualität und Sichtprüfung sind die vier
Blöcke, die nach Verifikation realistisch um 15–25 Punkte steigen.
Die eingebaute Unauffälligkeit wird erst dann wirksam.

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
- Varianz und Guard-Systeme in dieser Tiefe
- Diagnose im Klartext statt Fehlercodes, jetzt mit Offset-Prüflauf
- Offsets offen einsehbar und selbst prüfbar

## Regel für die Pflege

Nach jedem Schritt: Werte anpassen, Nachweis-Spalte setzen. Kein Wert
ohne Nachweis über 70. Wird ein `gebaut` zu `getestet`, darf der Wert
steigen — vorher nicht. Das Ziel wird nur gesenkt, wenn ein Posten
nachweislich nicht erreichbar ist, nicht weil er unbequem ist.
