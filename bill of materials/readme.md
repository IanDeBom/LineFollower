## bill of materials
<br />

Kostprijs van **één lijnvolger**: Arduino Nano met breakout boards (BT05, DRV8833-module, QTR-8A, buck converter). Zie het [elektrisch schema](../technische%20tekeningen/elektronisch%20prototype/readme.md).

* Prijzen zijn **per robot**: verzending en minimale bestelhoeveelheden zitten er niet in.
* Bij onderdelen die per verpakking gekocht zijn (bv. 10 stuks) staat de prijs per stuk.

|volgnummer|naam|omschrijving|nieuw/recup|kostprijs/stuk|aantal|subtotaal|
|----------|----|------------|-----------|--------------|------|---------|
|1|Arduino Nano|Microcontroller (ATmega328P, 16 MHz, 5 V logica, 14 digitale I/O waarvan 6 PWM, 8 analoge ingangen), met ingebouwde power-led|nieuw|€ 3,74|1|€ 3,74|
|2|BT05|Bluetooth Low Energy module (BLE 4.0, CC2541, HM-10 compatibel, UART 9600 baud, 3,3 V logica)|nieuw|€ 2,92|1|€ 2,92|
|3|DRV8833|Dual H-brug motordriver module (2 kanalen, 2,7–10,8 V, 1,2 A continu / 2 A piek per kanaal, STBY-pin, geen nFAULT)|nieuw|€ 1,80|1|€ 1,80|
|4|N20 micro gearmotor 30:1|DC-motor met metalen tandwielkast, nominaal 6 V, ± 1000 rpm onbelast bij 6 V|nieuw|€ 1,99|2|€ 3,98|
|5|QTR-8A|Reflectiesensor-array met 8 QRE1113 IR-sensoren, analoge uitgangen, 5 V|nieuw|€ 12,59|1|€ 12,59|
|6|Wielen N20|Rubber wiel met D-gat voor de as van de N20-motor|nieuw|€ 0,387|2|€ 0,77|
|7|Li-Ion batterij 2S|Oplaadbare batterij 7,4 V, 2000 mAh, 2S, 15C, JST-stekker, incl. USB-oplaadkabel|nieuw|€ 14,90|1|€ 14,90|
|8|Step-down buck converter (OT253-B47)|DC-DC converter 4,5–24 V in naar 5 V uit, max. 3 A; voeding 5 V logica vanuit de batterij|nieuw|€ 2,35|1|€ 2,35|
|9|[Wipschakelaar klein](https://www.tinytronics.nl/nl/schakelaars/manuele-schakelaars/wipschakelaars/standaard-inbouw-wipschakelaar-klein)|Inbouw wipschakelaar aan/uit (2 pinnen), 250 VAC / 3 A; hoofdschakelaar batterij|nieuw|€ 0,45|1|€ 0,45|
|10|Drukknop SKPRAAE010|Start/stop-knop (D2 naar GND)|nieuw|€ 0,332|1|€ 0,33|
|11|Weerstand 1 kΩ|Spanningsdeler TX → RXD BT05, met draadjes (THT)|nieuw|€ 0,02|1|€ 0,02|
|12|Weerstand 2 kΩ|Spanningsdeler TX → RXD BT05, met draadjes (THT)|nieuw|€ 0,02|1|€ 0,02|
|13|Glijder: bout M3 × 20 mm|Bout met bolle kop (staal, verzinkt): derde steunpunt|nieuw|€ 0,03|1|€ 0,03|
|14|Glijder: moer M3|Moeren om de hoogte van de glijder af te stellen|nieuw|€ 0,03|2|€ 0,06|
|15|Montagebeugel N20|Witte kunststof motorbeugel met schroeven en moeren|nieuw|€ 0,102|2|€ 0,20|
|  |  |  |  |**totaal**|  |**€ 44,16**|


> Het chassis van de robot staat nog niet in de BOM.
>
> **Motoren 6 V op een batterij van 7,4 V:** de N20 is gemaakt voor 6 V. In de code wordt de snelheid beperkt met PWM, zodat de gemiddelde spanning op de motor rond 6 V blijft (± 70–75 % PWM, zie [berekening toerental](#berekening-toerental-n20-motor-301)).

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
