# Funktionsumfang

Stand: Bündel F, Commit 89bbe49. Nichts kompiliert, nichts getestet.
Legende: ENTWURF / GEBAUT / GETESTET / TOT

`GEBAUT` = Code vollständig im Repo, nie kompiliert, nie gelaufen.
Prozentwerte über 70 nur bei `GETESTET`.

## Zielbild

Langfristig ein Cheat für den Eigengebrauch, der in jedem
Funktionsbereich über einem guten Kaufcheat liegt. Keine Verteilung,
deshalb keine Lizenz, keine Anmeldung, kein Loader-Zwang.

Ausgenommen bleiben nur Support und Update-Tempo, die ein Einzelner
nicht schlägt. Preis ist bereits entschieden.

Der Weg dahin geht über Tiefe statt Breite: nicht jede Funktion
mitnehmen, sondern die, die ein Kaufcheat nur halb macht, richtig
machen — und die Unauffälligkeit dabei nicht verlieren. Jeder Posten
trägt deshalb Aufwand und Ban-Risiko.

Aufwand: S = wenige Zeilen, M = eigener Block, L = eigenes Teilsystem.
Risiko: grün = kaum messbar, gelb = im Spectate sichtbar, rot = klar
auffällig.

Der Funktionsblock ist damit bis auf acht Posten geschlossen. Was
jetzt fehlt, ist kein Feature mehr, sondern der Nachweis: kein Build,
kein Lauf, kein bestätigter Offset.

## Lesend

| Feature | Status | Umfang | Grenze |
|---|---|---|---|
| ESP Box, Distanz, HP-Balken | GEBAUT | max. 24 Ziele, Distanzfilter | keine Bedrohungspriorisierung |
| Teamfilter | GEBAUT | ein/aus | – |
| Team-ESP in eigener Farbe | GEBAUT | eigene Farbe statt Ausblenden | – |
| Spawnschutz-Filter | GEBAUT | Offset CP_Spawn geraten | filtert evtl. nichts |
| Namen über Box | GEBAUT | CP_Name, Distanz 250 m | Schriftüberlappung bei Pulks |
| Skelett | GEBAUT | 9 Knochen, Bones-Offset | Gliedmaßen bei Fahrzeugen falsch |
| Boxstile | GEBAUT | Kasten, Ecken, gefüllt | – |
| Farbe nach Klasse und HP-Zustand | GEBAUT | ClassColor über Team und HP | – |
| HP als Zahl | GEBAUT | neben dem Balken | – |
| Box-Skalierung bei Zoom | GEBAUT | gegen FOV gerechnet | – |
| Off-Screen-Pfeile | GEBAUT | Randpfeil, 24 Ziele | kein Höhenbezug |
| Waffe zeigen | GEBAUT | Klassenname aus Mündungsgeschwindigkeit | kein Icon |
| Welt-ESP Fahrzeuge | GEBAUT | Kasten, Typ, HP | Typ geraten, CE_Type |
| Radar | GEBAUT | 90 px, dreht mit Blick | nur 2D, keine Höhenmarke |
| Radar-Reichweite | GEBAUT | 20–150 m | – |
| Radar-Zoom | GEBAUT | 1–4 | – |
| Radar-Höhe | GEBAUT | Auf/Ab-Marke | – |
| Radar-Ringe und Sektorlinien | GEBAUT | 3 Ringe | – |
| Radar-Luft getrennt | GEBAUT | eigene Farbe für Luft und Boot | – |
| Self-Info | GEBAUT | Aim-Modus, FOV, Smooth, HS-Rate, KPM, Spec-Zähler, VEH, Buildwarnung | – |
| Welt-Gedächtnis | TEIL | speichert Position und Verfall 8 s | nur für Fahrzeug-Vorhalt genutzt |
| Spectator-Erkennung | GEBAUT | Zähler und Namen über Team 0 | Namen nur bei lesbarem Zeiger |
| Sichtprüfung | GEBAUT | Raycast, Toleranzanzeige, Fehlerschalter | Funktionssignatur geraten |
| Ballistik Vorhalt | GEBAUT | iterativ, 4 Stufen, Cache | nur Soldatenwaffe |
| Waffenklassifizierung | GEBAUT | über Mündungsgeschwindigkeit | – |
| Buildwache | GEBAUT | PE-Zeitstempel gegen Marke | keine Versionsnummer |
| Logstufe | GEBAUT | still / normal / ausführlich im Menü | – |
| Streamproof | GEBAUT | SetWindowDisplayAffinity, WDA_EXCLUDEFROMCAPTURE | nur beim Umschalten gesetzt, nicht beim Start |

