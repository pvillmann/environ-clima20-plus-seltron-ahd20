# Environ CLIMA 20 PLUS+ (Seltron AHD20) – Modbus-Registerliste

Ermittelt im November 2026 durch Register-Scans (`tools/clima_scan.py`) und gezieltes Umstellen am Regler.

Ergänzt im Dezember 2026 an einem **COSMO CWR7** (Firmware 2.0 R6), der dasselbe Protokoll und dieselben Register hat. Vollständige Zuordnung der Einstellparameter: [`Parameterliste.md`](Parameterliste.md).

**bestätigt** = durch Umstellen, Schreiben oder Vergleich mit dem Display belegt · **vermutet** = nicht gesichert

## Anschluss und Protokoll

| Punkt | Wert | Status |
|---|---|---|
| Schnittstelle | Micro-USB am Regler, dahinter ein STM32 Virtual ComPort (USB-CDC), VID 0x0483 / PID 0x5740 | bestätigt |
| Pegel | kein RS485/TTL nach außen – der Master muss USB-Host sein (PC oder ESP32-S3) | bestätigt |
| Protokoll | Modbus **ASCII** | bestätigt |
| Seriell | 9600 Baud, 8N1 (über den VCP) | bestätigt |
| Slave-ID | **128 (0x80)** | bestätigt |
| Lesen | FC03 | bestätigt |
| Schreiben | **nur FC16** mit einem Register, FC06 wird nicht beantwortet | bestätigt |

Der USB-Port kann nur von **einem** Host gleichzeitig genutzt werden.

### Lesbare Bereiche

`0–59`, `80–97`, `100–135`, `400–459`, `700–741`, `784–825`, `1000–1799`

`60–79`, `98–99`, **`742–783`** und alles andere bis 999 werden nicht beantwortet (Timeout). R742–783 antwortet auch einzeln gelesen nicht – unabhängig davon, welches Zeitprogramm aktiv ist.

Oberhalb von 1799 (am CWR7 im Dezember 2026 abgetastet, R1800–9999 in 20er-, R10000–65535 in 40er-Schritten, nur FC03):

| Bereich | Inhalt | Status |
|---|---|---|
| R1800–R1999 | **Werkseinstellungen** der Parameter (Register + 800, s. [`Parameterliste.md`](Parameterliste.md)) | bestätigt |
| R4000–R4119 | fast nur 0; in R4080–R4088 steht ein Modbus-ASCII-Text `:04030000000366\r\n` (je Register 2 Zeichen, Low-Byte zuerst) – vermutlich ein Sende-/Empfangspuffer des Reglers (Abfrage an Slave 4, z. B. Raumgerät) | vermutet |
| R32000–R32015 | Gerätekennung (DCT) laut Update-App – im normalen Betrieb **keine Antwort** | – |
| sonst | keine Antwort | – |

Zeitprogramm 2 wurde in keinem lesbaren Bereich gefunden. Jedes nicht lesbare Register kostet beim Abfragen rund 1 s Timeout. Oberhalb von 1799 nicht getestet.

| Bereich | Inhalt |
|---|---|
| 0–135 | Live-Werte: Messwerte, Sollwerte, Status |
| 700–825 | Wochenprogramme |
| 1000–1799 | Einstellparameter (Menüwerte) mit Grenzen |

Alle Werte sind **int16 mit Vorzeichen** (Rohwert ≥ 32768 → minus 65536), sofern nicht anders angegeben.

## Registertabelle

FC: `03` = nur lesen · `03/16` = lesen und mit FC16 schreiben (getestet)

### Uhr (je High-Byte : Low-Byte)

| Reg | FC | Inhalt | Status |
|---|---|---|---|
| R0 | 03 | Minute : Sekunde | bestätigt |
| R1 | 03 | Tag : Stunde | bestätigt |
| R2 | 03 | Jahr (+2000) : Monat | bestätigt |

Die Reglerzeit lief beim Test rund 11 min nach. Ob und wie man sie per Modbus stellen kann, ist offen.

### Betriebsart und Raum-Sollwerte

