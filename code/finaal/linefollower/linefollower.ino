// =====================================================================
//  Lijnvolger Plan B – volledig programma v8
//  + slow decay (actief remmen) op de DRV8833 -> strakker in bochten
//  + batterijmeting (deler 20k/10k op D6) + ijking + LiPo-beveiliging
//  + optionele spanningscompensatie
//  + rondetijdmeting via kruispuntdetectie (vliegende ronde + tussentijd)
//  + logboek van alle rondes MET parameters en spanning, bewaard in flash
//  + CSV-export (Excel BE: ; en decimale komma) + samenvatting per run
//  + niet-blokkerende BLE-uitvoer
//  + versnellen op rechte stukken, remmen voor/in bochten
//  + dode-zonecompensatie + kruispuntdetectie + veilige stop
//  Arduino Nano ESP32 + Pololu DRV8833 (#2130) + QTR-8A
//
//  Pinnen:
//   QTR OUT1..OUT8 -> A0..A7   | QTR VCC -> 3V3 | LEDON -> D7
//   D2 -> AIN1, D3 -> AIN2  => linkermotor  (AOUT)
//   D4 -> BIN2, D5 -> BIN1  => rechtermotor (BOUT)
//   D10 -> startknop naar GND (INPUT_PULLUP)
//   D6  -> batterijdeler: VIN-lijn - 20k - D6 - 10k - GND
//
//  Commando's (BLE "Bluefruit Connect" UART of Serial 115200):
//   Kalibratie : calw / calb / cal
//   PID        : kp= ki= kd=
//   Snelheid   : vs= vc= max= min= acc= brk=
//   Herkenning : es= ec= st= ed=
//   Overig     : lost= cross= floor= dir=0/1
//   Rondes     : laps= len= cmin=
//   Meting     : log  sum  clr
//   Batterij   : bat  vcal=<multimeter V>  vcomp=0/1  vwarn=<V>  vcut=<V>
//   Algemeen   : tel=0/1  start  stop  save  reset  ?
// =====================================================================

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <Preferences.h>

// ---------------- vaste instellingen ----------------
const bool  SLOW_DECAY    = true;     // true = actief remmen, false = uitbollen (oud gedrag)
const bool  S6_DEFECT     = true;
const bool  INVERT_LINKS  = false;
const bool  INVERT_RECHTS = true;
const int   LOOP_US       = 2000;     // 500 Hz regellus
const int   BLACK_LEVEL   = 700;
const int   CROSS_COUNT   = 6;
const int   LOG_MAX       = 60;
const float DIV_FACTOR    = (20.0 + 10.0) / 10.0;   // R1 = 20k boven, R2 = 10k onder
const float V_NOM_MV      = 7400.0;
const int   NO_BAT_MV     = 3000;
const unsigned long LOW_BAT_MS = 2000;

// ---------------- pinnen ----------------
const int sensorPins[8] = {A0, A1, A2, A3, A4, A5, A6, A7};
const int LEDON_PIN = D7;
const int START_BTN = D10;
const int BAT_PIN   = D6;
const int AIN1 = D2, AIN2 = D3;      // links
const int BIN2 = D4, BIN1 = D5;      // rechts

// ---------------- instelbare waarden ----------------
struct Settings {
  float kp, ki, kd;
  int   vStraight;
  int   vCurve;
  int   maxPct;
  int   minPct;
  int   errStraight;
  int   errCurve;
  int   straightMs;
  int   errRate;
  int   accPct;
  int   brkPct;
  int   lostMs;
  int   crossMs;
  int   noiseFloor;
  bool  dirInvert;
  int   laps;
  int   trackLen;
  int   cMinMs;
  float vcal;
  bool  vComp;
  int   vWarnMv;
  int   vCutMv;
};
const Settings DEFAULTS = {
  0.015, 0.0, 0.20,      // kp ki kd
  40, 25,                // vs vc
  90, 45,                // max min
  500, 1200, 150, 50,    // es ec st ed
  150, 0,                // acc brk
  150, 60, 450, false,   // lost cross floor dir
  0, 4144, 500,          // laps len cmin
  1.0, false, 7000, 6600 // vcal vcomp vwarn vcut
};
Settings cfg = DEFAULTS;

int  calWhite[8], calBlack[8];
bool calWhiteOk = false, calBlackOk = false;

