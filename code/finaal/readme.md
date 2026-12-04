# finaal programma

[linefollower/linefollower.ino](linefollower/linefollower.ino): het volledige programma van de lijnvolger (versie 7) voor de Arduino Nano ESP32.
Hoe je de robot bedient staat in de [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md), de aansluitingen in het [schema](../../technische%20tekeningen/elektronisch%20prototype/readme.md).

## uploaden

1. Installeer in de Arduino IDE het board package **Arduino ESP32 Boards**.
2. Kies board **Arduino Nano ESP32** en de juiste COM-poort.
3. Upload. Er zijn geen extra bibliotheken nodig (BLE en Preferences zitten in het board package).

## wat doet het programma

* **Lijn volgen met PID:** de 8 sensoren geven de positie van de lijn (0 … 7000, midden = 3500). De afwijking van het midden stuurt de motoren bij.
* **Vaste cyclus:** de regeling draait elke 2000 µs (500 keer per seconde).
* **Snelheid aanpassen:** op een recht stuk versnelt de robot (`vs`), in een bocht remt hij af (`vc`).
* **Kruispunten:** als 6 of meer sensoren zwart zien, rijdt de robot rechtdoor.
* **Rondetijden:** de kruispunten worden ook gebruikt om rondetijden te meten. Elke ronde wordt met de parameters en de batterijspanning in een logboek bewaard.
* **Batterij bewaken:** waarschuwing onder 7,0 V, stoppen onder 6,6 V.
* **Veilig stoppen:** de robot stopt als hij de lijn kwijt is.
* **Bediening:** via bluetooth (BLE) of USB. Instellingen, kalibratie en logboek blijven bewaard na het uitschakelen (flashgeheugen).
* **Statusled:** de RGB-led op de Nano ESP32 toont wat de robot doet.

## vaste instellingen bovenaan de code

|constante|betekenis|
|---------|---------|
|`S6_DEFECT`|sensor 6 is defect: zijn waarde wordt berekend uit sensor 5 en 7|
|`INVERT_LINKS` / `INVERT_RECHTS`|draairichting van een motor omdraaien|
|`LOOP_US`|cyclustijd van de regeling in µs|
|`BLACK_LEVEL`|vanaf welke waarde (0 … 1000) een sensor zwart ziet|
|`CROSS_COUNT`|aantal zwarte sensoren voor een kruispunt|