| Reg | FC | Inhalt | Skalierung | Status |
|---|---|---|---|---|
| R6 | 03/16 | Betriebsart (Low-Byte): 0 Zeitprogramm, 1 Tag, 2 Nacht, 3 Aus | roh | bestätigt |
| R6 Bit 12 | 03 | Zeitprogramm steht gerade auf **Tag** (am CWR7 beim Wechsel Tag → Nacht um 22:00 gefallen) – nie mitschreiben | Bit | bestätigt |
| R6 Bit 8 | 03 | **Zeitprogramm 2 ausgewählt** (Haken im Menü Zeitprogramme). Beim Umsetzen auf Programm 1: 0x0100 → 0x0000 – nie mitschreiben | Bit | bestätigt |
| R7 | 03/16 | Raum-Soll Tag | ×0,1 °C | bestätigt |
| R8 | 03/16 | Raum-Soll Nacht | ×0,1 °C | bestätigt |
| R46 | 03 | Raum-Soll **wirksam** (Tag / Nacht / Aus = 6,0 °C Frostschutz) | ×0,01 °C | bestätigt |
| R57 | 03 | Kopie von R46 – **keine** Raumtemperatur | ×0,1 °C | bestätigt |
| R47, R52, R58 | 03 | −500 = kein Raumfühler angeschlossen (Platzhalter) | roh | bestätigt |

**Betriebsart Aus** schaltet den Heizkreis ab: Raum-Soll 6 °C, Vorlauf-Soll 4 °C, der Mischer fährt zu, die Pumpe läuft noch etwa 90 s nach.

### Temperaturen

| Reg | FC | Inhalt | Skalierung | Status |
|---|---|---|---|---|
| R38 | 03 | Vorlauf **Ist** (Mischkreis) | ×0,1 °C | bestätigt |
| R49 | 03 | Vorlauf **Soll** (aus der Heizkurve) | ×0,1 °C | bestätigt |
| R40 | 03 | Heizquelle **Ist** (Kessel/Puffer) | ×0,1 °C | bestätigt |
| R51 | 03 | Heizquelle **Soll** = R49 + R1041 (in Betriebsart Aus = R49) | ×0,1 °C | bestätigt |
| R39 | 03 | Außentemperatur (geht in die Heizkurve ein) | ×0,1 °C | bestätigt |
| R50 | 03 | Außentemperatur, stark gedämpft | ×0,1 °C | bestätigt |
| R41 | 03 | konstant 1500 – vermutlich Fühlereingang ohne Fühler | roh | vermutet |

### Ausgänge und Handbetrieb (Bitfelder)

| Bit | Wert | Ausgang |
|---|---|---|
| 0 | 1 | Heizkreispumpe |
| 1 | 2 | Mischer **Plus** (AUF) |
| 2 | 4 | Mischer **Minus** (ZU) |

| Reg | FC | Inhalt | Status |
|---|---|---|---|
| R33 | 03/16 | Hand-Sollzustand (Bit = 1 → Ausgang per Hand EIN) | bestätigt |
| R34 | 03 | Hand-Maske: Ausgang steht auf Hand (Bit = 1) oder AUTO (0) | bestätigt |
| R35 | 03 | tatsächlich geschaltete Ausgänge | bestätigt |

**Lese- und Schreibseite verhalten sich bei R33/R34 unterschiedlich:**

| Aktion | Wirkung |
|---|---|
| R33 = 1 schreiben | Pumpe geht auf **Hand AUS** (danach: R34 = 1, R33 = 0, R35 Bit 0 = 0) |
| R33 = 0 schreiben | Pumpe zurück auf **AUTO** |
| R34 schreiben | wirkungslos |

Die Wirkung ist nach 4–13 s sichtbar. Die Mischer-Handbits wurden **nicht** geschrieben.

Der Mischer fährt in Impulsen von 1–4 s. Bit 1/2 in R35 sind deshalb nur Momentaufnahmen und taugen nicht als Mischerstellung. Mit R104 (Impulsdauer) und R35/R103 (Richtung) lässt sich die Bewegung aufsummieren: Messung 06.12.2026, 6 h bei gleichmäßiger Last, Abfrage alle 2 s: 24 Impulse, 20 s AUF, 20 s ZU, netto 0. Die absolute Stellung braucht zusätzlich die Laufzeit des Stellmotors und einen Nullpunkt (z. B. nach Betriebsart Aus).

### Mischer-Regelung

| Reg | FC | Inhalt | Status |
|---|---|---|---|
| R101 | 03 | Regelanteil aus der Vorlauf-Abweichung (Soll − Ist +1 K → ca. +1; −1 K → ca. −1) | vermutet |
| R102 | 03 | Korrekturanteil (−3 … +2 beobachtet) | vermutet |
| R103 | 03 | Stellgröße Mischer = **R101 − R102** (11 194 von 11 199 Stichproben). Vorzeichen = Richtung des nächsten Impulses (+ AUF / − ZU, 22 von 24 Impulsen); Betriebsart Aus → −7 | bestätigt (Identität), Richtung vermutet |
| R104 | 03 | **Restdauer des laufenden Mischer-Impulses in s** (springt auf 1 … 4, zählt im Sekundentakt auf 0; sonst 0) | bestätigt |

