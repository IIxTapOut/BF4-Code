# Funktionsumfang

Stand: Commit 4d280dd. Nichts kompiliert, nichts getestet.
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

Nach der Qualitätsrunde ist der Aim-Pfad deutlich ruhiger: Totzone,
Reaktionsverzögerung mit Totzeit gegen Zielverlust, symmetrischer
Governor, gedrosselte Writes unter Spectator. Die Sichtprüfung läuft
jetzt über das Sichtbyte des Spiels und braucht den Remote-Ray nur
noch als Rückfall.

## Lesend

| Feature | Status | Umfang | Grenze |
|---|---|---|---|
| ESP Box, Distanz, HP-Balken | GEBAUT | max. 24 Ziele, Distanzfilter, nach Entfernung sortiert | keine Bedrohungspriorisierung |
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
| Radar | GEBAUT | 90 px, dreht mit Blick, Luft und Boot als eigene Form | nur 2D, keine Höhenmarke |
| Radar-Reichweite | GEBAUT | 20–150 m | – |
| Radar-Zoom | GEBAUT | 1–4 | – |
| Radar-Höhe | GEBAUT | Auf/Ab-Marke | – |
| Radar-Ringe und Sektorlinien | GEBAUT | 3 Ringe | – |
| Radar-Luft getrennt | GEBAUT | eigene Form und Schalter für Luft und Boot | Typ geraten |
| Self-Info | GEBAUT | Aim-Modus, FOV, Smooth, HS-Rate, KPM, Spec-Zähler, VEH, Buildwarnung | – |
| Welt-Gedächtnis | TEIL | speichert Position und Verfall 8 s | nur für Fahrzeug-Vorhalt genutzt |
| Spectator-Erkennung | GEBAUT | Zähler und Namen über Team 0, unabhängig von den ESP-Namen | Namen nur bei lesbarem Zeiger |
| Sichtprüfung | GEBAUT | Sichtbyte CP_Vis zuerst, Ray nur bei 0, höchstens 12 Kandidaten, 100-ms-Cache, Toleranzanzeige, Fehlerschalter | Offset ungeprüft, Ray-Signatur geraten |
| Ballistik Vorhalt | GEBAUT | iterativ, 4 Stufen, Cache | nur Soldatenwaffe |
| Waffenklassifizierung | GEBAUT | über Mündungsgeschwindigkeit | – |
| Buildwache | GEBAUT | PE-Zeitstempel gegen Marke | keine Versionsnummer |
| Logstufe | GEBAUT | still / normal / ausführlich im Menü | – |
| Streamproof | GEBAUT | SetWindowDisplayAffinity, WDA_EXCLUDEFROMCAPTURE | nur beim Umschalten gesetzt, nicht beim Start |

## Schreibend

| Feature | Status | Umfang | Grenze |
|---|---|---|---|
| Winkel-Aim | GEBAUT | Blend, Slew 900°/s, Jitter, Totzone 0,35° | – |
| Maus-Aim | GEBAUT | Fallback, auch bei Spectator | nie automatisch aktiv |
| Fahrzeug-Aim | GEBAUT | Turm-Slew, Vorhalt aus der eigenen Mündungsgeschwindigkeit, Fall, Plausibilität | CE-Offsets geraten |
| Flug- und Heli-Aim | GEBAUT | eigene Drehrate, Luft-Erkennung | CE_Type geraten |
| Raketenvorhalt | GEBAUT | ungelenkte Raketen, Geschwindigkeit einstellbar | – |
| Boote | GEBAUT | eigener Zweig | – |
| No-Recoil | GEBAUT | zwei Floats, Faktor 0.25 | Adressen inline, Prüflauf deckt sie nicht ab |
| No-Spread | GEBAUT | drei Floats, Faktor 0.55 | Adressen inline, Prüflauf deckt sie nicht ab |
| Recoil-Kompensation | GEBAUT | Winkelkorrektur mit aufsummiertem, abklingendem Rückstoß | Klassenprofile unkalibriert |
| Damage-Mod | GEBAUT | Min- und Maxschaden, Faktor 1.0–4.0, geht bei Spectator automatisch aus | Offsets geraten |
| Quickscope | GEBAUT | Zoom auf Anschlag bei Rechtsklick | nur unter 300 m/s |
| Chams und Materialfarben | TEIL | ChamApply über SE_Mat / MAT_Base, Rückbau in ChamRestore | nur Farbtönung, kein Durchscheinen; nur bei aktivem ESP und nur für gezeichnete Ziele |
| Munitionswächter | GEBAUT | AmmoReady, Sperre bei leerer Kammer | WE_Ammo geraten |
| Teleport zum Wegpunkt | GEBAUT | TeleportTo, setzt nach 25 ms nach, Taste F6 | rot, ungetestet |
| Fly-Hack | GEBAUT | FlyStep, Schritt auf 40 m begrenzt, Taste F5 | rot, ungetestet |
| Restore | GEBAUT | bei Wechsel, Panic, atexit, Ctrl-C, CrashFilter | greift nicht bei hartem Kill |