## Schreibend

| Feature | Status | Umfang | Grenze |
|---|---|---|---|
| Winkel-Aim | GEBAUT | Blend, Slew 900°/s, Jitter | – |
| Maus-Aim | GEBAUT | Fallback | nie automatisch aktiv |
| Fahrzeug-Aim | GEBAUT | Turm-Slew, Vorhalt, Fall, Plausibilität | CE-Offsets geraten |
| Flug- und Heli-Aim | GEBAUT | eigene Drehrate, Luft-Erkennung | CE_Type geraten |
| Raketenvorhalt | GEBAUT | ungelenkte Raketen, Geschwindigkeit einstellbar | – |
| Boote | GEBAUT | eigener Zweig | – |
| No-Recoil | GEBAUT | zwei Floats, Faktor 0.25 | Adressen inline, Prüflauf deckt sie nicht ab |
| No-Spread | GEBAUT | drei Floats, Faktor 0.55 | Adressen inline, Prüflauf deckt sie nicht ab |
| Recoil-Kompensation | GEBAUT | Winkelkorrektur, Stärke 0–1 | Klassenprofile unkalibriert |
| Damage-Mod | GEBAUT | Min- und Maxschaden, Faktor 1.0–4.0 | Offsets geraten |
| Quickscope | GEBAUT | Zoom auf Anschlag bei Rechtsklick | nur unter 300 m/s |
| Chams und Materialfarben | TEIL | ChamApply über SE_Mat / MAT_Base, Rückbau in ChamRestore | nur Farbtönung, kein Durchscheinen; nur bei aktivem ESP und nur für gezeichnete Ziele |
| Munitionswächter | GEBAUT | AmmoReady, Sperre bei leerer Kammer | WE_Ammo geraten |
| Teleport zum Wegpunkt | GEBAUT | TeleportTo, Taste F6 | rot, ungetestet |
| Fly-Hack | GEBAUT | FlyStep, Geschwindigkeit 0–4, Taste F5 | rot, ungetestet |
| Restore | GEBAUT | bei Wechsel, Panic, atexit, Ctrl-C, CrashFilter | greift nicht bei hartem Kill |

## Steuerung

| Feature | Status | Umfang |
|---|---|---|
| Zielauswahl | GEBAUT | Scoring, Hysterese 0.65, Switch 200 ms, Post-Kill 300 ms |
| Varianz | GEBAUT | FOV/Smooth-Streuung, Body-Bias, 3–7 % Aussetzer, im Zielpfad wirksam |
| Fitts-Kurve | GEBAUT | Overshoot und Micro-Correction |
| Ermüdung | GEBAUT | Fehlerquote steigt über Sitzungsdauer, Müde-nach-Minute |
| Frame-Timing | GEBAUT | Deadline-Scheduler mit Frame-Hz statt 2-ms-Schleife |
| Knochenauswahl | GEBAUT | Kopf, Hals, Brust, Becken, Bein als Liste |
| Feuer-Modi | GEBAUT | manuell, Tap, Auto mit Burst |
| Triggerbot | GEBAUT | Delay in ms, Pixelradius, Munitionssperre |
| Panic | GEBAUT | Raste, Restore, Overlay-Aus |
| Warmup | GEBAUT | Kopfanteil auf 34 % gedeckelt, 10 min |
| Governor | GEBAUT | koppelt Faktoren an HS-Rate |
| Profilsystem | GEBAUT | drei Dateien, Umschalten mit Laden |
| Presets je Waffengattung | GEBAUT | Speichern und Laden im Menü |
| Config-Export und -Import | GEBAUT | Textdatei, Klartext |
| Druckstufen | GEBAUT | Sicher / Ausgewogen / Massiv als Bündel |
| Menü mit Suche und Gruppen | GEBAUT | fünf Gruppen, Suchfeld, Rebuild |
| Freie Tastenbelegung | GEBAUT | Abfrage, sechs Aim-, fünf Panic-, fünf Menütasten |
| Overlay-Anpassung | GEBAUT | Versatz und Schrift in SYSTEM |
| Aufzeichnung und Wiedergabe | GEBAUT | RecLine, RunReplay, --replay |

