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

## mechanische tekening

|bestand|inhoud|
|-------|------|
|[SolidworksDrawing_Linefollower.pdf](SolidworksDrawing_Linefollower.pdf)|SolidWorks-tekening van de printomtrek (outline) van de PCB|

De omtrek uit deze tekening is gebruikt als printrand (BoardOutline) van de PCB in EasyEDA Pro.
De vorm is een T: achteraan 66 × 45 mm voor de motoren en de batterij, een smalle nek, en vooraan een sensorbalk van 78 × 20 mm. Totale lengte 100 mm.

De onderdelen staan in de [bill of materials – plan A](../../bill%20of%20materials/plan%20A/readme.md), de datasheets in [datasheets – plan A](../../datasheets/plan%20A/readme.md).
