#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHTPIN 15
#define DHTTYPE DHT22
#define TRIG_PIN 5
#define ECHO_PIN 18

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_client_id = "ESP32Client_FIAP";
const char* mqtt_topic_temp = "maquina1/temperatura";
const char* mqtt_topic_humidity = "maquina1/umidade";
const char* mqtt_topic_distance = "maquina1/distancia";

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);

long lastMsg = 0;

float medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return -1;
  return duration * 0.034 / 2.0;
}

void setup_wifi() {
  Serial.println("Conectando ao Wi-Fi...");
  WiFi.begin(ssid, password);
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 20) {
    delay(500);
    Serial.print(".");
    tentativas++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi conectado!");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFalha no WiFi, reiniciando...");
    ESP.restart();
  }
}

void reconnect() {
  int tentativas = 0;
  while (!client.connected() && tentativas < 5) {
    Serial.print("Conectando MQTT...");
    if (client.connect(mqtt_client_id)) {
      Serial.println("conectado!");
    } else {
      Serial.printf("falhou rc=%d, tentando em 3s\n", client.state());
      delay(3000);
      tentativas++;
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Iniciando...");
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  dht.begin();
  delay(500);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  Serial.println("Setup completo!");
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  long now = millis();
  if (now - lastMsg > 5000) {
    lastMsg = now;

    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();
    float dist = medirDistancia();

    Serial.println("--- Leitura dos sensores ---");

    if (!isnan(temp) && !isnan(hum)) {
      char tempStr[8], humStr[8];
      dtostrf(temp, 1, 2, tempStr);
      dtostrf(hum,  1, 2, humStr);
      Serial.printf("Temp: %s C\n", tempStr);
      Serial.printf("Umidade: %s %%\n", humStr);
      client.publish(mqtt_topic_temp, tempStr);
      client.publish(mqtt_topic_humidity, humStr);
    } else {
      Serial.println("Erro ao ler DHT22!");
    }

    if (dist > 0) {
      char distStr[8];
      dtostrf(dist, 1, 2, distStr);
      Serial.printf("Distancia: %s cm\n", distStr);
      client.publish(mqtt_topic_distance, distStr);
    } else {
      Serial.println("Erro ao ler ultrassonico!");
    }
  }
}