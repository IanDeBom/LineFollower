# datasheets

Datasheets van de elektrische componenten uit de [bill of materials](../bill%20of%20materials/readme.md). Het volgnummer verwijst naar de BOM.
Voor onderdelen zonder officiële datasheet staan de specificaties met bron in een apart `.md`-bestand of hieronder.

|volgnummer|component|datasheet|bron|
|----------|---------|---------|----|
|1|Arduino Nano ESP32 (dupe)|[arduino-nano-esp32.pdf](arduino-nano-esp32.pdf) (origineel, dezelfde pinout), zie [opmerkingen hieronder](#arduino-nano-esp32-dupe)|[Arduino ABX00083](https://docs.arduino.cc/resources/datasheets/ABX00083-datasheet.pdf)|
|  |ESP32-S3 (chip op de Nano ESP32)|[esp32-s3.pdf](esp32-s3.pdf)|[Espressif](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf)|
|2|DRV8833 motordriver (Pololu carrier)|chip: [drv8833.pdf](drv8833.pdf), pinout carrier: [zie hieronder](#drv8833-pololu-carrier)|[Texas Instruments](https://www.ti.com/lit/ds/symlink/drv8833.pdf), [Pololu #2130](https://www.pololu.com/product/2130)|
|3|N20 micro gearmotor 30:1 6 V|[n20-motor-30-1.md](n20-motor-30-1.md)|[Pololu #1093](https://www.pololu.com/product/1093) (referentie)|
|4|QTR-8A reflectiesensor array (dupe)|[qtr-8a.pdf](qtr-8a.pdf)|[Pololu](https://www.pololu.com/docs/pdf/0J12/QTR-8x.pdf)|
|  |QRE1113 (sensor op de QTR-8A)|[qre1113.pdf](qre1113.pdf)|[SparkFun](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/QRE1113.pdf)|
|6|Li-Ion batterij 2S 7,4 V 2000 mAh|[batterij-2s-li-ion.md](batterij-2s-li-ion.md)|productomschrijving aankoop|
|7|PTC-zekering 1,85 A (radiaal)|[bourns-mf-r.pdf](bourns-mf-r.pdf) (reeks MF-R, type MF-R185)|[Bourns](https://www.bourns.com/docs/Product-Datasheets/mfr.pdf)|
|8|Elco 220 µF / 16 V|geen datasheet, zie [specificaties hieronder](#elco-220-µf--16-v)|[AliExpress](https://www.aliexpress.com/w/wholesale-16v-power-capacitor.html)|
|9 – 10|Weerstanden 20 kΩ en 10 kΩ|geen datasheet nodig: metaalfilm, 1/4 W, 1 %|[AliExpress](https://www.aliexpress.us/item/3256801814186149.html)|
|11|Drukknop 6 × 6 mm|geen datasheet, zie [specificaties hieronder](#drukknop-6--6-mm)|[AliExpress](https://www.aliexpress.us/item/3256806618003934.html)|
|12|Schakelaar SMTS-102-C4B-N0|[smts-102-c4b-n0.pdf](smts-102-c4b-n0.pdf)|[LCSC C48393108](https://www.lcsc.com/product-detail/C48393108.html)|

### Arduino Nano ESP32 (dupe)

De gebruikte board is een goedkope **ESP32-S3 Nano**: dezelfde vorm en pinout als de originele Arduino Nano ESP32. Er bestaat geen aparte datasheet van de dupe; die van het origineel wordt als referentie gebruikt.

|parameter|waarde|
|---------|------|
|chip|ESP32-S3 (dual-core, 240 MHz)|
|logica|**3,3 V**: geen enkele pin mag meer dan 3,3 V krijgen|
|voeding|VIN 6 – 21 V of USB-C (5 V)|
|5 V-pin|geen: enkel VBUS geeft 5 V als de board via USB gevoed wordt|
|draadloos|WiFi en Bluetooth LE (ingebouwd, geen aparte bluetoothmodule nodig)|
|pinnen|14 digitaal + 8 analoog (A0 – A7)|

Opmerkingen voor de lijnvolger:
* De batterij (6,0 – 8,4 V) gaat rechtstreeks naar **VIN**. VIN moet minstens 6 V zijn: bij een bijna lege batterij kan de board uitvallen. Tijdig opladen.
* De QTR-8A wordt gevoed op **3,3 V**, zodat de analoge uitgangen nooit boven 3,3 V komen.
* De batterijmeting gebeurt via een spanningsdeler (20 kΩ / 10 kΩ): 8,4 V × 10/30 = 2,8 V op de analoge ingang.

### DRV8833 Pololu carrier

Pinnen van de [Pololu DRV8833 carrier](https://www.pololu.com/product/2130) (2 rijen van 8 pinnen):

|pin|functie|
|---|-------|
|VIN|voeding motoren 2,7 – 10,8 V, beveiligd tegen ompolen|
|VMM|motorvoeding ná de ompoolbeveiliging (uitgang)|
|GND|massa|
|AOUT1 / AOUT2|uitgangen motor A|
|BOUT1 / BOUT2|uitgangen motor B|
|AIN1 / AIN2|ingangen motor A (PWM mogelijk), standaard laag|
|BIN1 / BIN2|ingangen motor B (PWM mogelijk), standaard laag|
|nSLEEP (SLP)|laag = driver slaapt; op de board al naar hoog getrokken|
|nFAULT (FLT)|wordt laag bij overstroom, oververhitting of te lage spanning (open drain: pull-up nodig)|
|AISEN / BISEN|stroommeting, standaard aan GND (niet gebruikt)|

* 1,2 A continu / 2 A piek per kanaal.
* De ingangen werken met 3 V en 5 V logica, dus rechtstreeks aan te sluiten op de Nano ESP32.

### elco 220 µF / 16 V

Generieke elektrolytische condensator, geen datasheet. Specificaties volgens de productpagina:

|parameter|waarde|
|---------|------|
|capaciteit|220 µF|
|max. spanning|16 V (batterij max. 8,4 V)|
|afmetingen|6 × 7 mm, radiaal|

Let op de polariteit: het lange beentje is de plus, de streep op de behuizing is de min.

### drukknop 6 × 6 mm

Generieke drukknop (tactile switch), geen datasheet.

|parameter|waarde|
|---------|------|
|afmetingen|6 × 6 mm|
|type|maakcontact, enkel gesloten zolang hij ingedrukt is|
|montage|door de print (THT)|

### schakelaar SMTS-102-C4B-N0

|parameter|waarde|
|---------|------|
|type|sub-miniatuur tuimelschakelaar, 1P2T (ON-ON)|
|aansluitingen|3 pinnen: COM in het midden, links en rechts een contact|

Aansluiten als aan/uit: batterij-plus op COM, één buitenste pin naar de robot, de andere buitenste pin niet aansluiten.

## plan A: eigen PCB (niet gebruikt)

Het eerste ontwerp was een eigen PCB met een ATmega32U4. Die werkte niet door kortsluiting tussen de pinnen (zoutresten van de flux). De datasheets van de onderdelen die enkel op die PCB zaten, staan apart in [datasheets – plan A](plan%20A/readme.md).