## Steuerung

| Feature | Status | Umfang |
|---|---|---|
| Zielauswahl | GEBAUT | Scoring, Hysterese 0.65, Switch 200 ms, Post-Kill 300 ms |
| Zielverlust-Totzeit | GEBAUT | 350 ms ohne Ziel, kurze Aussetzer laufen ohne neue Reaktion weiter |
| Varianz | GEBAUT | FOV/Smooth-Streuung, Body-Bias, 3–7 % Aussetzer, im Zielpfad wirksam |
| Fitts-Kurve | GEBAUT | Overshoot und Micro-Correction |
| Ermüdung | GEBAUT | Fehlerquote steigt über Sitzungsdauer, Müde-nach-Minute |
| Frame-Timing | GEBAUT | Deadline-Scheduler mit Frame-Hz statt 2-ms-Schleife |
| Knochenauswahl | GEBAUT | Kopf, Hals, Brust, Becken, Bein als Liste |
| Feuer-Modi | GEBAUT | manuell, Tap, Auto mit Burst |
| Triggerbot | GEBAUT | Delay in ms, Pixelradius, Munitionssperre |
| Panic | GEBAUT | Raste, Restore, Overlay-Aus |
| Warmup | GEBAUT | Kopfanteil auf 34 % gedeckelt, 10 min |
| Governor | GEBAUT | koppelt Faktoren an HS-Rate und zieht den Kopfanteil in beide Richtungen |
| Profilsystem | GEBAUT | drei Dateien, Umschalten mit Laden |
| Presets je Waffengattung | GEBAUT | Speichern und Laden im Menü |
| Config-Export und -Import | GEBAUT | Textdatei, Klartext |
| Druckstufen | GEBAUT | Sicher / Ausgewogen / Massiv als Bündel |
| Menü mit Suche und Gruppen | GEBAUT | fünf Gruppen, Suchfeld, Rebuild |
| Freie Tastenbelegung | GEBAUT | Abfrage, sechs Aim-, fünf Panic-, fünf Menütasten |
| Overlay-Anpassung | GEBAUT | Versatz und Schrift in SYSTEM |
| Aufzeichnung und Wiedergabe | GEBAUT | RecLine, RunReplay, --replay |
| Schreibdrosselung | GEBAUT | unter Spectator jedes zweite Frame, dann Maus-Pfad |

## Werkzeuge

| Werkzeug | Status | Zweck |
|---|---|---|
| --selftest | GEBAUT | Rechenprüfung, auf Vorhalt, Zoom, Winkelgrenzen ausgeweitet |
| --check | GEBAUT | Attach, Pattern, Raycast, Build |
| --collect | GEBAUT | Dump aller Knoten mit Kandidatenklassifizierung |
| --probe | GEBAUT | prüft jeden Offset gegen Plausibilitätsbereich, inklusive VisFlag, schreibt bf_probe.txt |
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
| Spectator-Auto | GEBAUT | Sichtprüfung an, Damage-Mod aus, solange ein Spectator da ist |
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
- Zielverlust-Totzeit ist fest 350 ms. Wer sie im Gefecht zu träge findet,
  senkt `Reaktion ms`, nicht die Totzeit.

## Handlungsanweisungen

