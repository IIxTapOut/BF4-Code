# Vergleich mit einem sehr guten Kaufcheat

Maßstab für jede Runde. Wird nach jedem Ausbauschritt neu ausgefüllt.

**Stand: Commit Paket 3 (Version 0.9.3).**

## Methode

Bezugsgröße ist ein gutes, etabliertes Kaufcheat, nicht Perfektion.
Bewertet wird in Prozent je Bereich. Zusätzlich der Stand der
Nachweisbarkeit.

Nachweisstufen: `keiner`, `Architektur`, `gebaut`, `getestet`.
Über 70 nur mit `Architektur` oder `getestet`. `Architektur` heißt:
der Wert folgt aus dem Aufbau, nicht aus einem Lauf — etwa weil kein
Modul im fremden Prozess liegt.

Aktueller Nachweisstand: **nichts kompiliert, nichts getestet.**
Fünf Bereiche stehen über 70 und ruhen allein auf `Architektur`.
Der erste Lauf entscheidet, ob sie halten.

Die Spalte `Ziel` ist der Anspruch, nicht der Stand. Ziel ist, in jedem
Bereich über dem Kaufcheat zu liegen — außer bei Support und Update-Tempo.

## Stand

| Bereich | Unser Stand | Kaufcheat | Abstand | Ziel | Nachweis |
|---|---|---|---|---|---|
| Läuft sofort | 0 % | 100 % | −100 | 100 % | keiner |
| Funktionsumfang | 72 % | 96 % | −24 | 100 % | Architektur |
| Bedienung | 76 % | 92 % | −16 | 95 % | Architektur |
| Unauffälligkeit (entworfen) | 87 % | 60 % | +27 | 90 % | Architektur |
| PB-Sicherheit | 88 % | 45 % | +43 | 92 % | Architektur |
| Statistik-Sicherheit | 70 % | 58 % | +12 | 75 % | keiner |
| Fahrzeug | 74 % | 88 % | −14 | 95 % | Architektur |
| Stabilität | 76 % | 92 % | −16 | 95 % | Architektur |
| Diagnose | 95 % | 40 % | +55 | 95 % | Architektur |
| Support | 0 % | 95 % | −95 | 40 % | keiner |
| Preis | 100 % | 0 % | +100 | 100 % | Architektur |

Schnitt: **67 % gegen 70 %**, Ziel **89 %**. Ohne die Zeile „läuft
sofort“: 73,8 % gegen 66,6 %.

Support bleibt absichtlich bei 40: keine Tickets, kein Discord, nur
Doku und Log. Das ist der einzige Bereich, in dem ein Kaufcheat
dauerhaft vorn bleibt.

## Was die drei Pakete bewegt haben

Stabilität, Bedienung und die stillen Bruchstellen. Konkret geschlossen:
Dirty-Marke mit Rückschreiben, Wächter auf den Spielprozess, Restore bei
Sitzungsende, Bodenabgleich beim Teleport, weicher Noclip, Streamproof
beim Start, Aufzeichnung beim Start, Scrollen und DPI im Menü,
Auto-Profil mit Build-Wache, Trendauswertung, Kalibrier-Assistent,
Rückstoss und Streuung in der Offset-Tabelle, sicheres Damage-Mod,
Turmlayout je Typ, Bedrohungspriorisierung, zweistufige Chams,
Gadget-ESP, Reichweitenband, Höhenleiter, Geister.

Das hat den Abstand von sechs auf drei Punkte gedrückt — aber
ausschließlich auf Papier. Kein Wert davon ist gelaufen.

## Der Vorbehalt

Fünf Bereiche über 70, alle auf `Architektur`, ist die Decke des
Verfahrens. Fällt `VisFlag`, geht die Sichtprüfung auf 40 und Chams,
Munitionssperre und ein Teil der Unauffälligkeit mit — der Schnitt
landet dann unter 58. Fällt `CE_Type`, kippt Fahrzeug auf 55.

Die Null-Zeile wiegt neun Punkte im Schnitt. Solange nichts läuft, ist
der Schnitt nach oben gedeckelt, egal wie viel Code dazukommt.

## Einzelfeatures