// ---------------- rondelogboek ----------------
struct LapRec {
  uint16_t run, lap;
  uint32_t lapMs, splitMs;
  float    kp, ki, kd;
  int16_t  vs, vc, acc, brk, es, ec, st, ed;
  uint16_t vbatMv;
  uint8_t  vcomp;
};
LapRec   lapLog[LOG_MAX];
int      logCount = 0;
uint16_t runId = 0;

// ---------------- toestand ----------------
enum State { IDLE, RUNNING, LOST, NOT_CAL };
State state = NOT_CAL;
enum Mode { CURVE, STRAIGHT };
Mode mode = CURVE;

int   raw[8], norm[8];
int   linePos = 3500;
int   blackCount = 0;
bool  lineSeen = false;
bool  atCrossing = false;
unsigned long crossUntil = 0;
float integral = 0, lastError = 0;
float effBase = 0;
unsigned long straightSince = 0;
unsigned long lostSince = 0;
int   outL = 0, outR = 0;
bool  telemetry = false;

unsigned long runStart = 0;
unsigned long lastCrossMs = 0;
unsigned long lapStart = 0;
unsigned long curSplit = 0;
bool  halfDone = false;
int   lapsDone = 0;
unsigned long bestLap = 0;

float vbatMv = 0;
unsigned long lowSince = 0;
bool  warnedThisRun = false;
float minVRun = 0;

Preferences prefs;

void stopRun(const char *reason, bool lost = false);

// ---------------- BLE (niet-blokkerend) ----------------
#define NUS_SERVICE "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_RX      "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_TX      "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"
BLECharacteristic *txChar;
bool bleConnected = false;
volatile bool cmdReady = false;
String pendingCmd = "";
String txBuf = "";

void send(const String &msg) {
  Serial.println(msg);
  if (!bleConnected) return;
  txBuf += msg + "\n";
  if (txBuf.length() > 8000) txBuf.remove(0, txBuf.length() - 8000);
}

void pumpBle() {
  static unsigned long last = 0;
  if (!bleConnected) { txBuf = ""; return; }
  if (!txBuf.length() || millis() - last < 8) return;
  last = millis();
  int n = min(20, (int)txBuf.length());
  String part = txBuf.substring(0, n);
  txChar->setValue(part.c_str());
  txChar->notify();
  txBuf.remove(0, n);
}

void flushBle() {
  unsigned long t0 = millis();
  while (bleConnected && txBuf.length() && millis() - t0 < 3000) { pumpBle(); delay(1); }
}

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
  BLEDevice::init("Lijnvolger");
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

// ---------------- batterij ----------------
float readBatRawMv(int samples) {
  long sum = 0;
  for (int i = 0; i < samples; i++) sum += analogReadMilliVolts(BAT_PIN);
  return (float)sum / samples * DIV_FACTOR;
}

bool batPresent() { return vbatMv > NO_BAT_MV; }

void updateBattery() {
  static unsigned long last = 0;
  if (millis() - last < 10) return;
  last = millis();
  float mv = readBatRawMv(4) * cfg.vcal;
  vbatMv = 0.95 * vbatMv + 0.05 * mv;

  if (state == RUNNING) {
    if (vbatMv < minVRun) minVRun = vbatMv;
    if (vbatMv < cfg.vWarnMv && !warnedThisRun) {
      warnedThisRun = true;
      send("LET OP: batterij " + String(vbatMv / 1000.0, 2) + " V");
    }
    if (vbatMv < cfg.vCutMv) {
      if (lowSince == 0) lowSince = millis();
      if (millis() - lowSince > LOW_BAT_MS) { lowSince = 0; stopRun("batterij leeg"); }
    } else {
      lowSince = 0;
    }
  }
}

String batText() {
  if (!batPresent()) return "geen batterij (USB)";
  float cell = vbatMv / 2000.0;
  int pct = constrain((int)((cell - 3.3) / (4.2 - 3.3) * 100), 0, 100);
  String s = String(vbatMv / 1000.0, 2) + " V (" + String(cell, 2) + " V/cel, ~" + String(pct) + "%)";
  if (vbatMv < cfg.vCutMv)       s += " LEEG - laden!";
  else if (vbatMv < cfg.vWarnMv) s += " bijna leeg";
  return s;
}

