# Funktionsumfang

Stand: Block 7. Nichts kompiliert, nichts getestet.
Legende: ENTWURF / GEBAUT / GETESTET / TOT

`GEBAUT` = Code vollständig im Repo, nie kompiliert, nie gelaufen.
Prozentwerte über 70 nur bei `GETESTET`.

## Zielbild

In jedem Funktionsbereich über ein gutes Kaufcheat hinaus. Ausgenommen
bleiben nur Support und Update-Tempo, die ein Einzelner nicht schlägt.
Preis ist bereits entschieden.

Der Weg dahin geht über Tiefe statt Breite: nicht jede Funktion
mitnehmen, sondern die, die ein Kaufcheat nur halb macht, richtig
machen — und die Unauffälligkeit dabei nicht verlieren. Jeder Posten
in „Fehlend“ trägt deshalb Aufwand und Ban-Risiko.

Aufwand: S = wenige Zeilen, M = eigener Block, L = eigenes Teilsystem.
Risiko: grün = kaum messbar, gelb = im Spectate sichtbar, rot = klar
auffällig.

## Lesend

| Feature | Status | Umfang | Grenze |
|---|---|---|---|
| ESP Box, Distanz, HP-Balken | GEBAUT | max. 24 Ziele, Distanzfilter | keine Priorisierung |
| Teamfilter | GEBAUT | ein/aus | – |
| Spawnschutz-Filter | GEBAUT | Offset geraten | filtert evtl. nichts |
| Welt-ESP Fahrzeuge | GEBAUT | Kasten um Fahrzeugkörper | kein Typ, keine HP |
| Radar | GEBAUT | 90 px, fest 80 m, dreht mit Blick | keine Höhe |
| Self-Info | GEBAUT | Aim-Modus, FOV, Smooth, HS-Rate, Spec-Zähler, VEH, Buildwarnung | kein KPM |
| Welt-Gedächtnis | TEIL | speichert Position und Verfall 8 s | nur für Fahrzeug-Vorhalt genutzt |
| Spectator-Erkennung | GEBAUT | Zähler über Soldat-Null und Team 0 | keine Namen |
| Sichtprüfung | GEBAUT | Remote-Stub, Raycast | Funktionssignatur geraten |
| Ballistik Vorhalt | GEBAUT | iterativ, 4 Stufen, Cache | nur Soldatenwaffe |
| Waffenklassifizierung | GEBAUT | über Mündungsgeschwindigkeit | – |
| Buildwache | GEBAUT | PE-Zeitstempel gegen Marke | keine Versionsnummer |

## Schreibend

| Feature | Status | Umfang | Grenze |
|---|---|---|---|
| Winkel-Aim | GEBAUT | Blend, Slew 900°/s, Jitter | – |
| Maus-Aim | GEBAUT | Fallback | nie automatisch aktiv |
| Fahrzeug-Aim | GEBAUT | Turm-Slew, Vorhalt, Fall, Plausibilität | CE-Offsets geraten |
| No-Recoil | GEBAUT | zwei Floats, Faktor 0.25 | Adressen inline, Prüflauf deckt sie nicht ab |
| No-Spread | GEBAUT | drei Floats, Faktor 0.55 | Adressen inline, Prüflauf deckt sie nicht ab |
| Damage-Mod | GEBAUT | Min- und Maxschaden, Faktor 1.0–4.0 | Offsets geraten |
| Quickscope | GEBAUT | Zoom auf Anschlag bei Rechtsklick | nur unter 300 m/s |
| Restore | GEBAUT | bei Wechsel, Panic, atexit, Ctrl-C | – |

## Steuerung

| Feature | Status | Umfang |
|---|---|---|
| Zielauswahl | GEBAUT | Scoring, Hysterese 0.65, Switch 200 ms, Post-Kill 300 ms |
| Varianz | GEBAUT | FOV/Smooth-Streuung, Body-Bias, 3–7 % Aussetzer, im Zielpfad wirksam |
| Feuer-Modi | GEBAUT | manuell, Tap, Auto mit Burst |
| Panic | GEBAUT | Raste, Restore, Overlay-Aus |
| Warmup | GEBAUT | Kopfanteil auf 34 % gedeckelt, 10 min |
| Governor | GEBAUT | koppelt Faktoren an HS-Rate |
| Profilsystem | GEBAUT | drei Dateien, Umschalten mit Laden |
| Druckstufen | GEBAUT | Sicher / Ausgewogen / Massiv als Bündel |
| Menü zweispaltig | GEBAUT | 22 Zeilen je Spalte, 540×470, Zeile 43 von 44 belegt |
| Tastenbelegung | GEBAUT | sechs Aim-, fünf Panic-, fünf Menütasten, in Profildatei gespeichert |

## Werkzeuge

