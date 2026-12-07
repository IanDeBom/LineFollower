# LineFollower

Lijnvolger gebouwd als syntheseproject Elektromechanica – Automatisering (HOGENT).
De robot volgt een zwarte lijn op wit papier met 8 IR-sensoren en een PID-regeling. Hij versnelt op rechte stukken, remt af in bochten en meet zelf zijn rondetijden. Instellingen worden draadloos aangepast via bluetooth (BLE) vanaf een smartphone en blijven bewaard na het uitschakelen.

De robot is opgebouwd met een Arduino Nano ESP32 en breakout boards op een testprint (plan B).

|bovenaanzicht|zijaanzicht|
|-------------|-----------|
|![lijnvolger, bovenaanzicht](images/robot_bovenaanzicht.jpg)|![lijnvolger, zijaanzicht](images/robot_zijaanzicht.jpg)|

De plaatsing van alle onderdelen staat in de [plaatsingstekening](technische%20tekeningen/mechanisch/readme.md).

## specifications

microcontroller: Arduino Nano ESP32 (ESP32-S3, 3,3 V logica)

motors: 2× N20 micro gearmotor 30:1, 6 V, ± 1000 rpm onbelast

h-bridge: Pololu DRV8833 (dual H-brug, 2 kanalen, 1,2 A per kanaal)

sensors: QTR-8A (8× QRE1113 reflectiesensor, analoog), gevoed op 3,3 V

batteries: 2S Li-Ion 7,4 V, 2000 mAh, beveiligd met een PTC-zekering van 1,85 A

wireless communication: Bluetooth Low Energy, ingebouwd in de Nano ESP32 (app Bluefruit Connect, UART)

distance sensor - motors: ± 82 mm (sensorlijn tot wielas, volgens de [plaatsingstekening](technische%20tekeningen/mechanisch/readme.md))

weight: 176 g (met batterij)

speed: gemiddeld ± 0,55 m/s gemeten over de rondetijden (theoretisch ± 1,8 m/s onbelast, zie [berekening toerental](bill%20of%20materials/readme.md#berekening-toerental-n20-motor-301))

kostprijs: ± € 41,50 per robot (zie [bill of materials](bill%20of%20materials/readme.md))

snelheid: officiëel gemeten 0.38m/s (0.58m/s zonder remsturing)

## inhoud van deze repository

|map|inhoud|
|---|------|
|[bill of materials](bill%20of%20materials/readme.md)|onderdelenlijst en kostprijsberekening|
|[datasheets](datasheets/readme.md)|datasheets van de gebruikte componenten|
|[technische tekeningen](technische%20tekeningen/elektronisch%20prototype/readme.md)|elektronisch schema en pinout|
|[code/proof of concepts](code/proof%20of%20concepts/readme.md)|kleine testprogramma's die aantonen dat elk onderdeel werkt (motorsturing, sensoren, draadloze communicatie, start/stop interrupt)|
|[code/basis](code/basis/readme.md)|basisprogramma|
|[code/finaal](code/finaal/readme.md)|finaal programma van de lijnvolger|
|[gebruiksaanwijzing](gebruiksaanwijzing/readme.md)|hoe de lijnvolger gebruiken en instellen|
|[parcours](parcours/readme.md)|testparcours|
|[instructable](instructable/readme.md)|bouwhandleiding|

## plan A: eigen PCB (niet gebruikt)

Het eerste ontwerp was een eigen PCB met een ATmega32U4, een DRV8833-chip en 8 losse QRE1113-sensoren, waarbij de print ook het chassis was.
De PCB werkte niet: de gebruikte flux bevatte zout dat niet oploste in isopropanol, waardoor de weerstand tussen de pinnen zakte tot enkele kΩ (kortsluiting). Daarom is de robot gebouwd volgens plan B.
Het ontwerp van plan A staat apart:

|map|inhoud|
|---|------|
|[bill of materials – plan A](bill%20of%20materials/plan%20A/readme.md)|onderdelenlijst en kostprijs van de PCB|
|[datasheets – plan A](datasheets/plan%20A/readme.md)|datasheets van de onderdelen op de PCB|
|[technische tekeningen – plan A](technische%20tekeningen/plan%20A%20-%20eigen%20PCB/readme.md)|elektrisch schema, PCB-layout, Gerbers, EasyEDA Pro-project en SolidWorks-tekening|
