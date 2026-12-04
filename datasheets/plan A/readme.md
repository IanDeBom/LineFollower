# datasheets – plan A: eigen PCB

> **Plan A is niet gebruikt.** De PCB werkte niet door kortsluiting tussen de pinnen (zoutresten van de flux). De robot is gebouwd volgens plan B, zie [datasheets](../readme.md). Deze datasheets horen bij het ontwerp van de PCB.

Het volgnummer verwijst naar de [bill of materials – plan A](../../bill%20of%20materials/plan%20A/readme.md).

|volgnummer|component|datasheet|bron|
|----------|---------|---------|----|
|9|SS34 schottky diode (D1, D2)|[ss34.pdf](ss34.pdf)|[LCSC C8678](https://www.lcsc.com/product-detail/C8678.html)|
|11|AO3400A MOSFET (Q1)|[ao3400a.pdf](ao3400a.pdf)|[LCSC C20917](https://www.lcsc.com/product-detail/C20917.html)|
|19|QRE1113GR reflectiesensor (S1–S8)|[qre1113.pdf](../qre1113.pdf)|[SparkFun](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/QRE1113.pdf)|
|20|SMTS-102-C4B-N0 tuimelschakelaar (SW1)|[smts-102-c4b-n0.pdf](../smts-102-c4b-n0.pdf)|[LCSC C48393108](https://www.lcsc.com/product-detail/C48393108.html)|
|21|SKPRAAE010 drukknop (SW2, SW3)|[skpraae010.pdf](skpraae010.pdf)|[LCSC C127484](https://www.lcsc.com/product-detail/C127484.html)|
|23|AMS1117-5.0 / SK1117-5.0 spanningsregelaar (U3)|[ams1117-5.0.pdf](ams1117-5.0.pdf)|[LCSC C165483](https://www.lcsc.com/product-detail/C165483.html)|
|24|DRV8833 dual H-brug (U5)|[drv8833.pdf](../drv8833.pdf)|[Texas Instruments](https://www.ti.com/lit/ds/symlink/drv8833.pdf)|
|25|ATmega32U4 microcontroller (U7)|[atmega32u4.pdf](atmega32u4.pdf)|[LCSC C44854](https://www.lcsc.com/product-detail/C44854.html)|
|29|BT05 bluetooth module (BLE)|geen eigen datasheet, zie [specificaties hieronder](#bluetooth-module-bt05)|–|
|  |HM-10 (BT05 is hiermee compatibel)|[hm-10.pdf](hm-10.pdf)|[DSD Tech / Cornell](https://people.ece.cornell.edu/land/courses/ece4760/PIC32/uart/HM10/DSD%20TECH%20HM-10%20datasheet.pdf)|
|  |CC2541 (bluetooth-chip op de BT05)|[cc2541.pdf](cc2541.pdf)|[Texas Instruments](https://www.ti.com/lit/ds/symlink/cc2541.pdf)|
|31|Li-Ion batterij 2S 7,4 V 2000 mAh|[batterij-2s-li-ion.md](../batterij-2s-li-ion.md)|productomschrijving aankoop|
|33|N20 micro gearmotor 30:1 6 V|[n20-motor-30-1.md](../n20-motor-30-1.md)|[Pololu #1093](https://www.pololu.com/product/1093) (referentie)|

### bluetooth module BT05

De BT05 is een goedkope **Bluetooth Low Energy (BLE 4.0)** module met een CC2541-chip, compatibel met de HM-10. Er bestaat geen officiële datasheet van de BT05 zelf; de HM-10 datasheet geldt grotendeels (AT-commando's, service/characteristic).

|parameter|waarde|
|---------|------|
|bluetooth|4.0 BLE (werkt met iPhone en Android, **niet** als COM-poort in Windows)|
|chip|TI CC2541|
|voeding (VCC)|3,6 – 6 V (spanningsregelaar op de module), aangesloten op 5 V|
|logica (RXD / TXD)|3,3 V → spanningsdeler op RXD nodig bij een 5 V microcontroller|
|baudrate|9600 (standaard)|
|service / characteristic|`FFE0` / `FFE1`|
|aansluitingen|STATE, RXD, TXD, GND, VCC, EN|
|led op de module|knippert = niet verbonden, brandt = verbonden|