| Werkzeug | Status | Zweck |
|---|---|---|
| --selftest | GEBAUT | Rechenprüfung, 10 Tests |
| --check | GEBAUT | Attach, Pattern, Raycast, Build |
| --collect | GEBAUT | Dump aller Knoten mit Kandidatenklassifizierung |
| --probe | GEBAUT | prüft jeden Offset gegen Plausibilitätsbereich, schreibt bf_probe.txt |
| Prüflauf im Menü | GEBAUT | gleicher Lauf aus dem Menü, Zeile 37 |
| Dump im Menü | GEBAUT | Einzelabzug des lokalen Soldaten |
| Selbsttest im Menü | GEBAUT | schreibt bf_test.txt |
| Build markieren | GEBAUT | setzt die Referenz für die Buildwache |
| Log mit Rotation | GEBAUT | 256 KB, eine Sicherung |

## Fehlend

Alles hier ist ENTWURF. Reihenfolge in der Roadmap, nicht in den Tabellen.

### ESP

| Feature | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| Namen über Box | Ziel sofort einordenbar, Squad-Erkennung | S | grün |
| Skelett | Trefferlage lesbar, auch hinter Deckung | M | grün |
| Boxstile: Ecken, gefüllt, Umriss | lesbar auf jeder Karte | S | grün |
| Farbe nach Klasse und HP-Zustand | Priorität auf einen Blick | S | grün |
| HP als Zahl neben dem Balken | Resttreffer abschätzbar | S | grün |
| Waffen-Icon in der Box | Reichweite und Gefahr einschätzbar | M | grün |
| Distanz-Skalierung der Box bei Zoom | Box bleibt lesbar im Zielfernrohr | S | grün |
| Off-Screen-Pfeile | Richtung bei 360°-Bewegung | M | grün |
| Gadget- und Minen-ESP | Claymore, C4, Spawnbake vorher sehen | M | gelb |
| Priorisierung nach Bedrohung | nächster echter Gegner zuerst | M | grün |

### Radar

| Feature | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| Höhe als Auf/Ab-Marke | Stockwerk unterscheidbar | S | grün |
| Reichweite einstellbar | Karte statt Übersicht | S | grün |
| Zoomstufe | Nahbereich feiner | S | grün |
| Fahrzeuge und Flugzeuge getrennt | Luftlage sichtbar | S | gelb |
| Ringe und Sektorlinien | Entfernung ablesbar | S | grün |

### Aimbot

| Feature | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| Triggerbot mit einstellbarem Delay | Schuss im richtigen Moment, ohne Dauerfeuer | M | gelb |
| Knochenauswahl als Liste | Hals, Becken, Bein statt festem Schema | S | grün |
| Bedrohungslogik in der Zielwahl | zuerst der, der zurückfeuert | M | grün |
| Frame-Timing statt 2-ms-Schleife | glattere Bewegung bei 144 Hz | M | grün |
| Fitts-Kurve: Overshoot, Micro-Correction | menschliche Annäherung statt linearem Blend | L | grün |
| Ermüdung über Sitzungsdauer | Fehlerquote steigt wie beim Menschen | S | grün |
| Recoil-Kompensation als Winkelkorrektur | Dauerfeuer bleibt im Ziel | M | gelb |
| Vorhalt für Raketen und Granaten | Fahrzeug- und Werfertreffer | M | gelb |

### Fahrzeug

| Feature | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| Flugzeug- und Heli-Aimbot | Luftkampf, der größte Einzelposten | L | gelb |
| Vorhalt für ungelenkte Raketen | Panzer und Boote treffen | M | gelb |
| Fahrzeug-ESP mit Typ und HP | vor dem Aufsitzen wissen, was kommt | S | gelb |

### Welt und Bewegung

| Feature | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| Teleport zum Wegpunkt | Wege sparen, auffällig | M | rot |
| Fly-Hack mit einstellbarer Geschwindigkeit | Höhenvorteil, sehr auffällig | L | rot |
| Gadget-Platzierung ohne Animation | schneller Aufbau | M | gelb |

### Bedienung

| Feature | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| Menü mit Suche und Gruppen | 43 Zeilen werden wieder findbar | M | grün |
| Freie Tastenbelegung per Abfrage | jede Taste, nicht nur Listen | M | grün |
| Config-Export und -Import als Text | Teilen und Sichern | S | grün |
| Presets pro Waffengattung | Umschalten statt Einstellen | M | grün |
| Overlay-Anpassung: Position, Größe, Schrift | Lesbarkeit auf jedem Monitor | M | grün |

### Meta

| Feature | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| HWID-Spoofer als eigenes Werkzeug | nach HWID-Ban wieder spielbar | M | grün |
| Packer und Signaturwechsel | sinkende Signaturerkennung | M | gelb |
| Loader mit Versionsprüfung | passt zur Buildwache | M | grün |
| Spectator-Namen und Auto-Suspend | man sieht, wer zuschaut | M | grün |
| KPM und Trefferquote in der Self-Info | eigene Leistung messbar | S | grün |
| Sitzungsbericht als Datei | Vergleich zwischen Runden | S | grün |