// ---------------- LED ----------------
void setStatus(bool r, bool g, bool b) {
  digitalWrite(LED_RED,   r ? LOW : HIGH);
  digitalWrite(LED_GREEN, g ? LOW : HIGH);
  digitalWrite(LED_BLUE,  b ? LOW : HIGH);
}

void updateLed() {
  bool blink = (millis() / 300) % 2;
  bool low = batPresent() && vbatMv < cfg.vWarnMv;
  switch (state) {
    case IDLE:
      if (low) setStatus(blink, 0, !blink);
      else     setStatus(0, 0, 1);
      break;
    case RUNNING:
      if (atCrossing)            setStatus(1, 0, 1);
      else if (mode == STRAIGHT) setStatus(0, 1, 1);
      else                       setStatus(0, 1, 0);
      break;
    case LOST:    setStatus(1, 0, 0); break;
    case NOT_CAL: setStatus(blink, 0, 0); break;
  }
}

// ---------------- motoren ----------------
void motor(int in1, int in2, int pwm) {
  pwm = constrain(pwm, -255, 255);
  if (SLOW_DECAY) {
    // slow decay: tijdens PWM-uit-tijd worden de motorpolen kortgesloten (actief remmen)
    // pwm = 0 -> beide hoog -> motor remt
    if (pwm >= 0) { analogWrite(in1, 255);       analogWrite(in2, 255 - pwm); }
    else          { analogWrite(in1, 255 + pwm); analogWrite(in2, 255); }
  } else {
    // fast decay: tijdens PWM-uit-tijd bolt de motor uit
    if (pwm >= 0) { analogWrite(in1, pwm); analogWrite(in2, 0); }
    else          { analogWrite(in1, 0);   analogWrite(in2, -pwm); }
  }
}

float applyDeadband(float pct) {
  if (fabs(pct) < 2.0) return 0;
  float mag = cfg.minPct + fabs(pct) * (100.0 - cfg.minPct) / 100.0;
  if (cfg.vComp && batPresent()) mag *= V_NOM_MV / vbatMv;
  mag = min(mag, (float)cfg.maxPct);
  return pct > 0 ? mag : -mag;
}

void drive(float leftCmd, float rightCmd) {
  leftCmd  = constrain(leftCmd,  -100, 100);
  rightCmd = constrain(rightCmd, -100, 100);
  float l = applyDeadband(leftCmd);
  float r = applyDeadband(rightCmd);
  outL = (int)(l * 255 / 100);
  outR = (int)(r * 255 / 100);
  motor(AIN1, AIN2, INVERT_LINKS  ? -outL : outL);
  motor(BIN1, BIN2, INVERT_RECHTS ? -outR : outR);
}

void stopMotors() { outL = outR = 0; motor(AIN1, AIN2, 0); motor(BIN1, BIN2, 0); }

// ---------------- snelheidsprofiel ----------------
void updateSpeed(float absError, float absRate) {
  unsigned long now = millis();
  if (absError > cfg.errCurve || absRate > cfg.errRate) {
    mode = CURVE;
    straightSince = 0;
  } else if (absError < cfg.errStraight) {
    if (straightSince == 0) straightSince = now;
    if (now - straightSince >= (unsigned long)cfg.straightMs) mode = STRAIGHT;
  } else {
    straightSince = 0;
  }

  float target = (mode == STRAIGHT) ? cfg.vStraight : cfg.vCurve;
  float dt = LOOP_US / 1000000.0;
  if (target < effBase) {
    if (cfg.brkPct <= 0) effBase = target;
    else effBase = max(target, effBase - cfg.brkPct * dt);
  } else {
    if (cfg.accPct <= 0) effBase = target;
    else effBase = min(target, effBase + cfg.accPct * dt);
  }
}

// ---------------- opslag ----------------
void saveSettings() {
  prefs.begin("lv2", false);
  prefs.putBytes("cfg7", &cfg, sizeof(cfg));
  prefs.end();
  send("Instellingen opgeslagen.");
}

void saveCalibration() {
  prefs.begin("lv2", false);
  prefs.putBytes("white", calWhite, sizeof(calWhite));
  prefs.putBytes("black", calBlack, sizeof(calBlack));
  prefs.putBool("wok", calWhiteOk);
  prefs.putBool("bok", calBlackOk);
  prefs.end();
}

