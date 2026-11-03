// Smart Desk Environment Monitor - Version 5
// Sensors: DHT11 (temp/humidity), photoresistor (light)
// Outputs: LCD1602, warning LED, buzzer, serial CSV to a laptop
// Input:   push button cycles LCD screens

#include <DHT.h>
#include <LiquidCrystal.h>

// ---------- Pins ----------
#define DHTPIN    2
#define DHTTYPE   DHT11
#define LEDPIN    3
#define BUZZERPIN 4   // active buzzer
#define BUTTONPIN 5   // wired to GND, uses internal pull-up
#define LIGHTPIN  A0

// ---------- Thresholds (tune these) ----------
const float TEMP_ON  = 28.0;   // alarm on above this
const float TEMP_OFF = 27.0;   // alarm off below this (hysteresis)
const int DARK_MAX   = 200;    // light below this = DARK
const int BRIGHT_MIN = 700;    // light above this = BRIGHT

// ---------- Timing (ms) ----------
const unsigned long SAMPLE_MS   = 2000;  // DHT11 needs >= 1000
const unsigned long DEBOUNCE_MS = 50;
const unsigned long BEEP_MS     = 200;

const int NUM_SCREENS = 3;

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);  // RS, E, D4, D5, D6, D7

// ---------- State ----------
float t = 0, h = 0;
float tMin = 1000, tMax = -1000;
int light = 0;
const char* lightLabel = "------";
bool haveData = false;
bool alarm = false;

int screen = 0;
bool lastButton = HIGH;
unsigned long lastSample = 0;
unsigned long lastPress = 0;
unsigned long beepStart = 0;
bool beeping = false;

void startBeep() {
  digitalWrite(BUZZERPIN, HIGH);
  beeping = true;
  beepStart = millis();
}

// Print text padded to 16 columns so old characters get overwritten
void printRow(int row, const String& text) {
  lcd.setCursor(0, row);
  String s = text;
  while (s.length() < 16) s += ' ';
  lcd.print(s.substring(0, 16));
}

void drawScreen() {
  if (!haveData) {
    printRow(0, "Waiting for");
    printRow(1, "sensor...");
    return;
  }
  switch (screen) {
    case 0:
      printRow(0, "T:" + String(t, 1) + "C H:" + String(h, 0) + "%");
      printRow(1, alarm ? "ALARM: TOO HOT" : "Temp OK");
      break;
    case 1:
      printRow(0, "Light: " + String(light));
      printRow(1, String(lightLabel));
      break;
    case 2:
      printRow(0, "Min: " + String(tMin, 1) + " C");
      printRow(1, "Max: " + String(tMax, 1) + " C");
      break;
  }
}

void sampleSensors() {
  float newH = dht.readHumidity();
  float newT = dht.readTemperature();
  int newLight = analogRead(LIGHTPIN);

  if (isnan(newH) || isnan(newT)) {
    Serial.println("# read failed - check DHT11 wiring");  // '#' lines are ignored by the logger
    return;
  }

  h = newH;
  t = newT;
  light = newLight;
  haveData = true;

  if (t < tMin) tMin = t;
  if (t > tMax) tMax = t;

  // Temperature alarm with hysteresis
  bool wasAlarm = alarm;
  if (t > TEMP_ON) alarm = true;
  else if (t < TEMP_OFF) alarm = false;
  digitalWrite(LEDPIN, alarm ? HIGH : LOW);
  if (alarm && !wasAlarm) startBeep();  // beep once when alarm starts

  // Classify light
  if (light < DARK_MAX) lightLabel = "DARK";
  else if (light > BRIGHT_MIN) lightLabel = "BRIGHT";
  else lightLabel = "NORMAL";

  // One CSV line per sample: temp,hum,light
  Serial.print(t, 1);
  Serial.print(',');
  Serial.print(h, 0);
  Serial.print(',');
  Serial.println(light);

  drawScreen();
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(LEDPIN, OUTPUT);
  pinMode(BUZZERPIN, OUTPUT);
  pinMode(BUTTONPIN, INPUT_PULLUP);
  lcd.begin(16, 2);
  drawScreen();
  lastSample = millis();
}

void loop() {
  unsigned long now = millis();

  // 1. Button: cycle screens (checked constantly, never blocked by delay)
  bool b = digitalRead(BUTTONPIN);
  if (b == LOW && lastButton == HIGH && now - lastPress > DEBOUNCE_MS) {
    screen = (screen + 1) % NUM_SCREENS;
    lastPress = now;
    lcd.clear();
    drawScreen();
  }
  lastButton = b;

  // 2. Stop the beep after BEEP_MS
  if (beeping && now - beepStart >= BEEP_MS) {
    digitalWrite(BUZZERPIN, LOW);
    beeping = false;
  }

  // 3. Sample sensors every SAMPLE_MS
  if (now - lastSample >= SAMPLE_MS) {
    lastSample = now;
    sampleSensors();
  }
}
