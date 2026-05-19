#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

const char* server = "http://yourserver.com/mq2.php";

#define MQ2_PIN A0

int threshold = 300;

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
}

void loop() {
  int gasValue = analogRead(MQ2_PIN);

  Serial.print("Gas Level: ");
  Serial.println(gasValue);

  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    String url = String(server) + "?gas=" + String(gasValue);

    http.begin(client, url);
    int httpCode = http.GET();

    Serial.print("HTTP Response: ");
    Serial.println(httpCode);

    http.end();
  }

  if (gasValue > threshold) {
    Serial.println("ALERT: Gas detected!");
  }

  delay(5000);
}