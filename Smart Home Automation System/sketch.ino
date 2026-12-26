
#include <Wire.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// Pin Configuration
#define PIR_PIN 2
#define DHT_PIN 3
#define LIGHT_PIN 4
#define FAN_PIN 5
#define LIGHT_BUTTON 6
#define FAN_BUTTON 7
#define BUZZER_PIN 8

#define DHT_TYPE DHT22

// Objects
DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Settings
const float FAN_TEMPERATURE = 30.0;
const float ALERT_TEMPERATURE = 40.0;

// Manual control states
bool manualLight = false;
bool manualFan = false;

// Button debounce variables
int lightLastReading = HIGH;
int lightStableState = HIGH;
unsigned long lightDebounceTime = 0;

int fanLastReading = HIGH;
int fanStableState = HIGH;
unsigned long fanDebounceTime = 0;

const unsigned long debounceDelay = 50;

// Sensor values
float temperature = 25.0;
float humidity = 50.0;

unsigned long lastDHTRead = 0;
unsigned long lastLCDUpdate = 0;

// Button press detection
bool buttonPressed(
  int pin,
  int &lastReading,
  int &stableState,
  unsigned long &debounceTime
) {
  int reading = digitalRead(pin);
  bool event = false;

  if (reading != lastReading) {
    debounceTime = millis();
    lastReading = reading;
  }

  if (millis() - debounceTime > debounceDelay) {
    if (reading != stableState) {
      stableState = reading;

      if (stableState == LOW) {
        event = true;
      }
    }
  }

  return event;
}

// Setup
void setup() {

  Serial.begin(9600);

  pinMode(PIR_PIN, INPUT);
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);

  pinMode(LIGHT_BUTTON, INPUT_PULLUP);
  pinMode(FAN_BUTTON, INPUT_PULLUP);

  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART HOME");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM STARTING");

  delay(1500);

  lcd.clear();
}

// Main Loop
void loop() {

  // Manual Light Button
  if (buttonPressed(
        LIGHT_BUTTON,
        lightLastReading,
        lightStableState,
        lightDebounceTime
      )) {

    manualLight = !manualLight;
  }

  // Manual Fan Button
  if (buttonPressed(
        FAN_BUTTON,
        fanLastReading,
        fanStableState,
        fanDebounceTime
      )) {

    manualFan = !manualFan;
  }

  // Read DHT22 every 2 seconds
  if (millis() - lastDHTRead >= 2000) {

    lastDHTRead = millis();

    float newTemperature = dht.readTemperature();
    float newHumidity = dht.readHumidity();

    if (!isnan(newTemperature)) {
      temperature = newTemperature;
    }

    if (!isnan(newHumidity)) {
      humidity = newHumidity;
    }
  }

  // Read PIR Sensor
  bool motionDetected = digitalRead(PIR_PIN) == HIGH;

  // Automatic + Manual Control
  bool lightStatus =
    motionDetected || manualLight;

  bool fanStatus =
    (temperature >= FAN_TEMPERATURE) || manualFan;

  // Control Light
  digitalWrite(
    LIGHT_PIN,
    lightStatus ? HIGH : LOW
  );

  // Control Fan Indicator
  digitalWrite(
    FAN_PIN,
    fanStatus ? HIGH : LOW
  );

  // Temperature Alert
  if (temperature >= ALERT_TEMPERATURE) {
    tone(BUZZER_PIN, 1000);
  } else {
    noTone(BUZZER_PIN);
  }

  // Update LCD every 500 milliseconds
  if (millis() - lastLCDUpdate >= 500) {

    lastLCDUpdate = millis();

    lcd.setCursor(0, 0);
    lcd.print("                ");

    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temperature, 1);
    lcd.print("C H:");
    lcd.print(humidity, 0);
    lcd.print("%");

    lcd.setCursor(0, 1);
    lcd.print("                ");

    lcd.setCursor(0, 1);
    lcd.print("L:");
    lcd.print(lightStatus ? "ON " : "OFF");

    lcd.print(" F:");
    lcd.print(fanStatus ? "ON" : "OFF");

    // Serial Monitor
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.print(" C | Humidity: ");
    Serial.print(humidity);
    Serial.print("% | Motion: ");
    Serial.print(motionDetected ? "YES" : "NO");
    Serial.print(" | Light: ");
    Serial.print(lightStatus ? "ON" : "OFF");
    Serial.print(" | Fan: ");
    Serial.println(fanStatus ? "ON" : "OFF");
  }
}
