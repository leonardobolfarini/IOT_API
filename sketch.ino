#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <math.h>

const char *ssid = "Wokwi-GUEST";
const char *password = "";

const int led_vermelho = 19;
const int led_verde = 18;
const int trig_sensor = 5;
const int echo_sensor = 17;

const char *serverUrl = "https://vigilant-doodle-r4g6r5vrgqvvcqvr-3000.app.github.dev/data";

void setup()
{

  Serial.begin(115200);

  pinMode(led_vermelho, OUTPUT);
  pinMode(led_verde, OUTPUT);
  pinMode(trig_sensor, OUTPUT);
  pinMode(echo_sensor, INPUT);

  digitalWrite(led_vermelho, HIGH);
  digitalWrite(led_verde, LOW);

  Serial.println("Conectando ao WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado!");
}

void loop()
{

  digitalWrite(trig_sensor, LOW);
  delayMicroseconds(2);
  digitalWrite(trig_sensor, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_sensor, LOW);

  long retorno = pulseIn(echo_sensor, HIGH, 30000);
  float distancia = retorno / 58.2;

  int vehicles_detected = 0;
  int last_vehicle_distance = 0;
  int last_vehicle_estimation = 0;

  bool aproximou_sensor = false;
  unsigned long tempo_led_verde_acesso = 0;
  bool finalizou_led_vermelho = false;

  Serial.print("Distancia: ");
  Serial.println(distancia);

  if (distancia <= 100 && distancia > 0)
  {

    aproximou_sensor = true;
    vehicles_detected = vehiclesCounter(2);

    if (vehicles_detected > 1)
    {
      last_vehicle_distance = vehicles_detected * 4;
      last_vehicle_estimation = lastVehicleEstimation(vehicles_detected, last_vehicle_distance);
    }
    else
    {
      last_vehicle_distance = 4;
      last_vehicle_estimation = lastVehicleEstimation(vehicles_detected, last_vehicle_distance);
    }

    digitalWrite(led_vermelho, LOW);
    digitalWrite(led_verde, HIGH);

    unsigned long inicioVerde = millis();
    delay(2000);
    tempo_led_verde_acesso = millis() - inicioVerde;

    digitalWrite(led_verde, LOW);
    digitalWrite(led_vermelho, HIGH);

    finalizou_led_vermelho = true;
  }
  else
  {
    digitalWrite(led_vermelho, HIGH);
    digitalWrite(led_verde, LOW);
  }

  if (aproximou_sensor && WiFi.status() == WL_CONNECTED)
  {

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;
    https.begin(client, serverUrl);
    https.addHeader("Content-Type", "application/json");

    String json = jsonFormatter("ESP32_01", vehicles_detected, last_vehicle_distance, last_vehicle_estimation, (last_vehicle_estimation + 2));

    Serial.println("Enviando JSON:");
    Serial.println(json);

    int httpCode = https.POST(json);

    if (httpCode > 0)
    {
      Serial.print("HTTP Code: ");
      Serial.println(httpCode);
      Serial.println(https.getString());
    }
    else
    {
      Serial.print("Erro: ");
      Serial.println(https.errorToString(httpCode));
      Serial.print("HTTP Code: ");
      Serial.println(httpCode);
    }

    https.end();
  }

  delay(10000);
}

String jsonFormatter(String sensor_id, int vehicles_detected, int last_vehicle_distance, int last_vehicle_estimation, int green_time)
{
  String jsonData = "{";
  jsonData += "\"sensor_id\":\"" + sensor_id + "\",";
  jsonData += "\"vehicles_detected\":" + String(vehicles_detected) + ",";
  jsonData += "\"last_vehicle_distance\":" + String(last_vehicle_distance) + ",";
  jsonData += "\"last_vehicle_estimation\":" + String(last_vehicle_estimation) + ",";
  jsonData += "\"green_time\":" + String(green_time);
  jsonData += "}";

  return jsonData;
}

int vehiclesCounter(int quantity)
{
  return quantity;
}

int lastVehicleEstimation(int vehicles_quantity, int last_vehicle_distance)
{
  float speed = 11.11; // 40km/h -> 11.11m/s
  int seconds_per_vehicle = 4;

  float arrival_time = last_vehicle_distance / speed;
  int clearing_time = vehicles_quantity * seconds_per_vehicle;

  int green_time = lround(arrival_time + clearing_time);

  if (green_time < 10)
    green_time = 10;
  if (green_time > 60)
    green_time = 60;

  return green_time;
}