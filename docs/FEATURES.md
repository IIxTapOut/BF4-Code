# Funktionsumfang

Stand: Version 0.9.3, Commit ae5ecfa. Nichts kompiliert, nichts getestet.
Legende Status: ENTWURF / GEBAUT / GETESTET / TOT
Legende Reife: A durchdacht, B brauchbar mit Lücke, C dünn oder an geratenem Offset, D Gerüst

`GEBAUT` = Code vollständig im Repo, nie kompiliert, nie gelaufen.
Reife A sagt nichts über Funktion, nur über den Bau.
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
Risiko: grün = kaum messbar, gelb = im Spectate sichtbar, rot = klar auffällig.

Der Funktionsblock ist bis auf zwei Posten geschlossen. Was jetzt fehlt,
ist kein Feature mehr, sondern der Nachweis: kein Build, kein Lauf,
kein bestätigter Offset.

Zwölf Posten hängen an einem geratenen Offset. Fällt einer, fällt die
Funktion still aus oder liefert Unsinn, ohne dass das Menü es merkt.
Dagegen steht der Prüflauf, nicht die Reife.

## Lesend

| Feature | Status | Reife | Umfang | Grenze |
|---|---|---|---|---|
| ESP Box, Distanz, HP-Balken | GEBAUT | B | max. 24 Ziele, Distanzfilter, nach Entfernung sortiert | feste Grenze, kein Gadget-Vorrang |
| Teamfilter | GEBAUT | A | ein/aus | – |
| Team-ESP in eigener Farbe | GEBAUT | A | eigene Farbe statt Ausblenden | – |
| Spawnschutz-Filter | GEBAUT | C | CP_Spawn geraten | filtert evtl. nichts |
| Namen über Box | GEBAUT | B | CP_Name, UTF-16 und ASCII, Distanz 250 m | Überlappung bei Pulks, Zeiger geraten |
| Skelett | GEBAUT | B | 9 Knochen, Bones-Offset | Gliedmaßen bei Fahrzeugen falsch |
| Boxstile | GEBAUT | A | Kasten, Ecken, gefüllt | – |
| Farbe nach Klasse und HP-Zustand | GEBAUT | A | ClassColor über Team und HP | – |
| HP als Zahl | GEBAUT | A | neben dem Balken | – |
| Box-Skalierung bei Zoom | GEBAUT | A | gegen FOV gerechnet | – |
| Off-Screen-Pfeile | GEBAUT | B | Randpfeil, 24 Ziele | kein Höhenbezug |
| Waffenkürzel | GEBAUT | A | SMG/AR/SR aus Mündungsgeschwindigkeit | nur drei Klassen |
| Reichweitenband | GEBAUT | A | grün in Reichweite, rot darüber | Reichweiten geschätzt |
| Welt-ESP Fahrzeuge | GEBAUT | C | Kasten, Typ, HP | Typ geraten, CE_Type |
| Gadget- und Minen-ESP | GEBAUT | C | Typband 600–1400, nur scharfe mit Radius, entschärfte grau | Typband geschätzt, kein Timer |
| Radar | GEBAUT | B | 90 px, dreht mit Blick, Luft und Boot getrennt | nur 2D |
| Radar-Höhenleiter | GEBAUT | A | bis drei Ticks, Marke für gleiche Etage | – |
| Radar-Reichweite, Zoom, Ringe | GEBAUT | A | 20–150 m, 1–4, drei Ringe | – |
| Self-Info | GEBAUT | A | Aim, Pfad, FOV, HS-Rate, Spec, Müdigkeit, Warnungen | – |
| Welt-Gedächtnis | GEBAUT | A | Position und Verfall 8 s | – |
| Geister | GEBAUT | B | Raute mit Restzeit, nur ohne frisches Ziel | kurzes Doppeln möglich |
| Spectator-Erkennung | GEBAUT | B | Zähler und Namen über Team 0, mit und ohne Soldatenmodell | Namen nur bei lesbarem Zeiger |
| Spectator auf uns | GEBAUT | B | Writes drei Sekunden aus | erkennt nicht, ob er hinsieht |
| Sichtprüfung | GEBAUT | C | Sichtbyte zuerst, Ray als Rückfall, 12 Kandidaten, 100-ms-Cache | Offset und Ray-Signatur geraten |
| Ballistik Vorhalt | GEBAUT | B | iterativ, 4 Stufen, Cache | nur Soldatenwaffe |
| Waffenklassifizierung | GEBAUT | A | über Mündungsgeschwindigkeit | – |
| Buildwache | GEBAUT | A | PE-Zeitstempel und Version gegen Marke | keine Prüfsumme |
| Logstufe | GEBAUT | A | still / normal / ausführlich, Rotation | – |
| Streamproof | GEBAUT | A | beim Start und nach Umschalten | – |

