# technische tekeningen – plan A: eigen PCB

> **Plan A is niet gebruikt.** De PCB is ontworpen, gemaakt en gesoldeerd, maar werkte niet: de gebruikte flux bevatte zout dat niet oploste in isopropanol. Daardoor zakte de weerstand tussen de pinnen tot enkele kΩ (kortsluiting). De robot is gebouwd volgens **plan B**, zie [elektronisch prototype](../elektronisch%20prototype/readme.md). Deze tekeningen blijven staan als deel van het ontwerp.

## elektronisch schema en PCB

Ontworpen in EasyEDA Pro. De PCB is 2-laags, 1,6 mm dik en dient ook als chassis van de lijnvolger (ATmega32U4, DRV8833, 8× QRE1113, BT05).

|bestand|inhoud|
|-------|------|
|[EasyEda_ElektrischSchema_Linefollower.pdf](EasyEda_ElektrischSchema_Linefollower.pdf)|elektrisch schema (voeding, microcontroller, motorsturing, bluetooth, sensoren)|
|[PCB_1-PCB_PCB_Linefollower_2026-11-13.pdf](PCB_1-PCB_PCB_Linefollower_2026-11-13.pdf)|layout van de PCB: plaatsing bovenkant (p. 1) en onderkant (p. 2), BOM (p. 3–4), koperlaag bovenkant (p. 5) en onderkant (p. 6), boorgaten (p. 7)|
|[Gerber_1-PCB_PCB_Linefollower_2026-11-09.zip](Gerber_1-PCB_PCB_Linefollower_2026-11-09.zip)|Gerber- en boorbestanden om de PCB te laten maken (bv. bij JLCPCB)|
|[Linefollower_IDB.eprj2](Linefollower_IDB.eprj2)|bronbestand: EasyEDA Pro-project (schema + PCB), openen met EasyEDA Pro|

### schema

![schema plan A, blad 1: voeding, microcontroller, motordriver, bluetooth](schema_blad1.png)

![schema plan A, blad 2: sensoren, IR-leds en batterijmeting](schema_blad2.png)

### PCB-layout

Koperlaag bovenkant (THT-onderdelen, schakelaars, BT05-header):

![PCB plan A, koperlaag bovenkant](pcb_koper_boven.png)

Koperlaag onderkant (SMD-onderdelen, gespiegeld van onderaf bekeken):

![PCB plan A, koperlaag onderkant](pcb_koper_onder.png)

### afwijkingen met de proof of concepts

De [proof of concepts](../../code/proof%20of%20concepts/readme.md) draaien op een gewone Arduino Nano met breakout boards. Plan A gebruikt dezelfde principes, maar op een eigen print:

|onderdeel|proof of concepts|plan A (PCB)|
|---------|-----------------|------------|
|microcontroller|Arduino Nano (ATmega328P)|ATmega32U4-AU met kristal 16 MHz en native USB (Arduino Leonardo-compatibel), bootloader via ISP-header CN1|
|lijnsensor|QTR-8A-module op A0 – A7, IR-leds via LEDON (D7)|8 losse QRE1113GR-sensoren (S1 – S8) met pull-up 10 kΩ, op PF7, PF6, PF5, PF4, PF1, PF0, PD4 en PD6 (ADC); IR-leds geschakeld via MOSFET Q1 (AO3400A) op PB7 (IR_ON)|
|motordriver|DRV8833-module: AIN1 D5, AIN2 D6, BIN1 D9, BIN2 D10, STBY D8|DRV8833PWP-chip op de print: AIN1 PB5, AIN2 PB6, BIN1 PC6, BIN2 PD7, nSLEEP PD1, nFAULT PD5|
|bluetooth|BT05 via SoftwareSerial op D11/D12|BT05 op header U1, via **hardware-Serial1** (RXD1 PD2, TXD1 PD3 met spanningsdeler 1 kΩ / 2 kΩ)|
|start/stop|drukknop op D2 (INT0)|drukknop SW2 op PD0 (INT0); extra resetknop SW3|
|voeding|5 V via USB|2S-batterij via SW1 en diode D1 naar spanningsregelaar AMS1117-5.0 (U3); USB via diode D2|
|batterijmeting|–|spanningsdeler 100 kΩ / 100 kΩ op PB4 (ADC11)|

## mechanische tekening

|bestand|inhoud|
|-------|------|
|[SolidworksDrawing_Linefollower.pdf](SolidworksDrawing_Linefollower.pdf)|SolidWorks-tekening van de printomtrek (outline) van de PCB|
|[Linefollower.SLDPRT](Linefollower.SLDPRT)|bronbestand: SolidWorks-onderdeel (3D-model van de print)|
|[Linefollower.SLDDRW](Linefollower.SLDDRW)|bronbestand: SolidWorks-tekening, openen met SolidWorks|

De omtrek uit deze tekening is gebruikt als printrand (BoardOutline) van de PCB in EasyEDA Pro.
De vorm is een T: achteraan 66 × 45 mm voor de motoren en de batterij, een smalle nek, en vooraan een sensorbalk van 78 × 20 mm. Totale lengte 100 mm.

De onderdelen staan in de [bill of materials – plan A](../../bill%20of%20materials/plan%20A/readme.md), de datasheets in [datasheets – plan A](../../datasheets/plan%20A/readme.md).
