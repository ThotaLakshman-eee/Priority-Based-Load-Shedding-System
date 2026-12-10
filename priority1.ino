
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>

// LCD address
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin configuration
const int sensorPin = A0;

const int buttonIncrease = 2;
const int buttonReset = 3;

const int relayP1 = 5;
const int relayP2 = 6;
const int relayP3 = 7;

const int buzzerPin = 8;

// ACS712 20A sensor
const float VREF = 5.0;
const float SENSITIVITY = 0.100;

float zeroVoltage = 2.5185;
float current = 0.0;

// Active-LOW relay module
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// Demand modes
// 0 = Normal
// 1 = Medium
// 2 = High
int demandMode = 0;

// Button states
bool previousIncrease = HIGH;
bool previousReset = HIGH;

unsigned long lastButtonTime = 0;
const unsigned long debounceDelay = 250;

// Buzzer timing
unsigned long lastBuzzerTime = 0;
bool buzzerState = false;

const unsigned long buzzerInterval = 500;


// ---------------- SETUP ----------------

void setup() {

  Serial.begin(9600);

  // Buttons
  pinMode(buttonIncrease, INPUT_PULLUP);
  pinMode(buttonReset, INPUT_PULLUP);

  // Set relay output latches OFF before enabling outputs
  digitalWrite(relayP1, RELAY_OFF);
  digitalWrite(relayP2, RELAY_OFF);
  digitalWrite(relayP3, RELAY_OFF);

  pinMode(relayP1, OUTPUT);
  pinMode(relayP2, OUTPUT);
  pinMode(relayP3, OUTPUT);

  // Buzzer
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  // LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Priority Load");
  lcd.setCursor(0, 1);
  lcd.print("Shedding System");

  delay(2000);

  // ACS712 zero-current calibration
  // All relay-controlled loads must be OFF.
  long total = 0;

  for (int i = 0; i < 2000; i++) {
    total += analogRead(sensorPin);
    delay(2);
  }

  zeroVoltage = (total / 2000.0) * VREF / 1023.0;

  Serial.print("Zero voltage: ");
  Serial.println(zeroVoltage, 4);

  updateRelays();
}


// ---------------- MAIN LOOP ----------------

void loop() {

  readButtons();

  readCurrent();

  updateRelays();

  controlBuzzer();

  displayStatus();

  delay(100);
}


// ---------------- BUTTON CONTROL ----------------

void readButtons() {

  bool increaseState = digitalRead(buttonIncrease);
  bool resetState = digitalRead(buttonReset);

  if (increaseState == LOW &&
      previousIncrease == HIGH &&
      millis() - lastButtonTime > debounceDelay) {

    demandMode++;

    if (demandMode > 2) {
      demandMode = 2;
    }

    lastButtonTime = millis();
  }

  if (resetState == LOW &&
      previousReset == HIGH &&
      millis() - lastButtonTime > debounceDelay) {

    demandMode = 0;

    lastButtonTime = millis();
  }

  previousIncrease = increaseState;
  previousReset = resetState;
}


// ---------------- CURRENT MEASUREMENT ----------------

void readCurrent() {

  long total = 0;

  for (int i = 0; i < 300; i++) {
    total += analogRead(sensorPin);
  }

  float averageADC = total / 300.0;

  float voltage = averageADC * VREF / 1023.0;

  current = fabs(voltage - zeroVoltage) / SENSITIVITY;

  // Remove small sensor noise
  if (current < 0.05) {
    current = 0.0;
  }
}


// ---------------- RELAY CONTROL ----------------

void updateRelays() {

  // P1 Essential remains ON
  digitalWrite(relayP1, RELAY_ON);

  if (demandMode == 0) {

    // NORMAL: All loads ON
    digitalWrite(relayP2, RELAY_ON);
    digitalWrite(relayP3, RELAY_ON);
  }

  else if (demandMode == 1) {

    // MEDIUM: P3 OFF
    digitalWrite(relayP2, RELAY_ON);
    digitalWrite(relayP3, RELAY_OFF);
  }

  else {

    // HIGH: Only P1 ON
    digitalWrite(relayP2, RELAY_OFF);
    digitalWrite(relayP3, RELAY_OFF);
  }
}


// ---------------- BUZZER CONTROL ----------------

void controlBuzzer() {

  if (demandMode == 2) {

    // Pulse buzzer in HIGH demand mode
    if (millis() - lastBuzzerTime >= buzzerInterval) {

      lastBuzzerTime = millis();

      buzzerState = !buzzerState;

      digitalWrite(buzzerPin,
                   buzzerState ? HIGH : LOW);
    }
  }

  else {

    // Buzzer OFF in NORMAL and MEDIUM
    buzzerState = false;

    digitalWrite(buzzerPin, LOW);

    lastBuzzerTime = millis();
  }
}


// ---------------- LCD DISPLAY ----------------

void displayStatus() {

  lcd.setCursor(0, 0);

  lcd.print("Current:");
  lcd.print(current, 2);
  lcd.print("A   ");

  lcd.setCursor(0, 1);

  if (demandMode == 0) {
    lcd.print("NORMAL: P1P2P3 ");
  }

  else if (demandMode == 1) {
    lcd.print("MEDIUM: P1P2  ");
  }

  else {
    lcd.print("HIGH: P1 ONLY  ");
  }

  // Serial Monitor output
  Serial.print("Current: ");
  Serial.print(current, 3);

  Serial.print(" A | Mode: ");
  Serial.println(demandMode);
}
