# Einstellparameter (R1000–R1799) – vollständige Zuordnung

Ermittelt am 03.12.2026 an einem **COSMO CWR7** (baugleich Seltron AHD20 / Environ CLIMA 20 PLUS+, Firmware 2.0 R6) durch einen Komplett-Auszug aller Register und den Abgleich mit der CWR7-Bedienungsanleitung (cosmo-info.de). Jeder Parameter wurde über **Wert, Minimum und Maximum** gegen die Tabellen der Anleitung geprüft.

## Aufbau

- **Register = Gruppenbasis + (Parameternummer − 1)**
- **Minimum = Register + 400**, **Maximum = Register + 600**, **Werkseinstellung = Register + 800** (R1800–R1999)
- Werte sind int16 mit Vorzeichen. Nachkommastellen stecken im Faktor (z. B. Steilheit 110 = 1,10).
- Auswahllisten sind Indizes 0 … n in der Reihenfolge der Anleitung.

| Gruppe | Menü | Basis |
|---|---|---|
| S1 | Service – Grundeinstellungen | R1000 |
| S2 | Service – Heizkreis | R1020 |
| S3 | Service – Wärmequelle | R1040 |
| P1 | Benutzer – Grundeinstellungen | R1060 |
| P2 | Benutzer – Heizkreis | R1080 |
| P3 | Benutzer – Energiequelle | R1100 |
| F1 | Estrichtrocknung | R1120 |

Über die Werkseinstellung in R1800–R1999 lässt sich ablesen, was der Installateur verstellt hat. Am Beispielgerät: S1.3 Drehrichtung Stellmotor (0 → 1) und P2.1 Steilheit (1,00 → 1,10). Die Werkseinstellungen in R1800+ stimmen bis auf die Steilheit (Anleitung 0,5, Register 1,00 – COSMO-Vorbelegung?) mit der Anleitung überein.

Die Werte unten sind die eines Beispielgeräts (Werkseinstellung, kaum verändert), nicht allgemeingültig.

**Belegt, aber nicht in der Anleitung bzw. am Display ausgeblendet:** R1010–R1015 (S1.11–S1.16), R1022 (S2.3), R1036/R1037 (S2.17/S2.18), R1042–R1050 (S3.3–S3.11), R1062 (P1.3), R1064 (P1.5), R1070 (P1.11).
R1200–R1399 enthält fast nur 1 / 5 / 37 / 257 / 289 / 322 – vermutlich Attribute oder Sichtbarkeits-Flags je Parameter.

### S1 Service – Grundeinstellungen (Basis R1000)

| Par. | Register | Bezeichnung | Faktor | Wert | Min | Max | Einheit/Auswahl |
|---|---|---|---|---|---|---|---|
| S1.1 | R1000 | Hydraulikschema | 1 | 0 | 0 | 5 | Index |
| S1.2 | R1001 | Entsperrcode Service-Einstellungen | 1 | 1 | 0 | 9999 |  |
| S1.3 | R1002 | Drehrichtung Stellmotor | 1 | 1 | 0 | 1 | Index |
| S1.4 | R1003 | Antiblockierfunktion Mischer und Pumpe | 1 | 1 | 0 | 2 | Index |
| S1.5 | R1004 | Betriebsart Kühlung | 1 | 0 | 0 | 3 | Index |
| S1.6 | R1005 | Fühlerfunktion T3 | 1 | 2 | 0 | 2 | Index |
| S1.7 | R1006 | Fühlerfunktion T4 | 1 | 0 | 0 | 2 | Index |
| S1.8 | R1007 | Heizobjekttyp (Zeitkonstante) | 1 | 0 | 0 | 12 | h |
| S1.9 | R1008 | Funktion am AUX-Eingang (T4) | 1 | 0 | 0 | 5 | Index |
| S1.17 | R1016 | Fühlerabgleich T1 | ×0,1 | 0,0 | -5,0 | 5,0 | K |
| S1.18 | R1017 | Fühlerabgleich T2 | ×0,1 | 0,0 | -5,0 | 5,0 | K |
| S1.19 | R1018 | Fühlerabgleich T3 | ×0,1 | 0,0 | -5,0 | 5,0 | K |
| S1.20 | R1019 | Fühlerabgleich T4 | ×0,1 | 0,0 | -5,0 | 5,0 | K |

