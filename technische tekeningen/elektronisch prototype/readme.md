# elektronisch schema – Arduino Nano ESP32 + breakout boards (plan B)

Schema van de lijnvolger: een Arduino Nano ESP32 met een Pololu DRV8833 motordriver en een QTR-8A lijnsensor, op een testprint.
De onderdelen staan in de [bill of materials](../../bill%20of%20materials/readme.md), de code in [code/finaal](../../code/finaal/readme.md).

## schema

![schema plan B](schema_planB.svg)

## pinout overzicht

|Nano ESP32 pin|functie|component|pin component|richting|
|--------------|-------|---------|-------------|--------|
|A0 – A7|sensor 1 – 8|-U3 QTR-8A|OUT1 – OUT8|ingang (analoog)|
|D7|IR-leds lijnsensor aan/uit|-U3 QTR-8A|LEDON|uitgang|
|D2|motor links|-U2 DRV8833|AIN1|uitgang (PWM)|
|D3|motor links|-U2 DRV8833|AIN2|uitgang (PWM)|
|D4|motor rechts|-U2 DRV8833|BIN2|uitgang (PWM)|
|D5|motor rechts|-U2 DRV8833|BIN1|uitgang (PWM)|
|D6|batterijmeting|-R1 / -R2|middenpunt spanningsdeler|ingang (analoog)|
|D10|start/stop drukknop (naar GND)|-S2|–|ingang (interne pull-up)|
|VIN|voeding|-G1 via -S1 en -F1|VBAT|–|
|3V3|voeding lijnsensor|-U3 QTR-8A|VCC|uitgang 3,3 V|

## voeding

```
batterij 2S (7,4 V) ── S1 aan/uit ── F1 PTC 1,85 A ──┬── VIN Nano ESP32
                                                     ├── VIN DRV8833 (motoren) + C1 220 µF
                                                     └── R1 20 kΩ ── D6 ── R2 10 kΩ ── GND

3V3 Nano ESP32 ── VCC QTR-8A
```

- Geen buck converter: de Nano ESP32 en de DRV8833 krijgen de batterijspanning rechtstreeks (VIN van de Nano ESP32: 6 – 21 V).
- Alle pinnen van de Nano ESP32 werken op **3,3 V**. Daarom wordt de QTR-8A gevoed op 3,3 V (3,3 V-jumper op de sensor gesloten).
- **Batterijmeting:** 8,4 V × 10 kΩ / (20 kΩ + 10 kΩ) = 2,8 V op D6, onder de 3,3 V.
- **C1** vangt stroompieken van de motoren op: zo dicht mogelijk bij VIN/GND van de DRV8833 solderen. Let op de polariteit.
- **F1** onderbreekt de stroom bij kortsluiting en wordt vanzelf terug geleidend als hij afgekoeld is.
- SLP en FLT van de DRV8833 blijven los (SLP is op de board al hoog getrokken).
- A4 – A7 zitten op ADC2 van de ESP32: die werken enkel zolang wifi uit staat. De code gebruikt alleen bluetooth (BLE).
