# Vergleich mit einem sehr guten Kaufcheat

Maßstab für jede Runde. Wird nach jedem Ausbauschritt neu ausgefüllt.

## Methode

Bezugsgröße ist ein gutes, etabliertes Kaufcheat, nicht Perfektion.
Bewertet wird in Prozent je Bereich. Zusätzlich der Stand der
Nachweisbarkeit: entworfen, gebaut, getestet.

Aktueller Nachweisstand: **nichts kompiliert, nichts getestet.**
Alle Werte unten sind "kann laut Code", nicht "funktioniert".

## Stand

| Bereich | Unser Stand | Kaufcheat | Abstand | Nachweis |
|---|---|---|---|---|
| Läuft sofort | 0 % | 100 % | −100 | keiner |
| Funktionsumfang | 62 % | 96 % | −34 | keiner |
| Bedienung | 65 % | 90 % | −25 | keiner |
| Unauffälligkeit (entworfen) | 88 % | 62 % | +26 | keiner |
| PB-Sicherheit | 96 % | 52 % | +44 | keiner |
| Statistik-Sicherheit | 55 % | 58 % | −3 | keiner |
| Fahrzeug | 0 % | 88 % | −88 | keiner |
| Stabilität | 30 % | 92 % | −62 | keiner |
| Diagnose | 85 % | 45 % | +40 | keiner |
| Support | 0 % | 96 % | −96 | keiner |
| Preis | 100 % | 0 % | +100 | – |

Schnitt: **55 % gegen 84 %**.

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
| Fahrzeug-Aimbot | 0 % | 88 % | komplett offen |
| Damage-Mod | 0 % | 80 % | – |
| Profilsystem | 0 % | 92 % | – |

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
- Diagnose im Klartext statt Fehlercodes
- Offsets offen einsehbar und selbst prüfbar

## Regel für die Pflege

Nach jedem Schritt: Werte anpassen, Nachweis-Spalte setzen
(entworfen / gebaut / getestet). Kein Wert ohne Nachweis über 70 %.
