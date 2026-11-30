# Funktionsumfang

Stand: erste Anlage. Alle Offsets geraten, nichts kompiliert, nichts getestet.
Legende: VOLL / TEIL / STUB / FEHLT / TOT

## Lesend

| Feature | Status | Umfang | Grenze |
|---|---|---|---|
| ESP Box, Distanz, HP-Balken | VOLL | max. 24 Ziele, Distanzfilter | keine Priorisierung |
| Teamfilter | VOLL | ein/aus | – |
| Spawnschutz-Filter | TEIL | Offset geraten | filtert evtl. nichts |
| Welt-ESP Fahrzeuge | TEIL | Kasten um Fahrzeugkörper | kein Typ, keine HP |
| Radar | VOLL | 90 px, fest 80 m, dreht mit Blick | keine Höhe |
| Self-Info | TEIL | Aim-Modus, FOV, Smooth, HS-Rate, Spectator-Zähler | kein KPM |
| Welt-Gedächtnis | TEIL | speichert Position und Verfall 8 s | wird noch nicht gezeichnet |
| Spectator-Erkennung | VOLL | Zähler über Soldat-Null und Team 0 | keine Namen |
| Sichtprüfung | STUB | Raycast-Code vorhanden | PhysicsWorld-Kette fehlt |
| Ballistik Vorhalt | VOLL | iterativ, 4 Stufen, Cache | nur Soldatenwaffe |
| Waffenklassifizierung | TEIL | über Mündungsgeschwindigkeit | MagSize-Offset geraten |

## Schreibend

| Feature | Status | Umfang | Grenze |
|---|---|---|---|
| Winkel-Aim | VOLL | Blend, Slew 900°/s, Jitter | kein Fahrzeug |
| Maus-Aim | VOLL | Fallback | ungetestet, nie automatisch aktiv |
| No-Recoil | TEIL | zwei Floats, Faktor 0.25 | Adressen geraten |
| No-Spread | TEIL | drei Floats, Faktor 0.55 | Adressen geraten |
| Restore | VOLL | bei Wechsel, Panic, atexit, Ctrl-C | – |

## Steuerung

| Feature | Status | Umfang |
|---|---|---|
| Zielauswahl | VOLL | Scoring, Hysterese 0.65, Switch 200 ms, Post-Kill 300 ms |
| Varianz | VOLL | FOV/Smooth-Streuung, Body-Bias, 3–7 % Aussetzer |
| Feuer-Modi | VOLL | manuell, Tap, Auto mit Burst |
| Panic | VOLL | Raste, Restore, Overlay-Aus |
| Warmup | TOT | Zeitfenster berechnet, aber nicht angewendet |
| Governor | TOT | rechnet, wird aber nicht an die Faktoren gebunden |
| Profilsystem | FEHLT | nur ein Feld |
| Damage-Mod | FEHLT | Feld vorhanden, Code fehlt |
| Quickscope | FEHLT | – |
| Fahrzeug-Aimbot | FEHLT | – |
| Buildwatch, Selbstreparatur | FEHLT | – |

## Werkzeuge

| Werkzeug | Status | Zweck |
|---|---|---|
| --selftest | VOLL | Rechenprüfung, 10 Tests |
| --check | VOLL | Attach- und Pattern-Test |
| --collect | VOLL | Dump aller Knoten mit Kandidatenklassifizierung |
| Dump im Menü | VOLL | Einzelabzug des lokalen Soldaten |
| Log mit Rotation | VOLL | 256 KB, eine Sicherung |

## Allgemeine Hinweise

- Immer Borderless Windowed, nie Fullscreen.
- Cheat nach dem Spiel starten, nie vorher.
- Bei aktiven Admins: Warmup abwarten, HS-Rate beobachten, Panic bereithalten.
- Nie zwei Auffälligkeiten gleichzeitig: kein Rage, während Damage-Mod an ist.
- Nach jedem Patch: --check. Rot heißt Offsets veraltet, nicht "kaputt".
- Ein Absturz mit aktiven Writes hinterlässt veränderte Werte bis zum Respawn.

## Handlungsanweisungen

**Spectator erscheint:** Panic drücken, zwei Minuten ohne alles spielen, dann
nur ESP zurückholen. Nicht sofort wieder Aimbot.

**Verdacht im Chat:** sofort Panic, ruhig antworten, nicht prahlen.

**Kick durch PunkBuster:** Panic, Log prüfen, Spiel neu starten, --check.

**Aimbot zielt daneben:** erst --selftest, dann --check, dann prüfen ob
sensFactor oder Offsets. Bei Winkel-Pfad: auf Maus umschalten und testen.

**Alles rot im Verifier:** Pattern gebrochen. Neuen Dump erzeugen, nicht
weiter mit alten Werten arbeiten.

## Roadmap

Reihenfolge nach bestätigten Entscheidungen: unauffällig vor stark,
nur zwei Schreib-Features, möglichst wenig Handarbeit.

1. Fehler beheben: Governor anbinden, Warmup anwenden, Maus-Fallback
   aktivieren, tote Felder entfernen
2. Pattern-Gerüst und Selbstreparatur (spart Patch-Arbeit)
3. LOS verifizieren, dann Welt-Gedächtnis zeichnen
4. Fahrzeug-Aimbot: Controllable, Waffenkette, Slew, Anker, FOV
5. Fitts-Ausbau: Overshoot, Micro-Correction, Fatigue, winkelabhängige Reaktion
6. Profilsystem mit EDC, Buildwatch

Nicht geplant: Audio, Power-Positionen, Counter-Matrix, Vehicle-Timer,
Stationen, Anti-Aim, Ping-Proxy.

## Offene Fehler

1. Governor wirkungslos (siehe oben)
2. Warmup wirkungslos
3. gAngleOk wird nie falsch, Fallback greift nie
4. Tote Felder: ctx, dmg, muzzle, edc, prof
5. Kein Fahrzeug-Aimbot
6. Damage-Mod, Muzzle-Origin, Profile, Update, Buildwatch fehlen

## Risiko-Kurzfassung

PunkBuster prüft keine Heap-Integrität. Reale Gegner sind FairFight, BF4DB
mit Banliste, AdKats-HSK-Checker ab 50 % HS/K, und Admins im Spectate.
Deshalb: HS-Rate unter 45 halten, nie 0 % Recoil, nie 0 % Spread.
