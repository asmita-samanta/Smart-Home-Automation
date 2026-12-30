#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT11
#define RELAY_PIN 7
#define RED_LED 9
#define GREEN_LED 8
#define WHITE_LED 6
#define LDR_PIN A0

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Presentation thresholds (Asansol indoor room temp ~22-26°C)
const int DARK_THRESHOLD = 400;
const float FAN_ON_TEMP = 21.0;   // Warm sensor with fingers/breath to trigger ON
const float FAN_OFF_TEMP = 18.0;  // Turns OFF cleanly when cooled

const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

bool fanOn = false;
float lastValidTemp = NAN;
unsigned long lastDhtRead = 0;
const unsigned long DHT_INTERVAL = 2500; // DHT11 requires >= 2000ms between reads

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(WHITE_LED, OUTPUT);

  digitalWrite(RELAY_PIN, RELAY_OFF);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(WHITE_LED, LOW);

  dht.begin();
  lcd.init();
  lcd.backlight();

  // Power-on splash screen only
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Home Automation");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(1500);
  lcd.clear(); // Wipes splash text completely
}

void loop() {
  unsigned long now = millis();

  // Read DHT11 every 2.5 seconds to prevent timeout errors
  if (now - lastDhtRead >= DHT_INTERVAL || lastDhtRead == 0) {
    lastDhtRead = now;
    float t = dht.readTemperature();
    if (!isnan(t)) {
      lastValidTemp = t;
    }
  }

  int lightValue = analogRead(LDR_PIN);

  // Hysteresis fan control
  if (!isnan(lastValidTemp)) {
    if (lastValidTemp >= FAN_ON_TEMP) {
      fanOn = true;
    } else if (lastValidTemp <= FAN_OFF_TEMP) {
      fanOn = false;
    }
  }

  digitalWrite(RELAY_PIN, fanOn ? RELAY_ON : RELAY_OFF);
  digitalWrite(GREEN_LED, fanOn ? HIGH : LOW);
  digitalWrite(RED_LED, fanOn ? LOW : HIGH);

  // Light control (instant response)
  digitalWrite(WHITE_LED, (lightValue < DARK_THRESHOLD) ? HIGH : LOW);

  // Row 0: Always overwrite all 16 characters to prevent leftover "Err" text
  lcd.setCursor(0, 0);
  if (isnan(lastValidTemp)) {
    lcd.print("Temp: Check Wire");
  } else {
    lcd.print("Temp: ");
    lcd.print(lastValidTemp, 1);
    lcd.print((char)223);
    lcd.print("C     "); // Extra spaces wipe any leftover characters
  }

  // Row 1: Pad with trailing spaces so digits changing length don't leave artifacts
  lcd.setCursor(0, 1);
  lcd.print("LDR:");
  lcd.print(lightValue);
  if (lightValue < 10) lcd.print("   ");
  else if (lightValue < 100) lcd.print("  ");
  else if (lightValue < 1000) lcd.print(" ");

  lcd.print(" Fan:");
  lcd.print(fanOn ? "ON " : "OFF");

  delay(200);
}