### Wochenprogramme

| Bereich | Inhalt | Status |
|---|---|---|
| R700–R741 | **Zeitprogramm 1**: 7 Tage (Mo … So) × 6 Register | bestätigt |
| R742–R783 | nicht lesbar (Timeout) | – |
| R784–R825 | **Kopie von Zeitprogramm 1**, wird zeitversetzt nachgezogen (s. u.) | bestätigt |
| Zeitprogramm 2 | per Modbus nicht gefunden (weder R742–783 noch oberhalb R1799) | offen |

**Kodierung (bestätigt durch Bearbeiten am Display):**

- 6 Register × 16 Bit = 96 Bit = 24 h in **Viertelstunden**. Register 1 eines Tages = 00:00–04:00, Register 2 = 04:00–08:00 usw.
- In jedem Register sind die **Bytes vertauscht**: erst High- und Low-Byte tauschen, dann ist **Bit 0 die früheste Viertelstunde**.
- Bit = 1 → Tagtemperatur, Bit = 0 → Nachttemperatur.

Beispiel Montag 06:00–22:00:

| Reg | roh | Bytes getauscht | Bedeutung |
|---|---|---|---|
| R700 | `0x0000` | `0x0000` | 00:00–04:00 Nacht |
| R701 | `0x00FF` | `0xFF00` | Bit 8–15 → 06:00–08:00 Tag |
| R702 | `0xFFFF` | `0xFFFF` | 08:00–12:00 Tag |
| R703 | `0xFFFF` | `0xFFFF` | 12:00–16:00 Tag |
| R704 | `0xFFFF` | `0xFFFF` | 16:00–20:00 Tag |
| R705 | `0xFF00` | `0x00FF` | Bit 0–7 → 20:00–22:00 Tag |

Werkseinstellung laut Anleitung – Programm 1: Mo–Fr 05:00–07:30 und 13:30–22:00, Sa–So 07:00–22:00; Programm 2: Mo–Fr 06:00–22:00, Sa–So 07:00–23:00.

**R784–R825:** War im Auslieferungszustand identisch mit Programm 1, obwohl Programm 2 aktiv war – ist also nicht Programm 2. Beim Bearbeiten am Display ändern sich R700–741 sofort. Beim Kopieren eines Tages und beim Bearbeiten von Samstag wurde R784–825 sofort mitgeschrieben, die Änderungen am Montag erst einige Minuten später. Vermutlich eine Sicherungskopie (EEPROM-Abbild) von Programm 1.

**Schreiben (getestet 04.12.2026 am CWR7):** Zeitprogramm-Register lassen sich wie die übrigen mit **FC16, 1 Register** schreiben. R741 `0xFF0F` → `0xFFFF` (Sonntag Tag bis 24:00) wurde sofort zurückgelesen, am Display angezeigt und überstand einen Stromausfall des Reglers. Ein FC16-Rahmen, der gesendet wird, während noch eine Leseanfrage läuft, geht verloren – vor dem Schreiben den Bus wirklich frei werden lassen und immer zurücklesen.

**Hinweis für Scanner:** Blockweises Lesen über die Grenze R741/R742 schlägt komplett fehl – Blöcke an R741 enden lassen.

### Einstellparameter (R1000–R1799)

Aufbau: **aktueller Wert = R1000 + x, Minimum = R1400 + x, Maximum = R1600 + x** (an allen fünf Parametern geprüft).

| Reg | FC | Parameter | Skalierung | Grenzen | Status |
|---|---|---|---|---|---|
| R1080 | 03/16 | Steilheit Heizkurve | ×0,01 | 10 … 260 (0,10 … 2,60) | bestätigt |
| R1081 | 03/16 | Parallelverschiebung | ×0,1 K | −150 … 150 | bestätigt |
| R1040 | 03 | S3.1 maximale Kesseltemperatur | 1 °C | 60 … 160 | bestätigt |
| R1041 | 03 | S3.2 Kesseltemperaturerhöhung Mischkreis | 1 K | 0 … 25 | bestätigt |
| R1100 | 03 | minimale Kesseltemperatur | 1 °C | 10 … 90 | bestätigt |
| R1085 | 03 | Wert 50, Grenzen wie Steilheit – zweites Kurvenpaar? | ×0,01? | | vermutet |
| R1086 | 03 | Wert 0, Grenzen wie Parallelverschiebung | ×0,1 K? | | vermutet |