## Schreibend

| Feature | Status | Reife | Umfang | Grenze |
|---|---|---|---|---|
| Winkel-Aim | GEBAUT | B | Blend, Slew 900°/s, Jitter, Totzone 0,35° | unkalibriert |
| Maus-Aim | GEBAUT | B | Fallback, auch bei Spectator | nie automatisch aktiv |
| Fahrzeug-Aim | GEBAUT | C | Turm-Slew, Vorhalt, Fall, Vorzeichen je Typ | CE-Offsets geraten |
| Flug- und Heli-Aim | GEBAUT | C | eigene Drehrate, Luft-Erkennung | CE_Type geraten |
| Raketenvorhalt | GEBAUT | B | ungelenkte Raketen, Geschwindigkeit einstellbar | – |
| Boote | GEBAUT | C | eigener Zweig | – |
| No-Recoil | GEBAUT | C | zwei Floats in O, Rückfall 1,0 bei Verdacht | Adressen unbestätigt |
| No-Spread | GEBAUT | C | drei Floats in O, gleicher Rückfall | dito |
| Recoil-Kompensation | GEBAUT | B | aufsummierter, abklingender Rückstoß | Klassenprofile unkalibriert |
| Damage-Mod | GEBAUT | C | sicher: Median; unsicher: Faktor 1,0–4,0 | Offsets geraten |
| Quickscope | GEBAUT | A | Zoom auf Anschlag, nur unter 300 m/s | – |
| Chams und Materialfarben | GEBAUT | B | zweistufig, verdeckt gedaempft, Rückbau in ChamRestore | SE_Mat und MAT_Base geraten |
| Munitionswächter | GEBAUT | C | Sperre bei leerer Kammer | WE_Ammo geraten |
| Teleport zum Wegpunkt | GEBAUT | B | Bodenabgleich, 25 ms Nachsetzen, F6 | ohne Ray roh, rot |
| Fly-Hack | GEBAUT | B | gedämpfter Noclip, 8-m-Schritt, Bodenfolge, F5 | rot |
| Restore | GEBAUT | A | Wechsel, Panic, atexit, Strg-C, Filter, Sitzungsende, Wächter, Dirty-Marke | harter Kill bleibt Restrisiko |

## Steuerung

| Feature | Status | Reife | Umfang |
|---|---|---|---|
| Zielauswahl | GEBAUT | B | Scoring, Hysterese 0,65, Switch 200 ms, Post-Kill 300 ms |
| Bedrohung zuerst | GEBAUT | B | Blickachse, Zeitfenster, Klassenwichtung, Nachladezustand |
| Zielverlust-Totzeit | GEBAUT | A | 350 ms ohne Ziel, kurze Aussetzer laufen weiter |
| Varianz | GEBAUT | A | FOV/Smooth-Streuung, Body-Bias, 3–7 % Aussetzer |
| Fitts-Kurve | GEBAUT | A | Overshoot und Micro-Correction |
| Ermüdung | GEBAUT | A | Fehlerquote steigt über Sitzungsdauer |
| Frame-Timing | GEBAUT | A | Deadline-Scheduler mit Frame-Hz |
| Knochenauswahl | GEBAUT | A | Kopf, Hals, Brust, Becken als Liste |
| Feuer-Modi | GEBAUT | B | manuell, Tap, Auto mit Burst |
| Triggerbot | GEBAUT | B | Delay, Pixelradius, Munitionssperre |
| Panic | GEBAUT | A | Raste, Restore, Overlay-Aus |
| Warmup | GEBAUT | A | Kopfanteil 34 % gedeckelt, 10 min |
| Governor | GEBAUT | B | koppelt an HS-Rate, hält bei Handwert still |
| Profilsystem | GEBAUT | A | drei Dateien, Umschalten mit Laden |
| Auto-Profil | GEBAUT | B | je Klasse, mit Build-Wache |
| Presets je Waffengattung | GEBAUT | A | Speichern und Laden |
| Config-Export und -Import | GEBAUT | A | Textdatei, Klartext |
| Druckstufen | GEBAUT | A | Sicher / Ausgewogen / Massiv |
| Menü mit Suche und Gruppen | GEBAUT | A | fünf Gruppen, Suche, Scrollen, Scrollbalken |
| Freie Tastenbelegung | GEBAUT | A | sechs Aim-, fünf Panic-, fünf Menütasten |
| Overlay-Anpassung | GEBAUT | A | Versatz und Schrift |
| Aufzeichnung und Wiedergabe | GEBAUT | A | RecLine, RunReplay, --replay |
| Schreibdrosselung | GEBAUT | A | unter Spectator jedes zweite Frame |