void saveLog() {
  prefs.begin("lv2", false);
  prefs.putInt("logn7", logCount);
  prefs.putUShort("run", runId);
  if (logCount > 0) prefs.putBytes("log7", lapLog, sizeof(LapRec) * logCount);
  else prefs.remove("log7");
  prefs.end();
}

void loadAll() {
  prefs.begin("lv2", true);
  if (prefs.getBytesLength("cfg7") == sizeof(cfg)) prefs.getBytes("cfg7", &cfg, sizeof(cfg));
  calWhiteOk = prefs.getBool("wok", false);
  calBlackOk = prefs.getBool("bok", false);
  if (calWhiteOk) prefs.getBytes("white", calWhite, sizeof(calWhite));
  if (calBlackOk) prefs.getBytes("black", calBlack, sizeof(calBlack));
  runId = prefs.getUShort("run", 0);
  logCount = constrain(prefs.getInt("logn7", 0), 0, LOG_MAX);
  if (logCount > 0 && prefs.getBytesLength("log7") == sizeof(LapRec) * logCount)
    prefs.getBytes("log7", lapLog, sizeof(LapRec) * logCount);
  else logCount = 0;
  prefs.end();
  if (cfg.vcal < 0.7 || cfg.vcal > 1.3) cfg.vcal = 1.0;
}

bool isCalibrated() { return calWhiteOk && calBlackOk; }

// ---------------- sensoren ----------------
void readRaw() {
  for (int i = 0; i < 8; i++) raw[i] = analogRead(sensorPins[i]);
}

void averageRaw(int *dest) {
  long sum[8] = {0};
  const int N = 64;
  for (int n = 0; n < N; n++) {
    readRaw();
    for (int i = 0; i < 8; i++) sum[i] += raw[i];
    delay(2);
  }
  for (int i = 0; i < 8; i++) dest[i] = sum[i] / N;
}

void showCalibration() {
  send("Sensor  wit  zwart  bereik");
  for (int i = 0; i < 8; i++) {
    int r = calBlack[i] - calWhite[i];
    String s = "S" + String(i + 1) + "  " + String(calWhite[i]) + "  " + String(calBlack[i]) + "  " + String(r);
    if (i == 5 && S6_DEFECT) s += " (ingevuld)";
    else if (isCalibrated() && r < 800) s += " LAAG!";
    send(s);
  }
}

void calibrateWhite() {
  stopMotors(); setStatus(1, 1, 0);
  send("Wit kalibreren... (alle sensoren op wit)");
  averageRaw(calWhite);
  calWhiteOk = true;
  saveCalibration();
  send("Wit klaar.");
  if (isCalibrated()) { showCalibration(); state = IDLE; }
  else send("Nu zwart: alle sensoren op zwart en stuur 'calb'.");
}

void calibrateBlack() {
  stopMotors(); setStatus(1, 1, 0);
  send("Zwart kalibreren... (alle sensoren op zwart)");
  averageRaw(calBlack);
  calBlackOk = true;
  saveCalibration();
  send("Zwart klaar.");
  if (isCalibrated()) { showCalibration(); state = IDLE; }
  else send("Nu wit: alle sensoren op wit en stuur 'calw'.");
}

void computeLine() {
  readRaw();
  for (int i = 0; i < 8; i++) {
    int range = calBlack[i] - calWhite[i];
    int v = (range > 50) ? (long)(raw[i] - calWhite[i]) * 1000 / range : 0;
    norm[i] = constrain(v, 0, 1000);
  }
  if (S6_DEFECT) norm[5] = (norm[4] + norm[6]) / 2;

  blackCount = 0;
  long weighted = 0, total = 0;
  for (int i = 0; i < 8; i++) {
    if (norm[i] > BLACK_LEVEL) blackCount++;
    int v = norm[i] - cfg.noiseFloor;
    if (v <= 0) continue;
    weighted += (long)v * (i * 1000);
    total += v;
  }
  lineSeen = (blackCount > 0);

  if (blackCount >= CROSS_COUNT) return;
  if (lineSeen && total > 0) linePos = weighted / total;
  else                       linePos = (linePos < 3500) ? 0 : 7000;
}

// ---------------- tijdmeting ----------------
String dec(float v, int d) {
  String s = String(v, d);
  s.replace('.', ',');
  return s;
}

