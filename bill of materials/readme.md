## bill of materials
<br />

Kostprijs van **één lijnvolger**: Arduino Nano ESP32 (dupe) met breakout boards (DRV8833-module, QTR-8A) op een testprint.

* Prijzen zijn **per robot**: verzending en minimale bestelhoeveelheden zitten er niet in.
* Bij onderdelen die per verpakking gekocht zijn (bv. 100 stuks) staat de prijs per stuk.
* AliExpress-prijzen zijn de normale prijs, **zonder kortingen** (geen welkomstkorting, coupons of coins).
* AliExpress-prijzen in dollar zijn omgerekend aan **1 € = 1,12 $** (koers oktober 2026).

|volgnummer|naam|omschrijving|nieuw/recup|kostprijs/stuk|aantal|subtotaal|
|----------|----|------------|-----------|--------------|------|---------|
|1|Arduino Nano ESP32 (dupe)|ESP32-S3 Nano: microcontroller met WiFi en Bluetooth (BLE) ingebouwd, **3,3 V logica**, VIN-ingang voor de batterij|nieuw|€ 7,60|1|€ 7,60|
|2|DRV8833|Dual H-brug motordriver module (2 kanalen, 2,7–10,8 V, 1,2 A continu / 2 A piek per kanaal)|nieuw|€ 0,97|1|€ 0,97|
|3|N20 micro gearmotor 30:1|DC-motor met metalen tandwielkast, nominaal 6 V, ± 1000 rpm onbelast bij 6 V|nieuw|€ 1,99|2|€ 3,98|
|4|QTR-8A (dupe)|Reflectiesensor-array met 8 QRE1113 IR-sensoren, analoge uitgangen; gevoed op **3,3 V** (3,3 V-bypass jumper gesloten)|nieuw|€ 10,40|1|€ 10,40|
|5|Wielen N20|Rubber wiel met D-gat voor de as van de N20-motor, ± 30 mm|nieuw|€ 0,387|2|€ 0,77|
|6|Li-Ion batterij 2S|Oplaadbare batterij 7,4 V, 2000 mAh, 2S, 15C, incl. USB-oplaadkabel|nieuw|€ 14,90|1|€ 14,90|
|7|PTC-zekering 1,85 A|Herstelbare zekering (radiaal) in de plus van de batterij: beveiliging tegen kortsluiting|nieuw|€ 0,41|1|€ 0,41|
|8|Elco 220 µF / 16 V|Buffercondensator op de voeding van de motoren|nieuw|€ 0,058|1|€ 0,06|
|9|Weerstand R1 20 kΩ|Batterijmeting: spanningsdeler, kant batterij (THT)|nieuw|€ 0,02|1|€ 0,02|
|10|Weerstand R2 10 kΩ|Batterijmeting: spanningsdeler, kant GND (THT). 8,4 V × 10/30 = 2,8 V op de ingang|nieuw|€ 0,02|1|€ 0,02|
|11|Drukknop 6 × 6 mm|Standaard drukknop: start/stop|nieuw|€ 0,016|1|€ 0,02|
|12|Schakelaar SMTS-102-C4B-N0|Aan/uit-schakelaar van de batterij: mini tuimelschakelaar 1P2T (ON-ON), COM in het midden + 2 contacten|nieuw|€ 0,18|1|€ 0,18|
|13|Glijder: bout M2 bolle kop|Derde steunpunt van de robot|nieuw|€ 0,01|1|€ 0,01|
|14|Glijder: moer M2|Moeren om de hoogte van de glijder af te stellen|nieuw|€ 0,01|2|€ 0,02|
|15|Testprint 100 × 80 mm|Gaatjesprint: hoofdprint waarop alles gesoldeerd wordt|nieuw|€ 0,72|1|€ 0,72|
|16|Testprint 100 × 50 mm|Kleine afgebroken stukjes: verbinding QTR-8A met de hoofdprint|nieuw|€ 0,33|1|€ 0,33|
|17|Female header 1 × 15|Voetje voor de Nano ESP32 (insteekbaar)|nieuw|€ 0,061|2|€ 0,12|
|18|Female header 1 × 8|Voetje voor de DRV8833-module (insteekbaar)|nieuw|€ 0,097|2|€ 0,19|
|19|Motormount N20|Witte kunststof motorbeugel met schroeven en moeren|nieuw|€ 0,102|2|€ 0,20|
|20|Schroefklem 2-polig (KF301-2P, 5,08 mm)|Aansluiting van de batterijdraden op de hoofdprint (20 st. $ 1,99)|nieuw|€ 0,089|1|€ 0,09|
|21|Montagedraad|Massieve vertinde koperdraad met PVC-isolatie, ± 1 m per robot (rol van 10 m $ 5,48)|nieuw|€ 0,49|1 m|€ 0,49|
|  |  |  |  |**totaal**|  |**€ 41,50**|


