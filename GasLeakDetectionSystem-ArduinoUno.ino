#include <Servo.h>
#include <SoftwareSerial.h>

SoftwareSerial esp(2, 3);

const int gasSensorPin = A0;
const int buzzerPin = 8;
const int servoPin = 9;
const int gasThreshold = 70; // I set this to 70 because the regular value is 30
const int hysteresis = 10;

Servo myServo;

bool alarmActive = false;
bool servoLocked = false;

void setup() {
  Serial.begin(9600);
  esp.begin(9600);

  pinMode(buzzerPin, OUTPUT);
  myServo.attach(servoPin);
  myServo.write(0);
}

void loop() {

  int gasLevel = analogRead(gasSensorPin);
  Serial.println(gasLevel);
  delay(50);

  if (gasLevel > gasThreshold) {
    int confirm = analogRead(gasSensorPin);

    if (confirm > gasThreshold && !alarmActive && !servoLocked) {
      alarmActive = true;
      servoLocked = true;

      myServo.write(90);
      digitalWrite(buzzerPin, HIGH);
    }
  }

  if (gasLevel < gasThreshold - hysteresis) {
    alarmActive = false;

    digitalWrite(buzzerPin, LOW);
  }

  String status = alarmActive ? "DANGER" : "SAFE";

  esp.print(gasLevel);
  esp.print(",");
  esp.println(status);

  unsigned long t = millis();
  bool ok = false;

  while (millis() - t < 200) {
    if (esp.available()) {
      String r = esp.readStringUntil('\n');
      r.trim();

      if (r == "OK") ok = true;
    }
  }

  Serial.println(ok ? "ESP CONNECTED" : "NO RESPONSE"); // check for ESP connection

  delay(1000);
}