**Spectator erscheint:** Panic drücken, zwei Minuten ohne alles spielen, dann
nur ESP zurückholen. Nicht sofort wieder Aimbot.

**Verdacht im Chat:** sofort Panic, ruhig antworten, nicht prahlen.

**Kick durch PunkBuster:** Panic, Log prüfen, Spiel neu starten, --check.

**Aimbot zielt daneben:** erst --selftest, dann --check, dann prüfen ob
Offsets. Bei Winkel-Pfad: auf Maus umschalten und testen.

**Aimbot schießt durch Wände:** LOS prüfen. Meldet `VisFlag` im Prüflauf
nichts Brauchbares, Sichtprüfung aus lassen statt mit falschem Ray zu filtern.

**Alles rot im Verifier:** Pattern gebrochen. Neuen Dump erzeugen, nicht
weiter mit alten Werten arbeiten.

**Turm zielt rückwärts:** CE_Ang-Layout weicht ab. Fahrzeug-Aim aus, Dump
mit Fahrzeug ziehen.

**Chams bleiben bunt nach Panic:** ChamRestore prüfen. Bleibt es, Material-
farbe im Dump suchen, MAT_Base gegenprüfen.

**Teleport landet im Boden:** CE_Tf gegen Position prüfen, TeleportTo setzt
roh auf Wegpunkt-Höhe.

**Aimbot klebt zu fest am Ziel:** Totzone und Reaktion prüfen. Bleibt es
gleichmäßig, ist der Winkelpfad zu schnell — auf Maus wechseln.

**Prüflauf meldet Verdacht:** Zeile aus bf_probe.txt gegen bf_dump.txt
halten. Passt der Ist-Wert nicht zum Prüfbereich, Offset in OFFSETS.md
auf TOT setzen, nicht weiter benutzen.

## Roadmap

1. Erster Build, dann --selftest, --check, --collect
2. Prüflauf im Gefecht, VisFlag gegen Dump prüfen, Schwellen kalibrieren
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
8. Neue Kandidaten CP_Name 0x1D0, SE_Mat 0x4A0, WE_Ammo 0x2E0/0x2E4, CE_Type 0x1C0, CP_Vis 0x1B0 sind ungeprüft und tragen Namen, Chams, Munitionssperre, Fahrzeugtyp und Sichtprüfung
9. `VisFlag` entscheidet allein, sobald es 1 liefert. Ist der Offset falsch, wird entweder alles durchgelassen oder alles weggefiltert
10. Zielverlust-Totzeit ist fest 350 ms im Code, nicht einstellbar
11. Der Governor überschreibt den Kopfanteil nach spätestens 20 Sekunden, auch wenn er von Hand gestellt wurde
12. Chams tönt nur die Materialfarbe, kein Durchscheinen; Rückbau hängt an ChamRestore, also an Panic und Menüschluss
13. gSw und gSh werden bei WM_DISPLAYCHANGE neu gelesen, aber nicht bei DPI-Wechsel im laufenden Prozess
14. RestoreAll greift bei CrashFilter, nicht bei hartem Kill oder Netzwerkabbruch
15. Teleport setzt roh auf Wegpunkt-Höhe, kein Bodenabgleich
16. Buildmarke ist ein Zeitstempel, keine Versionsnummer
17. Sitzungsbericht schreibt nur, es gibt keine Auswertung
18. Aufzeichnung steht per Default auf an, RecOpen läuft erst beim Umschalten: es wird ohne Zutun nichts geschrieben
19. Streamproof wird nur beim Umschalten gesetzt, nach einem Neustart mit Ja im Profil ist es nicht aktiv
20. Damage-Mod schaltet sich bei Spectator selbsttätig ab; wer es manuell anlässt, merkt das erst an der Anzeige

## Risiko-Kurzfassung

PunkBuster prüft keine Heap-Integrität. Reale Gegner sind FairFight, BF4DB
mit Banliste, AdKats-HSK-Checker ab 50 % HS/K, und Admins im Spectate.
Deshalb: HS-Rate unter 45 halten, nie 0 % Recoil, nie 0 % Spread.
Teleport und Fly sind die zwei Funktionen, die auch ein Laie im Spectate
sofort erkennt — sie bleiben aus, solange jemand zusieht.