void addLap(unsigned long lapMs, unsigned long splitMs) {
  if (logCount >= LOG_MAX) {
    memmove(&lapLog[0], &lapLog[1], sizeof(LapRec) * (LOG_MAX - 1));
    logCount = LOG_MAX - 1;
  }
  LapRec &r = lapLog[logCount++];
  r.run = runId; r.lap = lapsDone;
  r.lapMs = lapMs; r.splitMs = splitMs;
  r.kp = cfg.kp; r.ki = cfg.ki; r.kd = cfg.kd;
  r.vs = cfg.vStraight; r.vc = cfg.vCurve;
  r.acc = cfg.accPct; r.brk = cfg.brkPct;
  r.es = cfg.errStraight; r.ec = cfg.errCurve;
  r.st = cfg.straightMs; r.ed = cfg.errRate;
  r.vbatMv = (uint16_t)vbatMv;
  r.vcomp = cfg.vComp ? 1 : 0;
}

bool onCrossing(unsigned long tMs) {
  if (lastCrossMs && tMs - lastCrossMs < (unsigned long)cfg.cMinMs) return false;
  lastCrossMs = tMs;

  if (lapStart == 0) {
    lapStart = tMs; halfDone = false;
    send("Klok gestart");
    return true;
  }
  if (!halfDone) {
    curSplit = tMs - lapStart;
    halfDone = true;
    return true;
  }

  unsigned long lapMs = tMs - lapStart;
  lapsDone++;
  addLap(lapMs, curSplit);
  bool best = (bestLap == 0 || lapMs < bestLap);
  if (best) bestLap = lapMs;
  float mps = (float)cfg.trackLen / lapMs;
  send("Run " + String(runId) + " ronde " + String(lapsDone) + ": " +
       String(lapMs / 1000.0, 3) + " s (split " + String(curSplit / 1000.0, 3) + ") " +
       String(mps, 2) + " m/s " + String(vbatMv / 1000.0, 2) + " V" + (best ? " BEST" : ""));

  lapStart = tMs; halfDone = false;

  if (cfg.laps > 0 && lapsDone >= cfg.laps) stopRun("rondes klaar");
  return true;
}

bool runStats(uint16_t run, int &n, unsigned long &best, unsigned long &worst,
              float &avg, float &avgV, int &first) {
  n = 0; best = 0; worst = 0; avg = 0; avgV = 0; first = -1;
  for (int i = 0; i < logCount; i++) {
    if (lapLog[i].run != run) continue;
    if (first < 0) first = i;
    unsigned long t = lapLog[i].lapMs;
    if (n == 0 || t < best)  best = t;
    if (n == 0 || t > worst) worst = t;
    avg += t; avgV += lapLog[i].vbatMv; n++;
  }
  if (n) { avg /= n; avgV /= n; }
  return n > 0;
}

void printLog() {
  if (!logCount) { send("Logboek leeg."); return; }
  send("run;ronde;tijd_s;split_s;m/s;vbat_V;vcomp;kp;ki;kd;vs;vc;acc;brk;es;ec;st;ed");
  for (int i = 0; i < logCount; i++) {
    LapRec &r = lapLog[i];
    send(String(r.run) + ";" + String(r.lap) + ";" + dec(r.lapMs / 1000.0, 3) + ";" +
         dec(r.splitMs / 1000.0, 3) + ";" + dec((float)cfg.trackLen / r.lapMs, 3) + ";" +
         dec(r.vbatMv / 1000.0, 2) + ";" + String(r.vcomp) + ";" +
         dec(r.kp, 4) + ";" + dec(r.ki, 5) + ";" + dec(r.kd, 3) + ";" +
         String(r.vs) + ";" + String(r.vc) + ";" + String(r.acc) + ";" + String(r.brk) + ";" +
         String(r.es) + ";" + String(r.ec) + ";" + String(r.st) + ";" + String(r.ed));
  }
}

void printSummary() {
  if (!logCount) { send("Logboek leeg."); return; }
  send("run;rondes;beste_s;gem_s;spreiding_s;gem_V;vcomp;kp;kd;vs;vc");
  uint16_t lastRun = 0xFFFF;
  for (int i = 0; i < logCount; i++) {
    if (lapLog[i].run == lastRun) continue;
    lastRun = lapLog[i].run;
    int n, first; unsigned long best, worst; float avg, avgV;
    runStats(lastRun, n, best, worst, avg, avgV, first);
    LapRec &r = lapLog[first];
    send(String(lastRun) + ";" + String(n) + ";" + dec(best / 1000.0, 3) + ";" +
         dec(avg / 1000.0, 3) + ";" + dec((worst - best) / 1000.0, 3) + ";" +
         dec(avgV / 1000.0, 2) + ";" + String(r.vcomp) + ";" +
         dec(r.kp, 4) + ";" + dec(r.kd, 3) + ";" + String(r.vs) + ";" + String(r.vc));
  }
}

