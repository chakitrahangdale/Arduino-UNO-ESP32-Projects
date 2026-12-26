
#include <Wire.h>
#include <Servo.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define TRIG 6
#define ECHO 7
#define SERVO_PIN 9
#define RED_LED 3
#define GREEN_LED 4
#define BUTTON_PIN 2

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

Servo gate;

const int DETECT_DISTANCE = 15;

int getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) {
    return 400;
  }

  int distance = duration * 0.034 / 2;

  return distance;
}

void setup() {

  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  gate.attach(SERVO_PIN);
  gate.write(0);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        0x3C
      )) {
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.display();
}

void loop() {

  int distance = getDistance();

  bool carDetected =
    distance <= DETECT_DISTANCE;

  bool manualButton =
    digitalRead(BUTTON_PIN) == LOW;

  bool gateOpen =
    carDetected || manualButton;

  if (gateOpen) {

    gate.write(90);

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

  } else {

    gate.write(0);

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }

  display.clearDisplay();

  display.setTextColor(WHITE);

  display.setTextSize(1);
  display.setCursor(20, 5);
  display.println("SMART PARKING");

  display.drawLine(
    0, 18, 128, 18, WHITE
  );

  display.setCursor(5, 25);
  display.print("Distance: ");
  display.print(distance);
  display.println(" cm");

  display.setCursor(5, 38);

  if (carDetected) {
    display.println("AUTO: CAR DETECTED");
  } else {
    display.println("AUTO: NO CAR");
  }

  display.setCursor(5, 50);

  if (gateOpen) {
    display.println("GATE: OPEN");
  } else {
    display.println("GATE: CLOSED");
  }

  display.display();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Gate: ");

  Serial.println(
    gateOpen ? "OPEN" : "CLOSED"
  );

  delay(100);
}