## Allgemeine Hinweise

- Immer Borderless Windowed, nie Fullscreen.
- Cheat nach dem Spiel starten, nie vorher.
- Bei aktiven Admins: Warmup abwarten, HS-Rate beobachten, Panic bereithalten.
- Nie zwei Auffälligkeiten gleichzeitig: kein Rage, während Damage-Mod an ist.
- Nach jedem Patch: --check. Rot heißt Offsets veraltet, nicht "kaputt".
- Nach jedem Patch: Build markieren, sonst warnt die Wache dauerhaft.
- Ein Absturz mit aktiven Writes hinterlässt veränderte Werte bis zum Respawn.
- Bei jedem roten Posten aus „Fehlend“: erst grün, dann gelb, rot zuletzt.

## Handlungsanweisungen

**Spectator erscheint:** Panic drücken, zwei Minuten ohne alles spielen, dann
nur ESP zurückholen. Nicht sofort wieder Aimbot.

**Verdacht im Chat:** sofort Panic, ruhig antworten, nicht prahlen.

**Kick durch PunkBuster:** Panic, Log prüfen, Spiel neu starten, --check.

**Aimbot zielt daneben:** erst --selftest, dann --check, dann prüfen ob
Offsets. Bei Winkel-Pfad: auf Maus umschalten und testen.

**Alles rot im Verifier:** Pattern gebrochen. Neuen Dump erzeugen, nicht
weiter mit alten Werten arbeiten.

**Turm zielt rückwärts:** CE_Ang-Layout weicht ab. Fahrzeug-Aim aus, Dump
mit Fahrzeug ziehen.

**Prüflauf meldet Verdacht:** Zeile aus bf_probe.txt gegen bf_dump.txt
halten. Passt der Ist-Wert nicht zum Prüfbereich, Offset in OFFSETS.md
auf TOT setzen, nicht weiter benutzen.

## Roadmap

Reihenfolge nach bestätigten Entscheidungen: erst lauffähig, dann
unauffällig stark, dann bequem.

1. Erster Build, dann --selftest, --check, --collect
2. Prüflauf im Gefecht, Schwellen der Prüfbereiche kalibrieren
3. Offsets gegen Dump verifizieren, OFFSETS.md führen
4. Recoil- und Spread-Adressen in O aufnehmen, damit der Prüflauf sie sieht
5. ESP-Grünposten: Namen, Boxstile, Farbe, HP-Zahl, Skalierung
6. Radar-Grünposten: Reichweite, Zoom, Höhe, Ringe
7. Menü mit Suche und Gruppen, freie Tastenbelegung, Config-Export
8. Knochenauswahl, Bedrohungslogik, Frame-Timing, Fitts-Kurve
9. Triggerbot, dann Recoil-Kompensation
10. Fahrzeug-ESP, Raketenvorhalt, Flugzeug- und Heli-Aimbot
11. LOS nach Signaturbestätigung aktivieren
12. Meta: Spectator-Namen, KPM, Sitzungsbericht, HWID-Spoofer, Loader
13. Rotposten zuletzt: Teleport, Fly-Hack

Nicht geplant: Audio, Power-Positionen, Counter-Matrix, Vehicle-Timer,
Stationen, Anti-Aim, Ping-Proxy.

## Offene Fehler

1. Nichts kompiliert, erster Build steht aus
2. Alle Offsets unbestätigt
3. Raycast-Signatur geraten, LOS unverifiziert
4. CE_Ang und CE_HP unverifiziert
5. WE_DmgMin, WE_DmgMax, WE_Zoom geraten
6. Recoil (0x2B0/0x2B4) und Spread (0x2C0–0x2C8) stehen als Zahlen im Code, nicht in O, und werden vom Prüflauf nicht geprüft
7. Prüflauf ist nie gelaufen, die Plausibilitätsbereiche sind geschätzt und können zu viele oder zu wenige Verdachtsfälle melden
8. Tastenbelegung nur aus festen Listen, keine freie Belegung
9. Menü hat 43 von 44 Plätzen belegt, eine neue Zeile sprengt die zweite Spalte
10. Buildmarke ist ein Zeitstempel, keine Versionsnummer
11. radarRange steckt in der Config, hat aber keine Menüzeile und ist nur im Code erreichbar

## Risiko-Kurzfassung

PunkBuster prüft keine Heap-Integrität. Reale Gegner sind FairFight, BF4DB
mit Banliste, AdKats-HSK-Checker ab 50 % HS/K, und Admins im Spectate.
Deshalb: HS-Rate unter 45 halten, nie 0 % Recoil, nie 0 % Spread.
Teleport und Fly sind die zwei Funktionen, die auch ein Laie im Spectate
sofort erkennt — sie kommen zuletzt.
