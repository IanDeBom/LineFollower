# Instructable

Een instructable is een stappenplan - zonder verdere uitleg - hoe je vertrekkend van de bill of materials en gebruik makend van de technische tekeningen de robot kan nabouwen. Ook de nodige stappen om de microcontroller te compileren en te uploaden staan beschreven.  

Benodigd gereedschap: soldeerbout, soldeertin, montagedraad, kniptang, multimeter, kleine schroevendraaier, lijmpistool (hete lijm), krimpkous.

### stap 1
bestel alle componenten uit de [bill of materials](../bill%20of%20materials/readme.md)  

### stap 2
soldeer de voetjes op de hoofdprint (testprint 80 × 100 mm)  

**Bovenkant:** Nano ESP32, DRV8833, schroefklem voor de batterij, schakelaar S1, drukknop S2 en de batterij.  
**Onderkant:** al de rest (QTR-8A, motoren, wielen, glijder, PTC, C1, R1, R2).  
Plaatsing: zie de [plaatsingstekening](../technische%20tekeningen/mechanisch/readme.md).

1. Soldeer 2 female headers 1 × 15 voor de Arduino Nano ESP32 (steek de Nano erin tijdens het solderen zodat de afstand klopt, haal hem er daarna weer uit).
2. Soldeer 2 female headers 1 × 8 voor de DRV8833 (op dezelfde manier).

### stap 3
soldeer de voeding (zie [schema](../technische%20tekeningen/elektronisch%20prototype/readme.md))  

1. Soldeer de schroefklem voor de batterij op de bovenkant.
2. Soldeer de schakelaar S1 (SMTS-102-C4B-N0) op de bovenkant. De middelste pin is COM: verbind die met de + van de schroefklem.
3. Soldeer de PTC-zekering F1 op de onderkant, tussen een buitenste pin van S1 en de VBAT-lijn.
4. Verbind de VBAT-lijn met VIN van de Nano ESP32 en VIN van de DRV8833.
5. Soldeer C1 (220 µF) op de onderkant, zo dicht mogelijk bij VIN en GND van de DRV8833: lange poot (+) aan VIN, kant met de streep (−) aan GND.
6. Verbind de − van de schroefklem, GND van de Nano ESP32 en GND van de DRV8833 met elkaar.

### stap 4
soldeer de batterijmeting en de startknop  

1. Soldeer R1 (20 kΩ) op de onderkant, tussen VBAT en D6.
2. Soldeer R2 (10 kΩ) op de onderkant, tussen D6 en GND.
3. Soldeer de drukknop S2 op de bovenkant, tussen D10 en GND. Gebruik 2 diagonale pootjes van de knop.

### stap 5
verbind de Nano ESP32 met de DRV8833  

|Nano ESP32|DRV8833|
|----------|-------|
|D2|AIN1|
|D3|AIN2|
|D4|BIN2|
|D5|BIN1|

Laat SLP, FLT, VMM en ISEN van de DRV8833 los.

### stap 6
monteer en verbind de QTR-8A  

1. Sluit de 3,3 V-jumper op de QTR-8A met een beetje soldeertin.
2. Breek kleine stukjes van de testprint 100 × 50 mm.
3. Zet die stukjes loodrecht tussen de QTR-8A en de onderkant van de hoofdprint, vooraan, en lijm ze vast met hete lijm.
4. Schuif op elke draad een stukje krimpkous.
5. Soldeer de draden volgens deze tabel:

|QTR-8A|Nano ESP32|
|------|----------|
|OUT1 – OUT8|A0 – A7|
|LEDON|D7|
|VCC|3V3|
|GND|GND|

6. Schuif de krimpkous over de soldeerverbindingen aan de QTR-8A en krimp ze met een föhn of aansteker.

### stap 7
monteer de motoren  

1. Klik elke N20-motor in een motormount.
2. Lijm de motormounts met hete lijm aan de onderkant van de hoofdprint, links en rechts, op een plaats zonder soldeerpunten.
3. Soldeer 2 draden aan elke motor.
4. Linkermotor: draden aan AOUT1 en AOUT2 van de DRV8833.
5. Rechtermotor: draden aan BOUT2 en BOUT1 van de DRV8833.
6. Duw de wielen op de assen.

### stap 8
monteer de glijder  

1. Draai een moer M2 op de bout M2 (bolle kop).
2. Steek de bout van onder door de print.
3. Zet hem vast met de tweede moer aan de bovenkant.
4. Stel de hoogte zo in dat de sensoren ± 3 mm boven de vloer zitten en de print horizontaal staat.

### stap 9
sluit de batterij aan  

1. Zet S1 op uit.
2. Meet met de multimeter de weerstand tussen VBAT en GND: er mag geen kortsluiting zijn.
3. Bevestig de batterij op de bovenkant, boven de as van de motoren, met hete lijm.
4. Schroef de rode draad (+) in de + van de schroefklem, de zwarte draad (−) in de −.
5. Steek de Nano ESP32 en de DRV8833 in hun headers.

### stap 10
compileer en upload het programma  

1. Installeer de [Arduino IDE](https://www.arduino.cc/en/software).
2. **Tools → Board → Boards Manager**: installeer **Arduino ESP32 Boards**.
3. Open [code/finaal/linefollower/linefollower.ino](../code/finaal/linefollower/linefollower.ino).
4. Pas bovenaan `S6_DEFECT` aan: `true` als sensor 6 defect is, anders `false`.
5. Zet S1 **uit** en sluit dan pas de Nano ESP32 aan met een USB-C-kabel. Nooit USB aansluiten als S1 aan staat.
6. Kies **Tools → Board → Arduino ESP32 Boards → Arduino Nano ESP32** en de juiste poort.
7. Klik **Upload**.

### stap 11
test, kalibreer en rijd  

1. Haal de USB-kabel los, zet S1 aan en verbind via bluetooth (zie [gebruiksaanwijzing](../gebruiksaanwijzing/readme.md#verbinding-maken)).
2. Stuur `bat` en controleer de batterijspanning met de multimeter. Wijkt ze af: stuur `vcal=<gemeten spanning>` en `save`.
3. Kalibreer: alle sensoren op wit → `calw`, alle sensoren op zwart → `calb`.
4. Zet de robot op de lijn en druk op S2.
5. Draait een motor de verkeerde kant op: pas `INVERT_LINKS` of `INVERT_RECHTS` aan in de code en upload opnieuw.
6. Stuurt de robot weg van de lijn: stuur `dir=1` en `save`.
7. Stel de snelheid en de PID af (`vs=`, `vc=`, `kp=`, `kd=`) en bewaar met `save`.