## Werkzeuge

| Werkzeug | Status | Reife | Zweck |
|---|---|---|---|
| --selftest | GEBAUT | A | Rechenprüfung, auf Vorhalt, Zoom, Winkelgrenzen ausgeweitet |
| --check | GEBAUT | A | Attach, Pattern, Raycast, Build |
| --collect | GEBAUT | A | Dump aller Knoten mit Kandidatenklassifizierung |
| --probe | GEBAUT | A | prüft jeden Offset, jetzt auch Recoil und Spread, schreibt bf_probe.txt und bf_wr.txt |
| --replay | GEBAUT | A | spielt aufgezeichnete Zielpfade gegen den Aim-Pfad ab |
| --calib | GEBAUT | B | mittlere Abweichung je Distanzklasse, Vorschläge für Totzone, Reaktion, Smooth |
| --hwid / --hwid-backup / --hwid-reset | GEBAUT | A | MachineGuid lesen, sichern, neu setzen |
| Prüflauf im Menü | GEBAUT | A | gleicher Lauf aus dem Menü |
| Dump im Menü | GEBAUT | A | Einzelabzug des lokalen Soldaten |
| Selbsttest im Menü | GEBAUT | A | schreibt bf_test.txt |
| Build markieren | GEBAUT | A | setzt die Referenz für die Buildwache |
| Log mit Rotation | GEBAUT | A | 256 KB, eine Sicherung |
| Absturzfilter | GEBAUT | A | CrashFilter, Restore vor dem Abgang |
| Auflösung neu lesen | GEBAUT | A | bei WM_DISPLAYCHANGE und WM_DPICHANGED |
| Sitzungsbericht | GEBAUT | A | ReportSession, KPM und HS-Rate als Datei |
| Trendauswertung | GEBAUT | A | Schnitt der letzten Runden, drei Warnschwellen |
| Spectator-Auto | GEBAUT | A | Sichtprüfung an, Damage-Mod aus |
| LOS streng | GEBAUT | A | harter Verwerf auf Sichtprüfung |

## Fehlend

Zwei Posten, keiner blockiert den Testlauf.

| Posten | Wirkung | Aufwand | Risiko |
|---|---|---|---|
| Packer | nur nötig, wenn die Exe das Haus verlässt | M | gelb |
| Signaturwechsel | dito, gegen Hashes | S | gelb |

## Die zwölf C-Posten

Alle hängen an einem geratenen Offset oder einer geratenen Signatur.
Fällt einer, fällt die Funktion still aus oder liefert Unsinn.

| Posten | Offset | Funktion |
|---|---|---|
| Spawnschutz | CP_Spawn 0x1B4 | Filter |
| Welt-ESP Typ | CE_Type 0x1C0 | Typanzeige |
| Gadget-ESP | CE_Type 0x1C0 | Typband |
| Spectator-Erkennung | CP_Name 0x1D0 | Namen |
| Sichtprüfung | CP_Vis 0x1B0 | Filter |
| Fahrzeug-Aim | CE_Type, CE_Ang | Turm |
| Flug und Heli | CE_Type | Zweig |
| Boote | CE_Type | Zweig |
| No-Recoil, No-Spread | WE_Rec, WE_Spr | Writes |
| Damage-Mod | WE_DmgMin/Max | Writes |
| Chams | SE_Mat, MAT_Base | Farbe |
| Munitionswächter | WE_Ammo | Sperre |

## Allgemeine Hinweise