## Werkzeuge

| Werkzeug | Status | Zweck |
|---|---|---|
| --selftest | GEBAUT | Rechenprüfung, auf Vorhalt, Zoom, Winkelgrenzen ausgeweitet |
| --check | GEBAUT | Attach, Pattern, Raycast, Build |
| --collect | GEBAUT | Dump aller Knoten mit Kandidatenklassifizierung |
| --probe | GEBAUT | prüft jeden Offset gegen Plausibilitätsbereich, schreibt bf_probe.txt |
| --replay | GEBAUT | spielt aufgezeichnete Zielpfade gegen den Aim-Pfad ab |
| --hwid / --hwid-backup / --hwid-reset | GEBAUT | MachineGuid lesen, sichern, neu setzen |
| Prüflauf im Menü | GEBAUT | gleicher Lauf aus dem Menü |
| Dump im Menü | GEBAUT | Einzelabzug des lokalen Soldaten |
| Selbsttest im Menü | GEBAUT | schreibt bf_test.txt |
| Build markieren | GEBAUT | setzt die Referenz für die Buildwache |
| Log mit Rotation | GEBAUT | 256 KB, eine Sicherung |
| Absturzfilter | GEBAUT | CrashFilter, Restore vor dem Abgang |
| Auflösung neu lesen | GEBAUT | UpdateScreen bei WM_DISPLAYCHANGE |
| Sitzungsbericht | GEBAUT | ReportSession, KPM und HS-Rate als Datei |
| Spectator-Auto | GEBAUT | Sichtprüfung an, Triggerbot aus, solange ein Spectator da ist |
| LOS streng | GEBAUT | Schalter, harter Verwerf auf Sichtprüfung |

## Fehlend

Acht Posten, keiner davon blockiert den Testlauf.

| Posten | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| Gadget- und Minen-ESP | Claymore, C4, Spawnbake vorher sehen | M | gelb |
| Priorisierung nach Bedrohung | nächster echter Gegner zuerst | M | grün |
| Waffen-Icon in der Box | Reichweite und Gefahr auf einen Blick | M | grün |
| Chams durch Wände | Tönung dringt nicht durch Deckung | M | grün |
| Zweitmonitor und Fensterverschiebung | Overlay bleibt auf dem richtigen Bildschirm | S | grün |
| Turmwinkel je Fahrzeugtyp | ein Panzerturm dreht anders als ein Heli | M | gelb |
| Sitzungsbericht-Auswertung | Vergleich zwischen Runden statt Rohdatei | S | grün |
| Packer und Signaturwechsel | nur nötig, wenn die Exe das Haus verlässt | M | gelb |

## Allgemeine Hinweise

- Immer Borderless Windowed, nie Fullscreen.
- Cheat nach dem Spiel starten, nie vorher.
- Bei aktiven Admins: Warmup abwarten, HS-Rate beobachten, Panic bereithalten.
- Nie zwei Auffälligkeiten gleichzeitig: kein Rage, während Damage-Mod an ist.
- Nach jedem Patch: --check. Rot heißt Offsets veraltet, nicht "kaputt".
- Nach jedem Patch: Build markieren, sonst warnt die Wache dauerhaft.
- Ein Absturz mit aktiven Writes hinterlässt veränderte Werte bis zum Respawn.
- Teleport und Fly nur an, wenn niemand zusieht.

## Handlungsanweisungen

**Spectator erscheint:** Panic drücken, zwei Minuten ohne alles spielen, dann
nur ESP zurückholen. Nicht sofort wieder Aimbot.

**Verdacht im Chat:** sofort Panic, ruhig antworten, nicht prahlen.

**Kick durch PunkBuster:** Panic, Log prüfen, Spiel neu starten, --check.

**Aimbot zielt daneben:** erst --selftest, dann --check, dann prüfen ob
Offsets. Bei Winkel-Pfad: auf Maus umschalten und testen.

**Aimbot schießt durch Wände:** LOS prüfen. Wenn die Signatur gebrochen
ist, Sichtprüfung aus lassen statt mit falschem Ray zu filtern.

