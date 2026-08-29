#include <Wire.h>
#include <BH1750.h>
#include <WiFiNINA.h>
#include <PubSubClient.h>  // MQTT library

// WiFi Credentials
#define WIFI_SSID "Kakarot"
#define WIFI_PASSWORD "qac24956l"

// MQTT Broker Credentials
#define MQTT_SERVER "dda16d3d8ccb4915863c40dc0d64cda8.s1.eu.hivemq.cloud"
#define MQTT_PORT 8883
#define MQTT_TOPIC "sensor/light"
#define MQTT_USER "hivemq.webclient.1787827555884"  // Replace with your HiveMQ username
#define MQTT_PASSWORD "Ha2Gy7&823Obbz*hiBsJe!Ww*VQMTEu$"  // Replace with your HiveMQ password

// Light threshold (lux)
const float LIGHT_THRESHOLD = 50.0;
bool sunlightOn = false;

// BH1750 sensor object
BH1750 lightMeter;

// Use SSL Client instead of regular WiFiClient
WiFiSSLClient wifiSSLClient;
PubSubClient mqttClient(wifiSSLClient);

// Function to Connect to MQTT Broker
void connectMQTT() {
   while (!mqttClient.connected()) {
       Serial.println("Connecting to MQTT...");
       if (mqttClient.connect("ArduinoNanoIoT", MQTT_USER, MQTT_PASSWORD)) {
           Serial.println("Connected to MQTT Broker!");
       } else {
           Serial.print("Failed, rc=");
           Serial.print(mqttClient.state());
           Serial.println(" Retrying in 5 seconds...");
           delay(5000);
       }
   }
}

void setup() {
   Serial.begin(115200);

   // Start I2C and BH1750
   Wire.begin();
   if (!lightMeter.begin()) {
       Serial.println("BH1750 sensor not detected!");
       while (1) {
           delay(1000);
       }
   }
   Serial.println("BH1750 ready!");

   // Connect to WiFi
   WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
   while (WiFi.status() != WL_CONNECTED) {
       delay(1000);
       Serial.println("Connecting to WiFi...");
   }
   Serial.println("Connected to WiFi");

   // Set MQTT Server
   mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  
   // Connect to MQTT
   connectMQTT();
}

void loop() {
   if (!mqttClient.connected()) {
       connectMQTT();
   }
   mqttClient.loop(); // Keep MQTT connection alive

   float lux = lightMeter.readLightLevel();

   Serial.print("Light level: ");
   Serial.print(lux);
   Serial.println(" lux");

   // Sunlight onset detection
   if (lux > LIGHT_THRESHOLD && !sunlightOn) {
       Serial.println("Sunlight Detected!");
       mqttClient.publish(MQTT_TOPIC, "Sunlight detected");
       sunlightOn = true;
   }
   // Sunlight cutoff detection
   else if (lux <= LIGHT_THRESHOLD && sunlightOn) {
       Serial.println("No sunlight");
       mqttClient.publish(MQTT_TOPIC, "No sunlight detected");
       sunlightOn = false;
   }

   delay(5000); // Check every 5 seconds
}