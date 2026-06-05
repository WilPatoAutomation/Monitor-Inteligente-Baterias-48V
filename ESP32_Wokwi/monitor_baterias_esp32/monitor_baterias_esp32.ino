#include <WiFi.h>
#include <PubSubClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ======================
// PINES
// ======================
#define POT_PIN       34
#define ONE_WIRE_BUS  4
#define LED_VERDE     25
#define LED_ROJO      26
#define BUZZER        27

// ======================
// WIFI
// ======================
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// ======================
// MQTT
// ======================
const char* mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);

// ======================
// DS18B20
// ======================
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// ======================
// VARIABLES
// ======================
float voltaje = 0;
float temperatura = 0;
String estadoAlarma = "NORMAL";

unsigned long lastMsg = 0;

// ======================
// WIFI
// ======================
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

// ======================
// MQTT
// ======================
void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando MQTT...");

    String clientId = "ESP32_BATERIA_";
    clientId += String(random(1000));

    if (client.connect(clientId.c_str())) {
      Serial.println("OK");
    } else {
      Serial.print("Error MQTT: ");
      Serial.println(client.state());
      delay(3000);
    }
  }
}

// ======================
// SETUP
// ======================
void setup() {
  Serial.begin(115200);

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_ROJO, LOW);
  noTone(BUZZER);

  sensors.begin();

  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

// ======================
// LOOP
// ======================
void loop() {
  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  // ------------------
  // TEMPERATURA
  // ------------------
  sensors.requestTemperatures();
  temperatura = sensors.getTempCByIndex(0);

  // ------------------
  // VOLTAJE
  // ------------------
  int adcValue = analogRead(POT_PIN);

  // Simulación batería 48V
  voltaje = (adcValue / 4095.0) * 48.0;

  // ------------------
  // ALARMAS
  // ------------------
  bool alarmaCritica = false;

  if (voltaje < 42.0) {
    alarmaCritica = true;
    estadoAlarma = "CRITICO: Voltaje menor a 42V";
  }
  else if (temperatura >= 40.0) {
    alarmaCritica = true;
    estadoAlarma = "CRITICO: Sobretemperatura";
  }
  else if (voltaje >= 42.0 && voltaje < 48.0) {
    estadoAlarma = "ALERTA: Voltaje bajo";
  }
  else if (temperatura >= 29.0 && temperatura < 40.0) {
    estadoAlarma = "PRECAUCION: Temperatura elevada";
  }
  else {
    estadoAlarma = "NORMAL";
  }

  if (alarmaCritica) {
    digitalWrite(LED_ROJO, HIGH);
    digitalWrite(LED_VERDE, LOW);
    tone(BUZZER, 500);
  } else {
    digitalWrite(LED_ROJO, LOW);
    digitalWrite(LED_VERDE, HIGH);
    noTone(BUZZER);
  }

  // ------------------
  // MQTT
  // ------------------
  if (millis() - lastMsg > 3000) {
    lastMsg = millis();

    char voltajeStr[10];
    char temperaturaStr[10];

    dtostrf(voltaje, 4, 2, voltajeStr);
    dtostrf(temperatura, 4, 2, temperaturaStr);

    client.publish("bateria/voltaje", voltajeStr);
    client.publish("bateria/temperatura", temperaturaStr);
    client.publish("bateria/alarma", estadoAlarma.c_str());

    Serial.println("==============");
    Serial.print("Voltaje: ");
    Serial.print(voltaje);
    Serial.println(" V");

    Serial.print("Temperatura: ");
    Serial.print(temperatura);
    Serial.println(" °C");

    Serial.print("Estado alarma: ");
    Serial.println(estadoAlarma);

    Serial.println("Datos enviados MQTT");
  }

  delay(500);
}