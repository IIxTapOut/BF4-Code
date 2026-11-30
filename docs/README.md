# BF4 External

Externer Cheat für Battlefield 4 über die EA-App. Win32 und GDI, keine
Fremdbibliotheken. Writes nur für No-Recoil, No-Spread, Damage-Mod,
Chams und optional Teleport und Fly.

## Bauen

1. Visual Studio mit C++-Workload installieren.
2. `src\build.bat` starten.
3. `src\bf4.exe` entsteht.

## Starten

Spiel starten, ins Gefecht gehen, dann `bf4.exe`. Borderless Windowed,
nie Fullscreen.

## Tasten

| Taste | Wirkung |
|---|---|
| Maustaste 4 | Aimbot halten |
| Feststelltaste | Panic, alles aus und Werte zurück |
| Einfg | Menü |
| F5 | Fly halten |
| F6 | Teleport zum aktuellen Ziel |

Alle Tasten im Menü frei belegbar.

## Kommandozeile

| Aufruf | Zweck |
|---|---|
| `--selftest` | Rechenprüfung |
| `--check` | Anhang, Pattern, Raycast, Build |
| `--collect` | Dump nach bf_dump.txt |
| `--probe` | Offsets gegen Prüfbereiche, bf_probe.txt |
| `--replay` | Aufzeichnung nachrechnen |
| `--hwid` | Hardwarekennungen anzeigen |
| `--hwid-backup` | Kennungen sichern |
| `--hwid-reset` | MachineGuid neu setzen, Admin nötig |

## Dateien

`bf_p1..3.ini` Profile, `bf_cls1..3.ini` Klassenpresets, `bf_log.txt`
Log, `bf_dump.txt` Dump, `bf_probe.txt` Prüflauf, `bf_rec.txt`
Aufzeichnung, `bf_session.txt` Sitzungsbericht, `bf_build.txt`
Buildmarke, `bf_hwid.txt` Kennungssicherung.

## Grenzen

Offsets sind Kandidaten, siehe `docs/OFFSETS.md`. Nach jedem Patch
`--check`, bei Rot Build markieren und Offsets prüfen.