**Alles rot im Verifier:** Pattern gebrochen. Neuen Dump erzeugen, nicht
weiter mit alten Werten arbeiten.

**Turm zielt rückwärts:** CE_Ang-Layout weicht ab. Fahrzeug-Aim aus, Dump
mit Fahrzeug ziehen.

**Chams bleiben bunt nach Panic:** ChamRestore prüfen. Bleibt es, Material-
farbe im Dump suchen, MAT_Base gegenprüfen.

**Teleport landet im Boden:** CE_Tf gegen Position prüfen, TeleportTo setzt
roh auf Wegpunkt-Höhe.

**Prüflauf meldet Verdacht:** Zeile aus bf_probe.txt gegen bf_dump.txt
halten. Passt der Ist-Wert nicht zum Prüfbereich, Offset in OFFSETS.md
auf TOT setzen, nicht weiter benutzen.

## Roadmap

1. Erster Build, dann --selftest, --check, --collect
2. Prüflauf im Gefecht, Schwellen der Prüfbereiche kalibrieren
3. Offsets gegen Dump verifizieren, OFFSETS.md führen
4. Recoil- und Spread-Adressen in O aufnehmen, damit der Prüflauf sie sieht
5. Aufzeichnung gegen echte Gefechte, Wiedergabe als Regression
6. Chams-Farbpfad und Doppelrate beruhigen
7. Teleport und Fly im Gefecht, dann mit Spectator
8. Die acht Restposten in der Reihenfolge der Tabelle
9. Packer erst, wenn die Exe weitergegeben wird

Nicht geplant: Audio, Power-Positionen, Counter-Matrix, Vehicle-Timer,
Stationen, Anti-Aim, Ping-Proxy, Lizenz und Anmeldung.

## Offene Fehler

1. Nichts kompiliert, erster Build steht aus
2. Alle Offsets unbestätigt
3. Raycast-Signatur geraten, LOS unverifiziert
4. CE_Ang, CE_HP, CE_Type unverifiziert
5. WE_DmgMin, WE_DmgMax, WE_Zoom geraten
6. Recoil (0x2B0/0x2B4) und Spread (0x2C0–0x2C8) stehen als Zahlen im Code, nicht in O, und werden vom Prüflauf nicht geprüft
7. Prüflauf ist nie gelaufen, die Plausibilitätsbereiche sind geschätzt
8. Neue Kandidaten CP_Name 0x1D0, SE_Mat 0x4A0, WE_Ammo 0x2E0/0x2E4, CE_Type 0x1C0 sind ungeprüft und tragen Namen, Chams, Munitionssperre und Fahrzeugtyp
9. Menüzeile Fly übergibt "" als Zeiger, dadurch landet sie in ANZEIGE statt SYSTEM
10. Add ist als (l,int k,void*p) deklariert, alle Aufrufe sind (l,p,k) — der Menüblock bricht den Build
11. Chams tönt nur die Materialfarbe, kein Durchscheinen; Rückbau hängt an ChamRestore, also an Panic und Menüschluss
12. gSw und gSh werden bei WM_DISPLAYCHANGE neu gelesen, aber nicht bei DPI-Wechsel im laufenden Prozess
13. RestoreAll greift bei CrashFilter, nicht bei hartem Kill oder Netzwerkabbruch
14. Teleport setzt roh auf Wegpunkt-Höhe, kein Bodenabgleich
15. Buildmarke ist ein Zeitstempel, keine Versionsnummer
16. Sitzungsbericht schreibt nur, es gibt keine Auswertung
17. Aufzeichnung steht per Default auf an, RecOpen läuft erst beim Umschalten: es wird ohne Zutun nichts geschrieben
18. Streamproof wird nur beim Umschalten gesetzt, nach einem Neustart mit Ja im Profil ist es nicht aktiv

## Risiko-Kurzfassung

PunkBuster prüft keine Heap-Integrität. Reale Gegner sind FairFight, BF4DB
mit Banliste, AdKats-HSK-Checker ab 50 % HS/K, und Admins im Spectate.
Deshalb: HS-Rate unter 45 halten, nie 0 % Recoil, nie 0 % Spread.
Teleport und Fly sind die zwei Funktionen, die auch ein Laie im Spectate
sofort erkennt — sie bleiben aus, solange jemand zusieht.