// ---------------- rijden ----------------
void startRun() {
  if (!isCalibrated()) { send("Eerst kalibreren: calw en calb."); state = NOT_CAL; return; }
  if (!batPresent())   { send("Geen batterij gedetecteerd (enkel USB?). Zet S1 aan."); return; }
  if (vbatMv < cfg.vCutMv) { send("Batterij te laag: " + batText()); return; }

  integral = 0; lastError = 0; lostSince = 0;
  atCrossing = false; crossUntil = 0;
  effBase = 0; mode = CURVE; straightSince = 0;
  lastCrossMs = 0; lapStart = 0; halfDone = false; curSplit = 0;
  lapsDone = 0; bestLap = 0;
  lowSince = 0; warnedThisRun = false; minVRun = vbatMv;
  runId++;
  runStart = millis();
  state = RUNNING;
  send("START run " + String(runId) + " | " + String(vbatMv / 1000.0, 2) + " V" +
       (cfg.vComp ? " (compensatie aan)" : "") + (SLOW_DECAY ? " | slow decay" : " | fast decay"));
}

void stopRun(const char *reason, bool lost) {
  stopMotors();
  state = lost ? LOST : IDLE;
  atCrossing = false;
  effBase = 0;
  send(String("STOP: ") + reason + " | " + String((millis() - runStart) / 1000.0, 1) +
       " s | min " + String(minVRun / 1000.0, 2) + " V");

  int n, first; unsigned long best, worst; float avg, avgV;
  if (runStats(runId, n, best, worst, avg, avgV, first)) {
    send("Run " + String(runId) + ": " + String(n) + " rondes | beste " + String(best / 1000.0, 3) +
         " s | gem " + String(avg / 1000.0, 3) + " s | spreiding " + String((worst - best) / 1000.0, 3) + " s");
  } else {
    send("Geen volledige ronde gemeten.");
  }
  saveLog();
}

void controlStep() {
  unsigned long tNow = millis();
  computeLine();

  if (blackCount >= CROSS_COUNT) {
    if (!atCrossing) {
      atCrossing = true;
      onCrossing(tNow);
      if (state != RUNNING) return;
    }
    crossUntil = tNow + cfg.crossMs;
    lostSince = 0;
    updateSpeed(0, 0);
    drive(effBase, effBase);
    return;
  }
  if (atCrossing) {
    if (tNow < crossUntil) {
      updateSpeed(0, 0);
      drive(effBase, effBase);
      return;
    }
    atCrossing = false;
  }

  if (!lineSeen) {
    if (lostSince == 0) lostSince = tNow;
    if (tNow - lostSince > (unsigned long)cfg.lostMs) {
      stopRun("lijn kwijt", true);
      lostSince = 0;
      return;
    }
  } else {
    lostSince = 0;
  }

  float error = linePos - 3500;
  if (cfg.dirInvert) error = -error;

  integral += error;
  integral = constrain(integral, -100000, 100000);
  float derivative = error - lastError;
  lastError = error;

  float correction = cfg.kp * error + cfg.ki * integral + cfg.kd * derivative;

  updateSpeed(fabs(error), fabs(derivative));
  drive(effBase + correction, effBase - correction);
}