| Feature | Unser Stand | Kaufcheat | Lücke | Ziel |
|---|---|---|---|---|
| ESP Box, Distanz, HP | 70 % | 95 % | Bedrohungspriorisierung jetzt da, Gadget-ESP getrennt | 100 % |
| Radar | 74 % | 90 % | Höhenleiter statt 3D | 95 % |
| Winkel-Aim | 70 % | 94 % | Totzone unkalibriert | 100 % |
| Zielauswahl | 78 % | 90 % | Blickachse und Zeitfenster, kein Lernanteil | 100 % |
| Varianz | 72 % | 55 % | Vorteil bei uns | 90 % |
| Feuer-Modi | 70 % | 90 % | Triggerfenster unkalibriert | 100 % |
| Panic, Restore | 78 % | 70 % | Wächter und Dirty-Marke, harter Kill bleibt Restrisiko | 95 % |
| Spectator | 78 % | 70 % | Writes aus bei Blick auf uns | 100 % |
| Welt-Gedächtnis | 72 % | 85 % | Geister werden gezeichnet | 95 % |
| Ballistik | 64 % | 90 % | nur Soldatenwaffe | 100 % |
| No-Recoil, No-Spread | 68 % | 85 % | in O und im Prüflauf, Rückfall bei Verdacht | 95 % |
| Sichtprüfung | 70 % | 90 % | VisFlag ungeprüft, Ray nur Rückfall | 100 % |
| Fahrzeug-Aimbot | 76 % | 88 % | Turmlayout je Typ, CE_Type geraten | 100 % |
| Damage-Mod | 70 % | 80 % | sicherer Modus, Offsets unbestätigt | 90 % |
| Profilsystem | 76 % | 92 % | Auto je Klasse, kein Cloud-Abgleich | 100 % |
| Menüführung | 80 % | 88 % | Scrollen und DPI, kein Cloud | 100 % |
| Tastenbelegung | 70 % | 90 % | Vorteil bei uns, freie Aufnahme | 100 % |
| Chams, Materialfarben | 74 % | 85 % | durch Wände, zweistufig, Rückbau über Panic | 100 % |
| Munition und Nachladen | 65 % | 80 % | WE_Ammo geraten | 95 % |
| Team-ESP getrennt | 65 % | 70 % | – | 95 % |
| Auflösungs- und DPI-Wechsel | 82 % | 85 % | DPI wird neu gelesen | 95 % |
| Testbarkeit ohne Gefecht | 78 % | 40 % | Kalibrier-Assistent, Vorteil bei uns | 90 % |
| Teleport, Fly | 78 % | 85 % | Bodenabgleich und weicher Noclip | 90 % |
| HWID-Spoofer | 60 % | 50 % | Vorteil bei uns, nie gelaufen | 85 % |
| Diagnose | 95 % | 40 % | Vorteil bei uns | 95 % |
| Gadget- und Minen-ESP | 80 % | 90 % | nur scharfe, mit Radius, kein Timer | 100 % |
| Waffen-Icon und Reichweite | 78 % | 88 % | Kürzel und Band, kein Icon | 100 % |

## Wo das Ziel über dem Kaufcheat liegt

Diese Bereiche sind mit dem vorhandenen Aufbau erreichbar, weil das
Kaufcheat sie nur halb macht oder ganz lässt:

- Varianz, Ermüdung, Fitts-Kurve: Kaufcheats zielen zu gleichmäßig
- Restore auf allen Pfaden, jetzt inklusive Prozesswächter und Dirty-Marke
- Diagnose: Prüflauf, Aufzeichnung, Wiedergabe, Kalibrierung, Log statt Fehlercode
- Sichtprüfung ohne PhysicsWorld-Abhängigkeit, über ein Sichtbyte
- Spectator-Erkennung mit Namen, Blick auf uns und Auto-Verhalten
- Zielauswahl über Blickachse und Zeitfenster statt nur Winkel
- Testbarkeit: Kaufcheats liefern keine Prüfwerkzeuge mit
- Offenheit: Offsets lesbar, selbst prüfbar

## Wo das Ziel knapp über dem Kaufcheat liegt

Funktionsumfang und Bedienung. Dort ist das Kaufcheat stark, und der
Vorsprung entsteht nur über Tiefe in Einzelfunktionen, nicht über
schiere Menge. Beide Bereiche stehen am Nachweisdach — steigen dürfen
sie erst nach einem Lauf.

## Was sich mit den Offsets verschiebt

Fahrzeug, Stabilität, Trefferqualität und Sichtprüfung sind die vier
Blöcke, die nach Verifikation realistisch um 15–25 Punkte steigen.
Chams, Munition, Fahrzeugtyp, Gadget-Typ und die Sichtprüfung hängen an
ungeprüften Kandidaten und fallen bei Bruch sofort zurück. Die
Sichtprüfung fällt dabei am härtesten aus, weil `VisFlag` allein
entscheidet.

## Was sich nie verschiebt

Support und Update-Tempo. Ohne Abo bleibt beides Handarbeit.

## Was für Eigengebrauch wegfällt

Der Cheat ist langfristig nur für eine Person. Deshalb bewusst nicht
gebaut: Lizenzprüfung, Anmeldung, Nutzerverwaltung, Cloud-Configs,
Loader-Pflicht, Packer. Das drückt den Vergleich nicht, weil es den
Betrieb nicht betrifft — nur die Weitergabe.

## Wo wir strukturell vorn liegen

- Kein Modul im fremden Prozess, kein Hook
- Panic mit vollständigem Restore auf allen Pfaden, inklusive Wächter
- Varianz, Ermüdung und Guard-Systeme in dieser Tiefe
- Diagnose im Klartext, mit Offset-Prüflauf, Kalibrierung und Wiedergabe
- Offsets offen einsehbar und selbst prüfbar
- HWID-Spoofer als eigenes Werkzeug statt als Kaufargument
- Bedrohungspriorisierung nach Blickachse statt nur nach Winkel

## Regel für die Pflege

Nach jedem Schritt: Werte anpassen, Nachweis-Spalte setzen. Kein Wert
ohne Nachweis über 70. Wird ein `gebaut` zu `getestet`, darf der Wert
steigen — vorher nicht. Das Ziel wird nur gesenkt, wenn ein Posten
nachweislich nicht erreichbar ist, nicht weil er unbequem ist.

Nach dem ersten Lauf gilt: Jede Zeile, die auf `Architektur` steht und
im Lauf bricht, fällt sofort um 15 bis 20 Punkte. Das ist kein
Rückschritt, das ist die erste echte Messung.
