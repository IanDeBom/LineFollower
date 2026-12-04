# finaal programma

[linefollower/linefollower.ino](linefollower/linefollower.ino): het volledige programma van de lijnvolger (versie 8) voor de Arduino Nano ESP32.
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
* **Slow decay (versie 8):** tijdens de uit-tijd van de PWM worden de motorpolen kortgesloten. De motor remt dan actief in plaats van uit te bollen, waardoor de robot strakker door de bochten gaat.
* **Bediening:** via bluetooth (BLE) of USB. Instellingen, kalibratie en logboek blijven bewaard na het uitschakelen (flashgeheugen).
* **Statusled:** de RGB-led op de Nano ESP32 toont wat de robot doet.

## vaste instellingen bovenaan de code

|constante|betekenis|
|---------|---------|
|`SLOW_DECAY`|`true` = actief remmen (slow decay), `false` = uitbollen (fast decay)|
|`S6_DEFECT`|sensor 6 is defect: zijn waarde wordt berekend uit sensor 5 en 7|
|`INVERT_LINKS` / `INVERT_RECHTS`|draairichting van een motor omdraaien|
|`LOOP_US`|cyclustijd van de regeling in µs|
|`BLACK_LEVEL`|vanaf welke waarde (0 … 1000) een sensor zwart ziet|
|`CROSS_COUNT`|aantal zwarte sensoren voor een kruispunt|

## opmerkingen

* **Startknop:** de knop op D10 wordt in de loop uitgelezen (polling met 40 ms ontdendering), niet via een interrupt. De loop draait veel sneller dan een druk op de knop duurt, dus er gaat geen druk verloren. Start/stop via een externe interrupt zit in het [basisprogramma](../basis/readme.md).
* **Motorspanning:** de N20-motoren zijn gemaakt voor 6 V. Met de standaardwaarde `max=90` krijgen ze bij een volle batterij (8,4 V) gemiddeld ± 0,9 × 8,4 V = 7,6 V. Om rond 6 V te blijven: `max=70` (0,7 × 8,4 V ≈ 5,9 V) en `save`. Controleer na een rit of de motoren niet te warm worden.
