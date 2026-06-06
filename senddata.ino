#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASS";

String server = "http://192.168.1.10:5000/data";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void loop() {
  float temp = random(20, 90);
  float vib = random(1, 100);

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = server + "?temp=" + String(temp) + "&vib=" + String(vib);

    http.begin(url);
    int httpCode = http.GET();

    String response = http.getString();
    Serial.println(response);

    http.end();
  }

  delay(3000);
  if (response == "ALERT") {
    digitalWrite(D1, HIGH); // LED ON
} else {
    digitalWrite(D1, LOW);
}
}
