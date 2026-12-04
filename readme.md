# LineFollower

Lijnvolger gebouwd als syntheseproject Elektromechanica – Automatisering (HOGENT).
De robot volgt een zwarte lijn op wit papier met 8 IR-sensoren. Hij is opgebouwd met een Arduino Nano en breakout boards, en wordt draadloos bediend via bluetooth (BLE) vanaf een smartphone.

![A description of my image](images/empty.png)

## specifications

microcontroller: Arduino Nano (ATmega328P, 16 MHz)

motors: 2× N20 micro gearmotor 30:1, 6 V, ± 1000 rpm onbelast

h-bridge: DRV8833-module (dual H-brug, 2 kanalen)

sensors: QTR-8A (8× QRE1113 reflectiesensor, analoog)

batteries: 2S Li-Ion 7,4 V, 2000 mAh

wireless communication: BT05 (Bluetooth Low Energy 4.0, HM-10 compatibel), bediening via iPhone

distance sensor - motors: nog te bepalen

weight: nog te bepalen

speed: doel ≥ 1 m/s

kostprijs: ± € 44,16 per robot (zie [bill of materials](bill%20of%20materials/readme.md))

## inhoud van deze repository

|map|inhoud|
|---|------|
|[bill of materials](bill%20of%20materials/readme.md)|onderdelenlijst en kostprijsberekening|
|[datasheets](datasheets/readme.md)|datasheets van de gebruikte componenten|
|[technische tekeningen](technische%20tekeningen/elektronisch%20prototype/readme.md)|elektronisch schema en aansluitschema|
|[code/proof of concepts](code/proof%20of%20concepts/readme.md)|kleine testprogramma's die aantonen dat elk onderdeel werkt (motorsturing, sensoren, draadloze communicatie, start/stop interrupt)|
|[code/basis](code/basis/readme.md)|basisprogramma|
|[code/finaal](code/finaal/readme.md)|finaal programma van de lijnvolger|
|[gebruiksaanwijzing](gebruiksaanwijzing/readme.md)|hoe de lijnvolger gebruiken en instellen|
|[parcours](parcours/readme.md)|testparcours|
|[instructable](instructable/readme.md)|bouwhandleiding|