// ---------------- commando's ----------------
void showAll() {
  send("Kp=" + String(cfg.kp, 4) + " Ki=" + String(cfg.ki, 5) + " Kd=" + String(cfg.kd, 3));
  send("vs=" + String(cfg.vStraight) + " vc=" + String(cfg.vCurve) +
       " min=" + String(cfg.minPct) + " max=" + String(cfg.maxPct));
  send("acc=" + String(cfg.accPct) + " brk=" + String(cfg.brkPct) + " %/s");
  send("es=" + String(cfg.errStraight) + " ec=" + String(cfg.errCurve) +
       " st=" + String(cfg.straightMs) + " ed=" + String(cfg.errRate));
  send("lost=" + String(cfg.lostMs) + " cross=" + String(cfg.crossMs) + " floor=" + String(cfg.noiseFloor));
  send("laps=" + String(cfg.laps) + " len=" + String(cfg.trackLen) + " cmin=" + String(cfg.cMinMs) +
       " dir=" + String(cfg.dirInvert ? 1 : 0));
  send("vcomp=" + String(cfg.vComp ? 1 : 0) + " vwarn=" + String(cfg.vWarnMv / 1000.0, 2) +
       " vcut=" + String(cfg.vCutMv / 1000.0, 2) + " vcal=" + String(cfg.vcal, 4));
  send("bat=" + batText());
  send("decay=" + String(SLOW_DECAY ? "slow (remmen)" : "fast (uitbollen)") +
       " kal=" + String(isCalibrated() ? "ok" : "NEE") + " log=" + String(logCount) + "/" +
       String(LOG_MAX) + " laatste run=" + String(runId));
}

void handleCommand(String cmd) {
  cmd.trim(); cmd.toLowerCase();
  if (!cmd.length()) return;

  if (state == RUNNING && cmd != "stop" && cmd != "tel=0" && cmd != "tel=1" && cmd != "bat") {
    send("Eerst stop (parameters wijzigen tijdens een run maakt de meting ongeldig).");
    return;
  }

  if      (cmd.startsWith("kp="))    cfg.kp = cmd.substring(3).toFloat();
  else if (cmd.startsWith("ki="))    cfg.ki = cmd.substring(3).toFloat();
  else if (cmd.startsWith("kd="))    cfg.kd = cmd.substring(3).toFloat();
  else if (cmd.startsWith("vs="))    cfg.vStraight = constrain(cmd.substring(3).toInt(), 0, 100);
  else if (cmd.startsWith("vc="))    cfg.vCurve    = constrain(cmd.substring(3).toInt(), 0, 100);
  else if (cmd.startsWith("max="))   cfg.maxPct    = constrain(cmd.substring(4).toInt(), 0, 100);
  else if (cmd.startsWith("min="))   cfg.minPct    = constrain(cmd.substring(4).toInt(), 0, 90);
  else if (cmd.startsWith("es="))    cfg.errStraight = constrain(cmd.substring(3).toInt(), 0, 3500);
  else if (cmd.startsWith("ec="))    cfg.errCurve    = constrain(cmd.substring(3).toInt(), 0, 3500);
  else if (cmd.startsWith("st="))    cfg.straightMs  = constrain(cmd.substring(3).toInt(), 0, 2000);
  else if (cmd.startsWith("ed="))    cfg.errRate     = constrain(cmd.substring(3).toInt(), 0, 3500);
  else if (cmd.startsWith("acc="))   cfg.accPct = constrain(cmd.substring(4).toInt(), 0, 5000);
  else if (cmd.startsWith("brk="))   cfg.brkPct = constrain(cmd.substring(4).toInt(), 0, 5000);
  else if (cmd.startsWith("lost="))  cfg.lostMs  = constrain(cmd.substring(5).toInt(), 0, 2000);
  else if (cmd.startsWith("cross=")) cfg.crossMs = constrain(cmd.substring(6).toInt(), 0, 1000);
  else if (cmd.startsWith("floor=")) cfg.noiseFloor = constrain(cmd.substring(6).toInt(), 0, 900);
  else if (cmd.startsWith("dir="))   cfg.dirInvert = cmd.substring(4).toInt() == 1;
  else if (cmd.startsWith("laps="))  cfg.laps     = constrain(cmd.substring(5).toInt(), 0, 100);
  else if (cmd.startsWith("len="))   cfg.trackLen = constrain(cmd.substring(4).toInt(), 100, 50000);
  else if (cmd.startsWith("cmin="))  cfg.cMinMs   = constrain(cmd.substring(5).toInt(), 0, 10000);
  else if (cmd.startsWith("vcomp=")) cfg.vComp = cmd.substring(6).toInt() == 1;
  else if (cmd.startsWith("vwarn=")) cfg.vWarnMv = constrain((int)(cmd.substring(6).toFloat() * 1000), 6000, 8400);
  else if (cmd.startsWith("vcut="))  cfg.vCutMv  = constrain((int)(cmd.substring(5).toFloat() * 1000), 6000, 8000);
  else if (cmd.startsWith("vcal=")) {
    float target = cmd.substring(5).toFloat() * 1000;
    float meas = readBatRawMv(64);
    if (meas < NO_BAT_MV || target < 5000 || target > 9000) { send("vcal mislukt: batterij aan? waarde in V, bv. vcal=7.57"); return; }
    cfg.vcal = constrain(target / meas, 0.7, 1.3);
    vbatMv = meas * cfg.vcal;
    send("Geijkt. Vergeet 'save' niet.");
  }
  else if (cmd == "bat")   { send("Batterij: " + batText()); return; }
  else if (cmd.startsWith("tel="))   { telemetry = cmd.substring(4).toInt() == 1; return; }
  else if (cmd == "calw")  { calibrateWhite(); return; }
  else if (cmd == "calb")  { calibrateBlack(); return; }
  else if (cmd == "cal")   { showCalibration(); return; }
  else if (cmd == "start") { startRun(); return; }
  else if (cmd == "stop")  { if (state == RUNNING) stopRun("commando"); return; }
  else if (cmd == "save")  { saveSettings(); return; }
  else if (cmd == "log")   { printLog(); return; }
  else if (cmd == "sum")   { printSummary(); return; }
  else if (cmd == "clr")   { logCount = 0; runId = 0; saveLog(); send("Logboek gewist."); return; }
  else if (cmd == "reset") { cfg = DEFAULTS; send("Standaardwaarden (nog niet opgeslagen)."); }
  else if (cmd == "?")     { }
  else { send("Onbekend: " + cmd); return; }

  if (cfg.minPct > cfg.maxPct) cfg.minPct = cfg.maxPct;
  if (cfg.errStraight > cfg.errCurve) cfg.errStraight = cfg.errCurve;
  if (cfg.vCutMv > cfg.vWarnMv) cfg.vCutMv = cfg.vWarnMv;
  showAll();
}

