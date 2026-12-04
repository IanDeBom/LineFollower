# basis programma

[basis/basis.ino](basis/basis.ino): basisprogramma voor de Arduino Nano ESP32, met dezelfde aansluitingen als de lijnvolger (zie [schema](../../technische%20tekeningen/elektronisch%20prototype/readme.md)).

volgende zaken werken samen in dit template project  

* instelbare parameters mbv. commando's 
  * cyclus tijd (`set cycle <µs>`)
  * debug on/off (`debug on`, `debug off`)
  * start/stop (`start`, `stop`)
* parameters worden opgeslagen in het flashgeheugen (Preferences, de EEPROM van de ESP32): na het uitschakelen blijven ze behouden
* start/stop kan ook geactiveerd worden mbv. een externe interrupt: drukknop op D10 naar GND, `attachInterrupt` op de dalende flank, ontdendering van 200 ms
* draadloze communicatie via de ingebouwde bluetooth (BLE) van de Nano ESP32, en via USB

Met behulp van de cyclus kan je bvb. een knipperende led programmeren: als het programma loopt, knippert de ingebouwde led (D13) ± 1 keer per seconde.

## uploaden

1. Arduino IDE: installeer het board package **Arduino ESP32 Boards**.
2. Board **Arduino Nano ESP32**, juiste poort, **Upload**. Er zijn geen extra bibliotheken nodig.
3. Zet S1 uit zolang de USB-kabel aangesloten is (zie [gebruiksaanwijzing](../../gebruiksaanwijzing/readme.md#verbinding-maken)).

## testen

1. Verbind met **Lijnvolger basis** in de app **Bluefruit Connect** (UART), of open de seriële monitor op 115200 baud (regeleinde **Newline**).
2. `?` toont de cyclustijd, debug en de rekentijd van één cyclus.
3. `start` of druk op de knop: de led knippert. `stop` of nog eens drukken: de led stopt.
4. `set cycle 10000`: de cyclus wordt 10 ms. Herstart de Nano: met `?` zie je dat de waarde bewaard is.
5. `debug on`: elke seconde komt de status binnen (loopt/gestopt, aantal cycli, rekentijd).

|commando|wat doet het|
|--------|------------|
|`start` / `stop`|starten / stoppen|
|`debug on` / `debug off`|elke seconde de status sturen, aan of uit (wordt bewaard)|
|`set cycle 5000`|cyclustijd in µs (1000 … 100000, wordt bewaard)|
|`?`|alle instellingen en de rekentijd tonen|