> **Chassis:** de testprint van 100 × 80 mm (nr. 15) is meteen het chassis: alle onderdelen, de motormounts en de glijder worden erop gemonteerd. Zie de [plaatsingstekening](../technische%20tekeningen/mechanisch/readme.md).
>
> **Motoren 6 V op een batterij van 7,4 V:** de N20 is gemaakt voor 6 V. De code beperkt de motorsturing met de parameter `max=` (PWM in %). Met de standaardwaarde `max=90` is de gemiddelde motorspanning bij een volle batterij ± 7,6 V; met `max=70` blijft ze rond 6 V (zie [berekening toerental](#berekening-toerental-n20-motor-301) en de [gebruiksaanwijzing](../gebruiksaanwijzing/readme.md#commandos)).
>
> **Batterijmeting:** de ESP32 mag maximaal 3,3 V op een ingang krijgen. Daarom zit de 20 kΩ aan de kant van de batterij en de 10 kΩ aan de kant van GND: bij een volle batterij (8,4 V) komt er 2,8 V op de ingang.

<br />

### berekening toerental N20 motor (30:1)

Een N20 motor zonder tandwielkast draait onbelast ongeveer **30 000 rpm** bij 6 V.
De tandwielkast heeft een overbrengingsverhouding van **30:1**, dus:

$$
n_{uitgang} = \frac{n_{motor}}{i} = \frac{30\,000\ \text{rpm}}{30} = 1000\ \text{rpm} \quad \text{(bij 6 V)}
$$

Het toerental is ongeveer evenredig met de spanning. De robot wordt gevoed met een 2S Li-Ion batterij:

$$
n \approx 1000\ \text{rpm} \cdot \frac{U}{6\ \text{V}}
$$

|batterijtoestand|spanning|toerental (onbelast)|
|----------------|--------|--------------------|
|volledig geladen|8,4 V|± 1400 rpm|
|nominaal|7,4 V|± 1230 rpm|
|leeg|6,0 V|± 1000 rpm|

> De N20 is gespecificeerd voor 6 V. Op 7,4–8,4 V draait hij sneller maar slijt hij ook sneller. Via PWM (duty cycle ≤ ± 70 %) kan de gemiddelde motorspanning beperkt worden tot ± 6 V.

Voorbeeld: met een wiel van 28,6 mm diameter geeft dit bij nominale spanning een theoretische maximale snelheid van
$v = \pi \cdot d \cdot \frac{n}{60} = \pi \cdot 0{,}0286\ \text{m} \cdot \frac{1230}{60}\ \text{s}^{-1} \approx 1{,}8\ \text{m/s}$ (onbelast).

## plan A: eigen PCB (niet gebruikt)

Het eerste ontwerp was een eigen PCB met een ATmega32U4. Die werkte niet door kortsluiting tussen de pinnen (zoutresten van de flux). De onderdelenlijst van dat ontwerp staat apart in [bill of materials – plan A](plan%20A/readme.md).