bool buttonPressed() {
  static bool last = HIGH;
  static unsigned long lastChange = 0;
  bool now = digitalRead(START_BTN);
  if (now != last && millis() - lastChange > 40) {
    lastChange = millis();
    last = now;
    if (now == LOW) return true;
  }
  return false;
}

// ---------------- setup / loop ----------------
void setup() {
  Serial.begin(115200);
  pinMode(LED_RED, OUTPUT); pinMode(LED_GREEN, OUTPUT); pinMode(LED_BLUE, OUTPUT);
  pinMode(LEDON_PIN, OUTPUT); digitalWrite(LEDON_PIN, HIGH);
  pinMode(START_BTN, INPUT_PULLUP);
  pinMode(AIN1, OUTPUT); pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT); pinMode(BIN2, OUTPUT);
  stopMotors();
  analogReadResolution(12);
  analogSetPinAttenuation(BAT_PIN, ADC_11db);

  loadAll();
  vbatMv = readBatRawMv(64) * cfg.vcal;
  setupBLE();
  state = isCalibrated() ? IDLE : NOT_CAL;
  delay(500);
  send("Lijnvolger v8 klaar. Typ ? voor instellingen.");
  showAll();
}

void loop() {
  if (cmdReady) {
    String c = pendingCmd; cmdReady = false;
    handleCommand(c);
    if (state != RUNNING) flushBle();
  }
  if (Serial.available()) handleCommand(Serial.readStringUntil('\n'));

  if (buttonPressed()) {
    if (state == RUNNING) stopRun("knop");
    else startRun();
  }

  static unsigned long lastLoop = 0;
  if (micros() - lastLoop >= (unsigned long)LOOP_US) {
    lastLoop = micros();
    if (state == RUNNING) controlStep();
    else if (isCalibrated()) computeLine();
  }

  updateBattery();

  static unsigned long lastTel = 0;
  if (telemetry && state == RUNNING && millis() - lastTel > 100) {
    lastTel = millis();
    send(String(mode == STRAIGHT ? "R " : "B ") + "pos=" + String(linePos) +
         " vb=" + String(effBase, 0) + " L=" + String(outL) + " R=" + String(outR) +
         " " + String(vbatMv / 1000.0, 2) + "V" +
         (atCrossing ? " KRUIS" : (lineSeen ? "" : " KWIJT")));
  }

  pumpBle();
  updateLed();
}
