# Gebruiksaanwijzing

### opladen / vervangen batterijen
* De robot werkt op een **2S Li-Ion batterij van 7,4 V** (2000 mAh). Volgeladen is ze 8,4 V.
* **Opladen:** zet de robot uit met de aan/uit-schakelaar (S1), maak de batterij los en laad ze met de meegeleverde **USB-oplaadkabel**.
* **Vervangen:** S1 uit, de oude batterij loskoppelen en een nieuwe 2S-batterij aansluiten. Let op de polariteit: rood = +, zwart = −.
* De batterijspanning zie je met het commando `bat`.
* Onder **7,0 V** krijg je een waarschuwing (`LET OP: batterij …`) en knippert de led rood/blauw.
* Onder **6,6 V** stopt de robot vanzelf (`STOP: batterij leeg`) en start hij niet meer: dan opladen.

### draadloze communicatie
#### verbinding maken
**Met een smartphone (bluetooth):**
1. Zet de robot aan (S1).
2. Installeer de app **Bluefruit Connect** (Adafruit, iPhone en Android).
3. Verbind met **Lijnvolger** en kies **UART**.
4. Typ een commando en verstuur het. De antwoorden van de robot verschijnen in hetzelfde venster.

**Met een laptop (USB):**

> **USB enkel aansluiten als S1 uit staat.**
> * Bij een goedkope Nano ESP32 (dupe) is niet zeker dat USB en de batterij (VIN) van elkaar beveiligd zijn: met S1 aan kunnen ze tegen elkaar in werken.
> * Met S1 aan kunnen de motoren draaien terwijl de kabel vastzit: de robot kan van de tafel rijden of de USB-poort beschadigen.
> * Via USB alleen draaien de motoren niet (de DRV8833 krijgt geen spanning) en start de robot niet (`Geen batterij gedetecteerd`). Rijden en de batterij testen gebeurt via bluetooth.

1. Zet S1 uit.
2. Sluit de Nano ESP32 aan met een USB-C-kabel.
3. Open de seriële monitor van de Arduino IDE op **115200 baud**, met regeleinde **Newline**.

#### commando's
calw  
calb  
cal  
start  
stop  
kp= ki= kd=  
vs= vc= max= min= acc= brk=  
es= ec= st= ed=  
lost= cross= floor= dir=  
laps= len= cmin=  
log  
sum  
clr  
bat  
vcal=  
vcomp=  
vwarn= vcut=  
tel=  
save  
reset  
?  