### S2 Service – Heizkreis (Basis R1020)

| Par. | Register | Bezeichnung | Faktor | Wert | Min | Max | Einheit/Auswahl |
|---|---|---|---|---|---|---|---|
| S2.1 | R1020 | Einfluss Raumtemperaturabweichung | ×0,1 | 1,0 | 0,0 | 3,0 |  |
| S2.2 | R1021 | Raumfühlereinfluss T3/T4 | 1 | 0 | 0 | 2 | Index |
| S2.4 | R1023 | Betriebsart Umwälzpumpe | 1 | 0 | 0 | 3 | Index |
| S2.5 | R1024 | Minimale Vorlauftemperatur | 1 | 20 | 10 | 90 | °C |
| S2.6 | R1025 | Maximale Vorlauftemperatur | 1 | 85 | 20 | 150 | °C |
| S2.7 | R1026 | Spiel des Mischventils | 1 | 1 | 0 | 5 | s |
| S2.8 | R1027 | P-Konstante Mischventil | ×0,1 | 1,0 | 0,5 | 2,0 |  |
| S2.9 | R1028 | I-Konstante Mischventil | ×0,1 | 1,0 | 0,4 | 2,5 |  |
| S2.10 | R1029 | D-Konstante Mischventil | ×0,1 | 1,0 | 0,4 | 2,5 |  |
| S2.11 | R1030 | Minimale Vorlauftemperatur Kühlung | ×0,1 | 15,0 | 10,0 | 20,0 | °C |
| S2.12 | R1031 | Ausschaltpunkt-Verschiebung Heizung | 1 | 0 | -10 | 10 | K |
| S2.13 | R1032 | Differenzbegrenzung Vorlauf/Rücklauf | 1 | 10 | 3 | 30 | K |
| S2.14 | R1033 | Konstante Vorlauftemperatur | 1 | 0 | 0 | 1 | 0 nein, 1 ja |
| S2.15 | R1034 | Ausschaltverzögerung Umwälzpumpe | 1 | 3 | 0 | 10 | min |
| S2.16 | R1035 | Einfluss Raumtemperatur Kühlung | ×0,1 | 1,0 | 0,0 | 3,0 |  |
| S2.19 | R1038 | Erste Verschiebung Mischer aus offener Endlage | 1 | 20 | 0 | 30 | s |
| S2.20 | R1039 | Erste Verschiebung Mischer aus geschlossener Endlage | 1 | 20 | 0 | 30 | s |

### S3 Service – Wärmequelle (Basis R1040)

| Par. | Register | Bezeichnung | Faktor | Wert | Min | Max | Einheit/Auswahl |
|---|---|---|---|---|---|---|---|
| S3.1 | R1040 | Maximale Kesseltemperatur | 1 | 90 | 60 | 160 | °C |
| S3.2 | R1041 | Kesseltemperaturerhöhung für Mischkreis | 1 | 5 | 0 | 25 | K |
| S3.12 | R1051 | Schutztemperatur Festbrennstoffkessel | 1 | 77 | 70 | 90 | °C |

### P1 Benutzer – Grundeinstellungen (Basis R1060)

