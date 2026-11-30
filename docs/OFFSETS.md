# Offsets

Alle Werte sind Kandidaten. Keiner ist bestätigt. **Stand: Commit b93004d.**
Legende: ENTWURF / GEBAUT / GETESTET / TOT

Ein Offset wird erst `GETESTET`, wenn der Prüflauf ihn mit `ok` meldet
und der Dump denselben Wert an derselben Stelle zeigt. Meldet der
Prüflauf `VERDACHT`, wird er `TOT` und im Code auskommentiert, nicht
einfach stehen gelassen.

## Ablauf

1. Im Gefecht, Waffe in der Hand, Fahrzeug einmal besteigen.
2. `bf4.exe --probe` starten oder die Prüflauf-Zeile im Menü drücken.
3. `bf_probe.txt` öffnen. Jede Zeile mit `VERDACHT` ist ein Kandidat.
4. `bf4.exe --collect` hinterher, `bf_dump.txt` gegen die Verdachtszeilen
   halten. Prüfbereich aus der Tabelle unten mit dem Ist-Wert vergleichen.
5. Ergebnis hier eintragen. Wer nichts einträgt, prüft beim nächsten
   Patch dieselbe geratene Zahl noch einmal.

Der Prüflauf schreibt nur, er liest nichts nach. Er ersetzt den Dump
nicht, er zeigt nur, wo man zuerst hinschaut.

## Kette

| Name | Adresse | Ist | Prüfbereich | Status |
|---|---|---|---|---|
| CGC | Modul+Pattern, RIP-rel | – | Zeiger gültig | ENTWURF |
| PlayerMgr | CGC+0x8C0 | – | Zeiger gültig | ENTWURF |
| GameRender | CGC+0x90 | – | Zeiger gültig | ENTWURF |
| ViewProj | GR+0xD30 | – | m[1][1] > 0.1, m[2][2] nahe −1 | ENTWURF |
| LocalPlayer | PM+0x08 | – | Zeiger gültig | ENTWURF |
| Controllable | LP+0x580 | – | ohne Prüfung, darf 0 sein | ENTWURF |
| Kills | LP+0x1A0 | – | 0–1999 | ENTWURF |
| Spawn | LP+0x1B4 | – | 0 oder 1 | ENTWURF |
| VisFlag | LP+0x1B0 | – | 0 oder 1, wechselt bei Deckungswechsel | ENTWURF |
| Name | LP+0x1D0 | – | Zeiger gültig, danach druckbarer Text | ENTWURF |
| SoldierPtr | LP+0x58 | – | Zeiger gültig | ENTWURF |
| Team | SP+0x13CC | – | 0–4 | ENTWURF |
| Soldier | SP+0xBC8 | – | Zeiger gültig | ENTWURF |
| Position | S+0x60 (TF 0x30 + 0x30) | – | Betrag 100–20000 | ENTWURF |
| Velocity | S+0x250 | – | Betrag < 60 | ENTWURF |
| Angles | S+0x0A0 | – | Yaw < 3.2, Pitch < 1.6 | ENTWURF |
| HealthComp | S+0x140 | – | Zeiger gültig | ENTWURF |
| HP / MaxHP | HC+0x20 / 0x24 | – | 0–100 / 0–200 | ENTWURF |
| Bones | S+0x2B0, Schritt 64 | – | Kopf 1.35–2.05 m, Rest < 2.05 m | ENTWURF |
| Material | S+0x4A0 | – | Zeiger gültig, Farbe 0–0xFFFFFFFF | ENTWURF |
| ActiveWeapon | S+0x578 | – | Zeiger gültig | ENTWURF |
| Muzzle | SW+0x510 | – | Betrag > 100, Abstand < 3 m | ENTWURF |
| Weapon | SW+0x38 | – | Zeiger gültig | ENTWURF |
| Damage Min/Max | W+0x2D0 / 0x2D4 | – | 0.5–300 | ENTWURF |
| Zoom | W+0x330 | – | 0–1 | ENTWURF |
| ProjData | W+0x40 | – | Zeiger gültig | ENTWURF |
| Ballistik | PD+0x120 / 0x124 | – | 30–3000 m/s, g 5–20 | ENTWURF |
| Recoil | W+0x2B0 / 0x2B4 | – | 0.001–50, nicht vom Prüflauf geprüft | ENTWURF |
| Spread | W+0x2C0 / 0x2C4 / 0x2C8 | – | 0.001–50, nicht vom Prüflauf geprüft | ENTWURF |
| Munition | W+0x2E0 / 0x2E4 | – | 1–2000, Max ≥ Ist | ENTWURF |
| Fahrzeug Transform | CTL+0x60 | – | Betrag 100–20000 | ENTWURF |
| Fahrzeug HP | CTL+0x140 | – | 0–100 | ENTWURF |
| Fahrzeug Turm | CTL+0x0A0 / 0x0A4 | – | Yaw < 3.4, Pitch < 1.7 | ENTWURF |
| Fahrzeugtyp | CTL+0x1C0 | – | 0–64, ändert sich beim Wechsel | ENTWURF |

## Bekannte Lücken

- Recoil und Spread stehen als Zahlen im Code, nicht in `O`. Der Prüflauf
  sieht sie deshalb nicht. Vor dem nächsten Test in `O` aufnehmen.
- Die Fahrzeugkette wird vom Prüflauf nur über `Controllable` gestreift,
  nicht durchgeprüft. Fahrzeugwerte brauchen einen eigenen Lauf mit
  besetztem Fahrzeug.
- `Controllable` wird absichtlich ohne Prüfung gemeldet: der Zeiger ist
  bei Infanterie null und das ist korrekt.
- `VisFlag` ist der wichtigste neue Kandidat: liefert er 1, gilt das Ziel
  als sichtbar und der Ray läuft gar nicht. Steht der Offset falsch,
  wird entweder alles durchgelassen oder alles weggefiltert. Der Wert
  gehört im Dump gegen einen echten Deckungswechsel gehalten, nicht nur
  einmal abgelesen.
- `Name`, `Material`, `Munition`, `Fahrzeugtyp` und `VisFlag` sind in den
  Bündeln B bis F dazugekommen und noch nie gegen einen Dump gehalten.
  Sie tragen Namen-ESP, Chams, Munitionssperre, Fahrzeug-ESP und die
  Sichtprüfung — fällt einer, fällt die Funktion sichtbar aus, nicht leise.
