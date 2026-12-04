# elektronisch schema

Het elektrisch schema van de lijnvolger (Arduino Nano ESP32 + breakout boards) staat in [elektronisch prototype](../elektronisch%20prototype/readme.md).

|bestand|inhoud|
|-------|------|
|[schema_planB.svg](../elektronisch%20prototype/schema_planB.svg)|elektrisch schema van de lijnvolger. Het schema is rechtstreeks als SVG getekend: de SVG is zelf het bronbestand (te bewerken met bv. Inkscape of een teksteditor)|

## verschil met de proof of concepts

Het schema van de lijnvolger verschilt **bewust** van de [proof of concepts](../../code/proof%20of%20concepts/readme.md):

|onderdeel|proof of concepts|lijnvolger|
|---------|-----------------|----------|
|microcontroller|gewone Arduino Nano (ATmega328P, 5 V logica)|Arduino Nano ESP32 (3,3 V logica)|
|bluetooth|aparte BT05-module via SoftwareSerial op D11/D12 + spanningsdeler 1 kΩ / 2 kΩ|ingebouwde bluetooth (BLE) van de Nano ESP32, geen extra module|
|motordriver|DRV8833-module: AIN1 D5, AIN2 D6, BIN1 D9, BIN2 D10, STBY D8|Pololu DRV8833: AIN1 D2, AIN2 D3, BIN2 D4, BIN1 D5, SLP los|
|start/stop|drukknop op D2 (INT0)|drukknop op D10|
|lijnsensor|QTR-8A op 5 V|QTR-8A op 3,3 V (3,3 V-jumper gesloten)|
|voeding|5 V via de USB-kabel van de Nano|geen buck converter: batterij via S1 en PTC rechtstreeks op VIN|
|batterijmeting|–|spanningsdeler 20 kΩ / 10 kΩ op D6|

De proof of concepts tonen aan dat elk principe werkt. De pinnummers in hun code gelden voor de gewone Arduino Nano.

## plan A: eigen PCB (niet gebruikt)

Het eerste ontwerp was een eigen PCB met een ATmega32U4. Die werkte niet door kortsluiting tussen de pinnen (zoutresten van de flux). Het schema, de PCB-layout, de Gerbers en het EasyEDA Pro-project staan apart in [technische tekeningen – plan A](../plan%20A%20-%20eigen%20PCB/readme.md).