Achtung: Die Parameter sind **unterschiedlich skaliert**.

Wirkung bei rund 4 °C außen und 21 °C Raum-Soll: Steilheit +0,1 ≈ +1,7…1,8 K Vorlauf-Soll, Parallelverschiebung +1,0 K ≈ +1,0 K.

R1200–R1399 enthält fast nur 1 / 257 (`0x0101`) / 289 (`0x0121`) / 322 (`0x0142`) – vermutlich Konfigurations- oder Zuordnungstabellen. Der übrige Bereich 1000–1799 ist noch nicht zugeordnet.

### Offen

| Reg | Wert beim Test | Bemerkung |
|---|---|---|
| R3 | 101 | Modell (liest auch die Seltron-Update-App) |
| R4 | 221 / 206 | Firmware-Version: 206 = „2.0 R6“ am CWR7 (Menü Info) |
| R26 | 20728 (`0x50F8`) | konstant |
| R29 | 1 / 257 | **Bit 8 = ungelesene Meldung** (graues Warndreieck); fällt beim Öffnen von „Meldungen“ (bestätigt am CWR7) |
| R400 | 14157 / 19655 | **Betriebsstunden Pumpe R1** in h (am CWR7 gegen Display bestätigt, zählt zur vollen Stunde) |

## Firmware-Update-Befehle (aus der App „Seltron Upgrade“)

Die Android-App `eu.seltron.firmwareupdate` ist ein reiner Firmware-Updater und kennt weder Parameter noch Zeitprogramme. Sie nutzt nur diese Rahmen:

| Rahmen | Bedeutung |
|---|---|
| `:80030004000178` | R4 lesen (Version) |
| `:80030003000179` | R3 lesen (Modell) |
| `:80037D000010F0` | R32000–R32015 lesen: Device Configuration Table (Hersteller, Gerätefamilie, Geräte-ID) |
| `:80107D0800030605E707D9000A0C` | ⚠️ **Regler in den Bootloader (DFU) schicken** – niemals senden |
| `:80107D0800030605E707D9000115` | ⚠️ dto. |

Die Geräteliste der App führt u. a. `WITA/BRV: AHD20` und `COSMO: CWR7_E723681CSM` als „Compact Controller“.

## Schreiben

| Funktion | Ergebnis |
|---|---|
| FC06 (Write Single Register) | keine Antwort – **nicht unterstützt** |
| FC16 (Write Multiple Registers) mit 1 Register | Wert wird übernommen |

Mit FC16 hoch und zurück geschrieben und zurückgelesen: R6, R7, R8, R33, R1080, R1081. Die Rückmeldung im Live-Bereich kommt nach wenigen Sekunden bis etwa 30 s.

### Die FC16-Antwort ist nicht normkonform

```
Anfrage:  :80 10 0008 0001 02 00B9 AC      (R8 = 185)
Antwort:  :80 10 0008 0001 02 65           (ohne \r\n)
```

- Der Regler hängt das **Byte-Count-Feld (`02`) der Anfrage** an seine Antwort an. Laut Norm endet die Antwort nach der Registeranzahl.
- Die LRC (`65`) stimmt, wenn man dieses `02` mitrechnet.
- Das abschließende **`\r\n` fehlt**.

Standard-Bibliotheken (z. B. minimalmodbus) melden deshalb einen Fehler, obwohl der Wert geschrieben wurde. Lösung: einen rohen FC16-Rahmen senden, die Antwort ignorieren und den Erfolg per FC03 **zurücklesen**. So macht es die ESPHome-Firmware in `esphome/`.

### Modbus-ASCII-Rahmen

Aufbau: `:` + Hex-Text von [Slave, FC, Daten …, LRC] + CR LF
LRC = (0x100 − Summe aller Bytes von Slave bis Datenende) & 0xFF

| Rahmen | Inhalt |
|---|---|
| `:8010000800010200B9AC` | FC16, R8 = 185 |
| `:8010002200010200014A` | FC16, R34 = 1 (wirkungslos) |
| `:80030026000156` | FC03, R38 lesen, 1 Register (nur berechnet, nicht mitgeschnitten) |

### Empfehlungen

- Nur Register schreiben, deren Bedeutung bestätigt ist. Nicht beschrieben wurden R34, die Mischer-Handbits, R1040, R1041, R1100, R1085/R1086 und die Wochenprogramme.
- Nur schreiben, wenn sich der Wert ändert – die Werte landen vermutlich im EEPROM des Reglers.
- Bit 12 in R6 nie mitschreiben, nur das Low-Byte vergleichen.
