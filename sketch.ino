
#include <WiFi.h>
#include "DHT.h"
#include <PubSubClient.h>

// DHT22 configuration
#define DHTPIN 15
#define DHTTYPE DHT22

// LED configuration
#define LED_PIN 18

// WiFi credentials
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT broker
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

const char* mqtt_topic =
  "esp32/task03/dikshitha/readings";

// Sensor and network objects
DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient mqtt(espClient);

// Timing variables
unsigned long previousSensorTime = 0;
unsigned long previousWiFiTime = 0;
unsigned long previousMQTTTime = 0;

const unsigned long sensorInterval = 5000;
const unsigned long reconnectInterval = 5000;

// Offline data buffer
struct Reading {
  float temperature;
  float humidity;
};

const int BUFFER_SIZE = 20;
Reading buffer[BUFFER_SIZE];

int head = 0;
int tail = 0;
int count = 0;

// Store offline readings
void storeReading(float temp, float hum) {

  if (count < BUFFER_SIZE) {

    buffer[tail].temperature = temp;
    buffer[tail].humidity = hum;

    tail = (tail + 1) % BUFFER_SIZE;
    count++;

    Serial.print("Stored offline reading. Buffer count: ");
    Serial.println(count);

  } else {

    Serial.println("Buffer full! Reading discarded.");
  }
}

// Publish MQTT data
bool publishReading(float temp, float hum) {

  char payload[100];

  snprintf(payload, sizeof(payload),
           "{\"temperature\":%.2f,\"humidity\":%.2f}",
           temp, hum);

  bool success = mqtt.publish(mqtt_topic, payload);

  if (success) {

    Serial.print("Published: ");
    Serial.println(payload);

  } else {

    Serial.println("MQTT publishing failed!");
  }

  return success;
}

// Send stored readings
void sendBufferedReadings() {

  while (count > 0 && mqtt.connected()) {

    Reading r = buffer[head];

    if (publishReading(r.temperature, r.humidity)) {

      head = (head + 1) % BUFFER_SIZE;
      count--;

      Serial.println("Buffered reading sent!");

    } else {

      break;
    }
  }
}

// Setup
void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  // WiFi configuration
  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);

  Serial.println("ESP32 Network Device Started");
  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password, 6);

  // Initial WiFi diagnostic
  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 15000) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("WiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.print("WiFi connection failed. Status: ");
    Serial.println(WiFi.status());
  }

  // MQTT configuration
  mqtt.setServer(mqtt_server, mqtt_port);
}

// Main loop
void loop() {

  unsigned long currentTime = millis();

  // WiFi reconnection
  if (WiFi.status() != WL_CONNECTED &&
    !(millis() >= 30000 && millis() < 60000))  {

    digitalWrite(LED_PIN, LOW);

    if (currentTime - previousWiFiTime >= reconnectInterval) {

      previousWiFiTime = currentTime;

      Serial.println("Reconnecting to WiFi...");

      WiFi.begin(ssid, password, 6);
    }
  }

  // MQTT reconnection
  if (WiFi.status() == WL_CONNECTED && !mqtt.connected()) {

    if (currentTime - previousMQTTTime >= reconnectInterval) {

      previousMQTTTime = currentTime;

      Serial.println("Connecting to MQTT...");

      if (mqtt.connect("ESP32_Task03_Dikshitha_2026")) {

        Serial.println("MQTT Connected!");

      } else {

        Serial.print("MQTT connection failed: ");
        Serial.println(mqtt.state());
      }
    }
  }

  // Maintain MQTT connection
  if (mqtt.connected()) {

    mqtt.loop();

    digitalWrite(LED_PIN, HIGH);

    // Send stored readings first
    sendBufferedReadings();

  } else {

    digitalWrite(LED_PIN, LOW);
  }
  // TEMPORARY OFFLINE TEST
if (millis() >= 30000 && millis() < 60000) {
    WiFi.disconnect(false);
}

  // Read DHT22 at regular intervals
  if (currentTime - previousSensorTime >= sensorInterval) {
    

    previousSensorTime = currentTime;

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {

      Serial.println("DHT22 reading failed!");

    } else {

      Serial.print("Temperature: ");
      Serial.print(temperature);
      Serial.print(" C | Humidity: ");
      Serial.print(humidity);
      Serial.println(" %");

      if (mqtt.connected() && count == 0) {

        if (!publishReading(temperature, humidity)) {

          storeReading(temperature, humidity);
        }

      } else {

        storeReading(temperature, humidity);
      }
    }
  }
}
