#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <DHTesp.h>

#define DHT_PIN 15

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

const char* FIREBASE_URL =
  "https://monitoramento-esp32-3df62-default-rtdb.firebaseio.com";

const float LIMITE_TEMPERATURA = 30.0;

DHTesp dht;

void conectarWiFi() {
  Serial.println();
  Serial.println("Conectando ao Wi-Fi...");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void atualizarSensor(float temperatura, float umidade, bool alerta) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  String url = String(FIREBASE_URL) + "/sensor.json";

  http.begin(client, url);
  http.addHeader("Content-Type", "application/json");

  String json = "{";
  json += "\"temperatura\":" + String(temperatura, 2);
  json += ",\"umidade\":" + String(umidade, 2);
  json += ",\"limiteTemperatura\":" + String(LIMITE_TEMPERATURA, 2);
  json += ",\"alerta\":" + String(alerta ? "true" : "false");
  json += ",\"tempo\":" + String(millis());
  json += "}";

  int codigo = http.PUT(json);

  Serial.print("Atualização atual - HTTP: ");
  Serial.println(codigo);

  http.end();
}

void registrarHistorico(float temperatura, float umidade, bool alerta) {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  String url = String(FIREBASE_URL) + "/historico.json";

  http.begin(client, url);
  http.addHeader("Content-Type", "application/json");

  String json = "{";
  json += "\"temperatura\":" + String(temperatura, 2);
  json += ",\"umidade\":" + String(umidade, 2);
  json += ",\"limiteTemperatura\":" + String(LIMITE_TEMPERATURA, 2);
  json += ",\"alerta\":" + String(alerta ? "true" : "false");
  json += ",\"tempo\":" + String(millis());
  json += "}";

  Serial.println("Registrando histórico...");

  int codigo = http.POST(json);

  Serial.print("Histórico - HTTP: ");
  Serial.println(codigo);

  if (codigo > 0) {
    Serial.print("Firebase: ");
    Serial.println(http.getString());
  } else {
    Serial.print("Erro: ");
    Serial.println(http.errorToString(codigo));
  }

  http.end();
}

void setup() {
  Serial.begin(115200);
  dht.setup(DHT_PIN, DHTesp::DHT22);

  Serial.println();
  Serial.println("================================");
  Serial.println("     MONITORAMENTO ESP32");
  Serial.println("================================");

  conectarWiFi();
}

void loop() {
  TempAndHumidity data = dht.getTempAndHumidity();

  float temperatura = data.temperature;
  float umidade = data.humidity;

  if (isnan(temperatura) || isnan(umidade)) {
    Serial.println("Erro ao ler o DHT22!");
    delay(2000);
    return;
  }

  bool alerta = temperatura > LIMITE_TEMPERATURA;

  Serial.println();
  Serial.println("---------- SENSOR ----------");
  Serial.print("Temperatura: ");
  Serial.print(temperatura);
  Serial.println(" °C");

  Serial.print("Umidade: ");
  Serial.print(umidade);
  Serial.println(" %");

  Serial.print("Limite: ");
  Serial.print(LIMITE_TEMPERATURA);
  Serial.println(" °C");

  Serial.println(alerta
    ? "!!! ALERTA: TEMPERATURA ALTA !!!"
    : "Temperatura normal.");

  atualizarSensor(temperatura, umidade, alerta);
  registrarHistorico(temperatura, umidade, alerta);

  delay(5000);
}