- Immer Borderless Windowed, nie Fullscreen.
- Cheat nach dem Spiel starten, nie vorher.
- Bei aktiven Admins: Warmup abwarten, HS-Rate beobachten, Panic bereithalten.
- Nie zwei Auffälligkeiten gleichzeitig: kein Rage, während Damage-Mod an ist.
- Nach jedem Patch: --check. Rot heißt Offsets veraltet, nicht "kaputt".
- Nach jedem Patch: Build markieren, sonst warnt die Wache dauerhaft.
- Ein Absturz mit aktiven Writes hinterlässt veränderte Werte bis zum Respawn.
- Teleport und Fly nur an, wenn niemand zusieht.
- Zielverlust-Totzeit ist fest 350 ms. Wer sie zu träge findet,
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

**Teleport landet im Boden:** CE_Tf gegen Position prüfen. Ohne Ray bleibt
Teleport roh, dann nur auf flaches Gelände.

**Aimbot klebt zu fest am Ziel:** Totzone und Reaktion prüfen. Bleibt es
gleichmäßig, ist der Winkelpfad zu schnell — auf Maus wechseln.

**Prüflauf meldet Verdacht:** Zeile aus bf_probe.txt gegen bf_dump.txt
halten. Passt der Ist-Wert nicht zum Prüfbereich, Offset in OFFSETS.md
auf TOT setzen, nicht weiter benutzen.

## Roadmap

1. Erster Build, dann --selftest, --check, --collect
2. Prüflauf im Gefecht, VisFlag gegen Dump prüfen, Schwellen kalibrieren
3. Offsets gegen Dump verifizieren, OFFSETS.md führen
4. Recoil und Spread gegen Dump, Faktoren nachziehen
5. Aufzeichnung gegen echte Gefechte, Wiedergabe als Regression
6. Chams-Farbpfad und Doppelrate beruhigen
7. Teleport und Fly im Gefecht, dann mit Spectator
8. Packer erst, wenn die Exe weitergegeben wird

Nicht geplant: Audio, Power-Positionen, Counter-Matrix, Vehicle-Timer,
Stationen, Anti-Aim, Ping-Proxy, Lizenz und Anmeldung.

## Offene Fehler

1. Nichts kompiliert, erster Build steht aus
2. Alle Offsets unbestätigt
3. Raycast-Signatur geraten, LOS unverifiziert
4. CE_Ang, CE_HP, CE_Type unverifiziert
5. WE_DmgMin, WE_DmgMax, WE_Zoom geraten
6. Recoil und Spread stehen jetzt in O und im Prüflauf, sind aber unbestätigt
7. Prüflauf ist nie gelaufen, die Plausibilitätsbereiche sind geschätzt
8. CP_Name 0x1D0, SE_Mat 0x4A0, WE_Ammo 0x2E0/0x2E4, CE_Type 0x1C0, CP_Vis 0x1B0 sind ungeprüft
9. `VisFlag` entscheidet allein, sobald es 1 liefert
10. Zielverlust-Totzeit ist fest 350 ms im Code, nicht einstellbar
11. Der Governor hält bei Handwert still, greift aber nach Profilwechsel wieder
12. Chams tönt nur die Materialfarbe; Rückbau hängt an ChamRestore
13. DPI wird bei Wechsel neu gelesen, aber nicht je Monitor unterschieden
14. RestoreAll greift bei Filter, Wächter und Sitzungsende, nicht bei Stromausfall
15. Teleport setzt ohne Ray roh auf Wegpunkt-Höhe
16. Buildmarke ist Zeitstempel plus Version, keine Prüfsumme
17. Sitzungsbericht schreibt, die Auswertung läuft nur bei aktivem Trend
18. Aufzeichnung öffnet beim Start nur, wenn das Profil es sagt
19. Streamproof wird beim Start und nach Umschalten gesetzt
20. Damage-Mod schaltet sich bei Spectator selbsttätig ab

## Risiko-Kurzfassung

PunkBuster prüft keine Heap-Integrität. Reale Gegner sind FairFight, BF4DB
mit Banliste, AdKats-HSK-Checker ab 50 % HS/K, und Admins im Spectate.
Deshalb: HS-Rate unter 45 halten, nie 0 % Recoil, nie 0 % Spread.
Teleport und Fly sind die zwei Funktionen, die auch ein Laie im Spectate
sofort erkennt — sie bleiben aus, solange jemand zusieht.
