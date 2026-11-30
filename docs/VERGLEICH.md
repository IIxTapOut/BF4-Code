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

## Stand

| Bereich | Unser Stand | Kaufcheat | Abstand | Nachweis |
|---|---|---|---|---|
| Läuft sofort | 0 % | 100 % | −100 | keiner |
| Funktionsumfang | 70 % | 96 % | −26 | keiner |
| Bedienung | 70 % | 90 % | −20 | keiner |
| Unauffälligkeit (entworfen) | 88 % | 62 % | +26 | Architektur |
| PB-Sicherheit | 96 % | 52 % | +44 | Architektur |
| Statistik-Sicherheit | 55 % | 58 % | −3 | keiner |
| Fahrzeug | 55 % | 88 % | −33 | keiner |
| Stabilität | 30 % | 92 % | −62 | keiner |
| Diagnose | 88 % | 45 % | +43 | Architektur |
| Support | 0 % | 96 % | −96 | keiner |
| Preis | 100 % | 0 % | +100 | Architektur |

Schnitt: **59 % gegen 71 %**. Der Kaufcheat-Schnitt liegt niedriger als
in der Vorrunde, weil hier zum ersten Mal durchgezählt und nicht geschätzt
wird. Die Zahlen des Kaufcheats sind unverändert.

## Einzelfeatures

| Feature | Unser Stand | Kaufcheat | Lücke |
|---|---|---|---|
| ESP Box, Distanz, HP | 70 % | 95 % | Priorisierung, Icons, Filter |
| Radar | 60 % | 90 % | Höhe, Range, Fahrzeuge |
| Winkel-Aim | 65 % | 94 % | Frame-Timing, Muzzle-Origin, Fahrzeug |
| Zielauswahl | 70 % | 90 % | Bedrohungslogik |
| Varianz | 65 % | 55 % | Vorteil bei uns |
| Feuer-Modi | 60 % | 90 % | Konvergenz-Gate |
| Panic, Restore | 80 % | 70 % | Vorteil bei uns |
| Spectator | 65 % | 70 % | Namen, Auto-Suspend fehlt |
| Welt-Gedächtnis | 40 % | 85 % | wird nicht gezeichnet |
| Ballistik | 60 % | 90 % | nur Soldatenwaffe |
| No-Recoil, No-Spread | 40 % | 85 % | Adressen geraten, Governor tot |
| Sichtprüfung | 30 % | 90 % | PhysicsWorld fehlt |
| Fahrzeug-Aimbot | 55 % | 88 % | CE-Offsets unbestätigt, kein Flug |
| Damage-Mod | 55 % | 80 % | Offsets unbestätigt, nie gelaufen |
| Profilsystem | 60 % | 92 % | drei feste Profile, kein Export |
| Menüführung | 65 % | 88 % | zweispaltig, aber starres Raster |
| Tastenbelegung | 70 % | 90 % | nur feste Listen, keine freie Wahl |
| Diagnose | 88 % | 45 % | Vorteil bei uns |

## Was sich mit den Offsets verschiebt

Fahrzeug, Stabilität, Trefferqualität und Sichtprüfung sind die vier
Blöcke, die nach Verifikation realistisch um 15–25 Punkte steigen.
Die eingebaute Unauffälligkeit wird erst dann wirksam.

## Was sich nie verschiebt

Support und Update-Tempo. Ohne Abo bleibt beides Handarbeit.

## Wo wir strukturell vorn liegen

- Kein Modul im fremden Prozess, kein Hook
- Panic mit vollständigem Restore auf allen Pfaden
- Varianz und Guard-Systeme in dieser Tiefe
- Diagnose im Klartext statt Fehlercodes, jetzt mit Offset-Prüflauf
- Offsets offen einsehbar und selbst prüfbar

## Regel für die Pflege

Nach jedem Schritt: Werte anpassen, Nachweis-Spalte setzen. Kein Wert
ohne Nachweis über 70. Wird ein `gebaut` zu `getestet`, darf der Wert
steigen — vorher nicht.