| Par. | Register | Bezeichnung | Faktor | Wert | Min | Max | Einheit/Auswahl |
|---|---|---|---|---|---|---|---|
| P1.1 | R1060 | Temperaturrundung Anzeige | 1 | 2 | 0 | 3 | Index |
| P1.2 | R1061 | Automatische Sommer-/Winterzeit | 1 | 1 | 0 | 1 | 0 nein, 1 ja |
| P1.4 | R1063 | Signaltöne | 1 | 1 | 0 | 3 | Index |
| P1.6 | R1065 | Empfindlichkeit Display/Tasten | 1 | 40 | 0 | 100 | % |
| P1.7 | R1066 | Automatische Sommer-/Winterumschaltung | 1 | 1 | 0 | 1 | 0 nein, 1 ja |
| P1.8 | R1067 | Durchschnittsaußentemperatur für Sommer-/Winterumschaltung | 1 | 18 | 10 | 30 | °C |
| P1.9 | R1068 | Außentemperatur für Frostschutz | 1 | 2 | -30 | 10 | °C |
| P1.10 | R1069 | Raumtemperatur bei Frostschutz | 1 | 6 | 2 | 12 | °C |
| P1.12 | R1071 | Schutzgrad Frostschutz | 1 | 1 | 0 | 3 | Index |
| P1.13 | R1072 | Kompensation des Objekts | ×0,1 | -2,0 | -5,0 | 0,0 | K |

### P2 Benutzer – Heizkreis (Basis R1080)

| Par. | Register | Bezeichnung | Faktor | Wert | Min | Max | Einheit/Auswahl |
|---|---|---|---|---|---|---|---|
| P2.1 | R1080 | Steilheit Heizkurve | ×0,01 | 1,10 | 0,10 | 2,60 |  |
| P2.2 | R1081 | Parallelverschiebung Heizkurve | ×0,1 | 0,0 | -15,0 | 15,0 | K |
| P2.3 | R1082 | Dauer BOOST-Heizung | 1 | 0 | 0 | 200 | min |
| P2.4 | R1083 | Raumtemperaturerhöhung bei BOOST | ×0,1 | 3,0 | 0,0 | 8,0 | K |
| P2.5 | R1084 | Vorrang Brauchwassererwärmung | 1 | 0 | 0 | 1 | 0 nein, 1 ja |
| P2.6 | R1085 | Steilheit Kühlkurve | ×0,01 | 0,50 | 0,10 | 2,60 |  |
| P2.7 | R1086 | Parallelverschiebung Kühlkurve | ×0,1 | 0,0 | -15,0 | 15,0 | K |

### P3 Benutzer – Energiequelle (Basis R1100)

| Par. | Register | Bezeichnung | Faktor | Wert | Min | Max | Einheit/Auswahl |
|---|---|---|---|---|---|---|---|
| P3.1 | R1100 | Minimale Kesseltemperatur | 1 | 35 | 10 | 90 | °C |

### F1 Estrichtrocknung (Basis R1120)

| Par. | Register | Bezeichnung | Faktor | Wert | Min | Max | Einheit/Auswahl |
|---|---|---|---|---|---|---|---|
| F1.1 | R1120 | Estrichtrocknung ein | 1 | 0 | 0 | 1 | 0 nein, 1 ja |
| F1.2 | R1121 | Intervall 1 Starttemperatur | 1 | 20 | 10 | 60 | °C |
| F1.3 | R1122 | Intervall 1 Dauer | 1 | 10 | 1 | 15 | Tage |
| F1.4 | R1123 | Intervall 2 Starttemperatur | 1 | 20 | 10 | 60 | °C |
| F1.5 | R1124 | Intervall 2 Dauer | 1 | 5 | 1 | 15 | Tage |
| F1.6 | R1125 | Intervall 3 Starttemperatur | 1 | 45 | 10 | 60 | °C |
| F1.7 | R1126 | Intervall 3 Dauer | 1 | 5 | 1 | 15 | Tage |
| F1.8 | R1127 | Intervall 4 Starttemperatur | 1 | 45 | 10 | 60 | °C |
| F1.9 | R1128 | Intervall 4 Dauer | 1 | 5 | 1 | 15 | Tage |
| F1.10 | R1129 | Intervall 4 Endtemperatur | 1 | 20 | 10 | 60 | °C |
