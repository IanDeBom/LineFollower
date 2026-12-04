// =====================================================================
//  Basisprogramma lijnvolger – Arduino Nano ESP32
//
//  Wat zit erin:
//   * vaste cyclus (micros) met meting van de rekentijd
//   * instelbare parameters via commando's (cyclus, debug, start/stop)
//   * parameters bewaard in het flashgeheugen (Preferences = EEPROM van de ESP32)
//   * start/stop via een externe interrupt op D10 (drukknop naar GND)
//   * draadloze communicatie via bluetooth (BLE, Nordic UART) + USB (115200)
//
//  Demo: als de robot "loopt", knippert de ingebouwde led (D13) en telt
//  het programma de cycli. Zo zie je dat cyclus, start/stop en commando's werken.
//
//  Commando's (bluetooth via Bluefruit Connect -> UART, of seriële monitor):
//   start           starten
//   stop            stoppen
//   debug on / off  elke seconde de status sturen
//   set cycle <µs>  cyclustijd instellen (1000 .. 100000), wordt bewaard
//   ?               alle instellingen tonen
// =====================================================================

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Preferences.h>

// ---------------- pinnen ----------------
const int START_BTN = D10;          // drukknop naar GND, INPUT_PULLUP
const int LED       = LED_BUILTIN;  // D13

// ---------------- parameters (bewaard) ----------------
struct Params {
  unsigned long cycleUs;
  bool debug;
};
Params params = {5000, false};
Preferences prefs;

// ---------------- toestand ----------------
volatile bool running = false;
volatile bool buttonFlag = false;
volatile unsigned long lastIsr = 0;
unsigned long calculationTime = 0;
unsigned long cycles = 0;

// ---------------- BLE (Nordic UART) ----------------
#define NUS_SERVICE "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_RX      "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_TX      "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"
BLECharacteristic *txChar;
bool bleConnected = false;
volatile bool cmdReady = false;
String pendingCmd = "";

class ServerCB : public BLEServerCallbacks {
  void onConnect(BLEServer *s) override    { bleConnected = true; }
  void onDisconnect(BLEServer *s) override { bleConnected = false; s->getAdvertising()->start(); }
};

class RxCB : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *c) override {
    String data = c->getValue().c_str();
    data.trim();
    if (data.length() && !cmdReady) { pendingCmd = data; cmdReady = true; }
  }
};

void setupBLE() {
  BLEDevice::init("Lijnvolger basis");
  BLEServer *server = BLEDevice::createServer();
  server->setCallbacks(new ServerCB());
  BLEService *svc = server->createService(NUS_SERVICE);
  txChar = svc->createCharacteristic(NUS_TX, BLECharacteristic::PROPERTY_NOTIFY);
  txChar->addDescriptor(new BLE2902());
  BLECharacteristic *rx = svc->createCharacteristic(
      NUS_RX, BLECharacteristic::PROPERTY_WRITE | BLECharacteristic::PROPERTY_WRITE_NR);
  rx->setCallbacks(new RxCB());
  svc->start();
  BLEAdvertising *adv = BLEDevice::getAdvertising();
  adv->addServiceUUID(NUS_SERVICE);
  adv->setScanResponse(true);
  adv->start();
}

// antwoord naar USB en (indien verbonden) bluetooth, in stukjes van 20 bytes
void send(const String &msg) {
  Serial.println(msg);
  if (!bleConnected) return;
  String s = msg + "\n";
  for (unsigned int i = 0; i < s.length(); i += 20) {
    String part = s.substring(i, i + 20);
    txChar->setValue(part.c_str());
    txChar->notify();
    delay(5);
  }
}

// ---------------- opslag ----------------
void saveParams() {
  prefs.begin("basis", false);
  prefs.putBytes("p", &params, sizeof(params));
  prefs.end();
}

void loadParams() {
  prefs.begin("basis", true);
  if (prefs.getBytesLength("p") == sizeof(params)) prefs.getBytes("p", &params, sizeof(params));
  prefs.end();
  params.cycleUs = constrain(params.cycleUs, 1000UL, 100000UL);
}

// ---------------- interrupt start/stop ----------------
void IRAM_ATTR onButton() {
  unsigned long now = millis();
  if (now - lastIsr < 200) return;    // ontdendering 200 ms
  lastIsr = now;
  running = !running;
  buttonFlag = true;
}

// ---------------- commando's ----------------
void showParams() {
  send("cycle=" + String(params.cycleUs) + " us | debug=" + String(params.debug ? "on" : "off") +
       " | " + String(running ? "loopt" : "gestopt"));
  send("rekentijd=" + String(calculationTime) + " us");
}

void handleCommand(String cmd) {
  cmd.trim(); cmd.toLowerCase();
  if (!cmd.length()) return;

  if (cmd == "start")          { running = true;  send("gestart"); }
  else if (cmd == "stop")      { running = false; send("gestopt"); }
  else if (cmd == "debug on")  { params.debug = true;  saveParams(); send("debug aan"); }
  else if (cmd == "debug off") { params.debug = false; saveParams(); send("debug uit"); }
  else if (cmd.startsWith("set cycle ")) {
    long v = cmd.substring(10).toInt();
    if (v < 1000 || v > 100000) { send("cycle moet tussen 1000 en 100000 us liggen"); return; }
    params.cycleUs = v;
    saveParams();
    send("cycle = " + String(params.cycleUs) + " us (bewaard)");
  }
  else if (cmd == "?" || cmd == "debug") showParams();
  else send("onbekend commando: " + cmd);
}

// ---------------- setup / loop ----------------
void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(START_BTN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(START_BTN), onButton, FALLING);

  loadParams();
  setupBLE();
  delay(500);
  send("Basisprogramma klaar. Typ ? voor de instellingen.");
  showParams();
}

void loop() {
  // commando's: niet-blokkerend, enkel als er iets binnen is
  if (cmdReady) { String c = pendingCmd; cmdReady = false; handleCommand(c); }
  if (Serial.available()) handleCommand(Serial.readStringUntil('\n'));

  if (buttonFlag) { buttonFlag = false; send(running ? "gestart (knop)" : "gestopt (knop)"); }

  // vaste cyclus
  static unsigned long previous = 0;
  unsigned long now = micros();
  if (now - previous >= params.cycleUs) {
    previous = now;
    unsigned long start = micros();

    // ---- hier komt later de regeling van de lijnvolger ----
    if (running) {
      cycles++;
      unsigned long perSecond = 1000000UL / params.cycleUs;
      if (cycles % (perSecond / 2 + 1) == 0) digitalWrite(LED, !digitalRead(LED));   // ± 1 Hz knipperen
    } else {
      digitalWrite(LED, LOW);
    }
    // --------------------------------------------------------

    calculationTime = micros() - start;
  }

  // debug: elke seconde de status
  static unsigned long lastDebug = 0;
  if (params.debug && millis() - lastDebug >= 1000) {
    lastDebug = millis();
    send(String(running ? "loopt" : "gestopt") + " | cycli=" + String(cycles) +
         " | rekentijd=" + String(calculationTime) + " us");
  }
}
