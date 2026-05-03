// Input Blynk credentials here:
#define BLYNK_TEMPLATE_ID ""
#define BLYNK_TEMPLATE_NAME ""
#define BLYNK_AUTH_TOKEN ""

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char ssid[] = ""; // Input the wifi name here
char pass[] = ""; // Input the wifi password here

char buffer[50];
byte bufferIndex = 0;

bool alarmSent = false;

void setup() {
  Serial.begin(9600);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      buffer[bufferIndex] = '\0';
      bufferIndex = 0;

      Serial.println("OK");
      parseData(buffer);

    } else {
      if (bufferIndex < sizeof(buffer) - 1) {
        buffer[bufferIndex++] = c;
      }
    }
  }
}

void parseData(String data) {
  int comma = data.indexOf(',');

  if (comma > 0) {
    String gas = data.substring(0, comma);
    String status = data.substring(comma + 1);

    status.trim();

    int gasValue = gas.toInt();

    Blynk.virtualWrite(V0, gasValue);
    Blynk.virtualWrite(V1, status == "DANGER" ? 1 : 0);

    if (status == "DANGER" && !alarmSent) {
      Serial.println("SENDING BLYNK EVENT: gas_alert");

      Blynk.logEvent("gas_alert", "Gas leak detected!");
      alarmSent = true;
    }

    if (status == "SAFE") {
      alarmSent = false;
    }
  }
}