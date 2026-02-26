#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
const char *ssid = "Wokwi-GUEST";
const char *password = "";
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.print("Conectando WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado!");
  WiFiClientSecure client;

  client.setInsecure();
  HTTPClient https;
  Serial.println("Conectando ao servidor...");
  https.begin(client, "https://iotapi--leonardobolfari.replit.app");

  int httpCode = https.GET();
  https.addHeader("Content-Type", "application/json");
  String jsonData = "{ \"detected\": true }";
  int httpcodepost = https.POST(jsonData);

  if (httpCode > 0) {
    Serial.print("HTTP Code: ");
    Serial.println(httpCode);
    String payload = https.getString();
    Serial.println("Resposta:");
    Serial.println(payload);
  } else {
    Serial.print("Erro: ");
    Serial.println(https.errorToString(httpCode));
  }

  if (httpcodepost > 0) {
    Serial.print("HTTP Code POST: ");
    Serial.println(httpcodepost);
    String payload = https.getString();
    Serial.println("Resposta:");
    Serial.println(payload);
  } else {
    Serial.print("Erro: ");
    Serial.println(https.errorToString(httpcodepost));
  }
  https.end();
}
void loop() {}