|commando|wat doet het|standaard|
|--------|------------|---------|
|`calw` / `calb`|kalibratie op wit / op zwart (zie [kalibratie](#kalibratie))||
|`cal`|kalibratiewaarden per sensor tonen||
|`start` / `stop`|rijden / stoppen||
|`kp=` `ki=` `kd=`|PID-parameters|0,015 / 0 / 0,20|
|`vs=`|snelheid op rechte stukken (%)|40|
|`vc=`|snelheid in bochten (%)|25|
|`max=` / `min=`|maximale motorsturing / minimale sturing waarbij de motor nog draait (%). Met `max=90` krijgen de 6 V-motoren op een volle batterij ± 7,6 V; `max=70` houdt ze rond 6 V|90 / 45|
|`acc=` / `brk=`|hoe snel de robot versnelt / afremt (%/s, 0 = meteen)|150 / 0|
|`es=` / `ec=`|afwijking waaronder het een recht stuk is / waarboven het een bocht is|500 / 1200|
|`st=`|hoe lang (ms) de lijn recht moet zijn voor de robot versnelt|150|
|`ed=`|hoe snel de afwijking mag veranderen voor het een bocht wordt|50|
|`lost=`|na hoeveel ms zonder lijn de robot stopt|150|
|`cross=`|hoe lang (ms) de robot rechtdoor rijdt na een kruispunt|60|
|`floor=`|sensorwaarden onder deze grens worden genegeerd (ruis)|450|
|`dir=0/1`|stuurrichting omdraaien|0|
|`laps=`|stoppen na zoveel rondes (0 = niet stoppen)|0|
|`len=`|lengte van het parcours in mm, voor de snelheid in m/s|4144|
|`cmin=`|minimale tijd (ms) tussen twee kruispunten|500|
|`log`|alle rondes met parameters en spanning, als CSV||
|`sum`|samenvatting per run, als CSV||
|`clr`|logboek wissen||
|`bat`|batterijspanning tonen||
|`vcal=7.57`|batterijmeting ijken met de spanning die je met een multimeter meet||
|`vcomp=0/1`|spanningscompensatie: de robot rijdt even snel bij een volle en een lege batterij|0|
|`vwarn=` / `vcut=`|spanning voor de waarschuwing / voor het stoppen (V)|7,0 / 6,6|
|`tel=0/1`|tijdens het rijden elke 100 ms positie, snelheid en spanning sturen|0|
|`save`|instellingen bewaren||
|`reset`|alles terug naar de standaardwaarden (nog niet bewaard)||
|`?`|alle instellingen tonen, ook de batterij, de decay (slow = actief remmen) en of de robot gekalibreerd is||

* Instellingen veranderen kan enkel als de robot stilstaat. Tijdens het rijden werken alleen `stop`, `bat` en `tel=`.
* Een gewijzigde instelling is pas bewaard na `save`. De kalibratie en het logboek worden automatisch bewaard.
* De CSV van `log` en `sum` gebruikt `;` en een decimale komma: rechtstreeks te plakken in Excel.

### kalibratie
De sensoren zien wit en zwart niet allemaal even sterk. Bij de kalibratie onthoudt de robot per sensor de waarde op wit en op zwart, zodat alle sensoren daarna gelijk reageren (0 = wit, 1000 = zwart).

1. Zet de robot zo dat **alle sensoren op wit** staan en typ `calw`.
2. Zet de robot zo dat **alle sensoren op zwart** staan en typ `calb`.
3. De robot toont per sensor de waarde op wit, op zwart en het verschil. Staat er `LAAG!`, dan is het verschil te klein: controleer de hoogte van de sensor en kalibreer opnieuw.

* Tijdens het kalibreren brandt de led geel.
* Sensor 6 is defect. Zijn waarde wordt berekend uit sensor 5 en 7 (`(ingevuld)` in de tabel).
* Zonder kalibratie start de robot niet (`Eerst kalibreren: calw en calb.`) en knippert de led rood.
* Opnieuw kalibreren is nodig bij een ander parcours, andere verlichting of als de hoogte van de glijder veranderd is.

### settings
De robot rijdt stabiel met volgende parameters (getest, gemiddeld ± 0,55 m/s):

|parameter|waarde|
|---------|------|
|`kp` / `kd`|0,056 / 0,7|
|`vs` / `vc`|60 % / 45 %|
|`min`|60 %|
|`ed`|30|
|`ec`|900|
|`acc` / `brk`|300 %/s / 0|

De andere parameters staan op hun standaardwaarde (zie de tabel bij [commando's](#commandos)). De cyclustijd is 2000 µs (vast in de code).

Instellen: stuur elke regel apart en bewaar daarna met `save`:

```
kp=0.056
kd=0.7
vs=60
vc=45
min=60
ed=30
ec=900
acc=300
brk=0
save
```

### start/stop button
* **S2: start/stop.** Eén druk = starten, nog een druk = stoppen. Starten en stoppen kan ook met de commando's `start` en `stop`.
* **S1: aan/uit-schakelaar** van de batterij.
* De robot start niet als hij niet gekalibreerd is, als er geen batterij is (enkel USB: `Zet S1 aan`) of als de batterij te laag is.
* De robot stopt vanzelf als hij de lijn kwijt is, als de batterij leeg is of als het aantal rondes (`laps=`) bereikt is.

### statusled
De RGB-led op de Nano ESP32 toont wat de robot doet:

|kleur|betekenis|
|-----|---------|
|blauw|klaar om te starten|
|rood/blauw knipperend|klaar, maar batterij bijna leeg|
|rood knipperend|niet gekalibreerd|
|geel|bezig met kalibreren|
|groen|rijden in een bocht|
|cyaan (groen + blauw)|rijden op een recht stuk|
|paars (rood + blauw)|kruispunt|
|rood|gestopt: lijn kwijt|

### rondetijden
De robot meet zelf zijn rondetijden met de kruispunten op het parcours:
1. Het eerste kruispunt start de klok (`Klok gestart`).
2. Het volgende kruispunt geeft de tussentijd (split).
3. Het kruispunt daarna sluit de ronde af: `Run 1 ronde 1: … s (split … s) … m/s … V`. De snelste ronde krijgt `BEST`.

Stel met `len=` de lengte van het parcours in (mm) voor een juiste snelheid in m/s.
