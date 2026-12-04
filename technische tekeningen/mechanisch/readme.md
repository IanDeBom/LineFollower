# mechanische tekeningen

## plaatsing op de testprint (plan B)

![plaatsing en bedrading op de testprint 80 × 100 mm](plaatsing_planB.svg)

[plaatsing_planB.svg](plaatsing_planB.svg): bovenaanzicht van de hoofdprint (testprint 80 × 100 mm). De testprint is ook het chassis. Het SVG-bestand is zelf het bronbestand (open en wijzig het met een teksteditor of Inkscape).

|kant|onderdelen|
|----|----------|
|bovenkant|-U1 Nano ESP32 (USB-C naar rechts), -U2 DRV8833, -X1 schroefklem batterij, -S1 schakelaar, -S2 drukknop, -G1 batterij (dwars boven de wielas, vastgezet met hete lijm)|
|onderkant (gestreept)|-U3 QTR-8A vooraan (op loodrechte stukjes testprint, hete lijm), -M1/-M2 N20-motoren in motormounts bij de wielas (hete lijm), -F1 PTC, -C1, -R1/-R2, alle draden|

Belangrijke maten:

|maat|waarde|
|----|------|
|print|80 × 100 mm|
|voorkant print – wielas|± 90 mm|
|sensorlijn – wielas|± 82 mm|
|gewicht robot (met batterij)|176 g|

De maten met ± zijn bij benadering (volgens de plaatsingsschets).

Aandachtspunten:

* Onder de motoren geen soldeerpunten: de motormounts worden er met hete lijm op gelijmd.
* De soldeerverbindingen van de QTR-8A zijn afgeschermd met krimpkous.
* QTR-8A altijd op 3V3 (3,3 V-jumper gesloten), nooit op 5 V.
* Drukknop met 4 pootjes: gebruik 2 diagonale pootjes (1 en 4), dan zit de knop altijd tussen D10 en GND.
* VBUS, B0, B1, RST van de Nano en FLT, SLP, VMM, ISEN van de DRV8833 niet aansluiten.

De elektrische aansluitingen staan in het [schema](../elektronisch%20prototype/readme.md), de bouwstappen in de [instructable](../../instructable/readme.md).

## plan A: eigen PCB (niet gebruikt)

Het eerste ontwerp was een eigen PCB met een ATmega32U4. Die werkte niet door kortsluiting tussen de pinnen (zoutresten van de flux). De SolidWorks-tekening van de printomtrek staat apart in [technische tekeningen – plan A](../plan%20A%20-%20eigen%20PCB/readme.md).
