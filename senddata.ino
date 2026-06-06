#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASS";

String server = "http://192.168.1.10:5000/data";

WiFiClient client;

void setup() {
  Serial.begin(115200);

  pinMode(D1, OUTPUT);
  digitalWrite(D1, LOW);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
}

void loop() {

  float temp = random(20, 90);
  float vib  = random(1, 100);

  if (WiFi.status() == WL_CONNECTED) {

    HTTPClient http;

    String url = server + "?temp=" + String(temp) + "&vib=" + String(vib);

    http.begin(client, url);   // ✅ correct ESP8266 method

    int httpCode = http.GET();

    String response = "";

    if (httpCode > 0) {
      response = http.getString();
      Serial.println(response);
    } else {
      Serial.println("HTTP Error");
    }

    http.end();

    // ✅ LED logic MUST be here
    if (response == "ALERT") {
      digitalWrite(D1, HIGH);
    } else {
      digitalWrite(D1, LOW);
    }
  }

  delay(3000);
}
