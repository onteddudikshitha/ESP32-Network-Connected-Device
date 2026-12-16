# ESP32 Network Connected Device

1. Project Overview
  * This project demonstrates an ESP32-based IoT device that reads temperature and humidity values from a DHT22 sensor and publishes the sensor data to an MQTT         broker using Wi-Fi.
 * It also includes offline data buffering and automatic reconnection to ensure that readings collected during network disconnection can be published after            connectivity is restored.
2.Components Used
 - ESP32 Development Board
 - DHT22 Temperature and Humidity Sensor
 - LED
 - 220Ω Resistor
 - Connecting wires
3.Software and Libraries
 - Arduino IDE / Wokwi Simulator
 - Wi-Fi
 - MQTT Protocol
 - DHT Sensor Library
 - Adafruit Unified Sensor
 - PubSubClient
4.Circuit Connections
 Component                        ESP32 Pin 
 1.DHT22 VCC                       3V3 
 2.DHT22 SDA                       GPIO 15 
 3.DHT22 GND                       GND 
 4.LED Anode (+)                   GPIO 18 through 220Ω resistor 
 5.LED Cathode (-)                 GND 
5.Working Principle
 1. The ESP32 connects to the Wi-Fi network.
 2. It connects to the MQTT broker.
 3. The DHT22 sensor measures temperature and humidity.
 4. Sensor readings are published to the MQTT broker in JSON format.
 5. If the network connection is lost, readings are temporarily stored in a buffer.
 6. When the connection is restored, the ESP32 reconnects and publishes the buffered readings.
 7. The LED indicates the MQTT connection status.
6.MQTT Configuration
- **Broker:** broker.hivemq.com
- **Port:** 1883
- **Topic:** esp32/task03/dikshitha/readings
- **Protocol:** MQTT
7. Example Output
   json
{
  "temperature": 24.00,
  "humidity": 40.00
}
8. Features
 - Wi-Fi connectivity
 - MQTT-based communication
 - Real-time temperature and humidity monitoring
 - Automatic Wi-Fi and MQTT reconnection
 - Offline data buffering
 - Automatic publishing of buffered readings after reconnection
 - Non-blocking periodic sensor readings using millis()
9.Project link
   [https://wokwi.com/projects/483494584362072065]
