#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const char* mqtt_topic = "kachchh/agri/sensors/F001";

WiFiClient espClient;
PubSubClient client(espClient);

void setup_wifi() {
  delay(10);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32_Kachchh_Sim_F001")) {
      break;
    }
    delay(2000);
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Simulated soil pH (analog pin 34) and soil moisture (analog pin 35)
  float soil_ph = 6.0 + (analogRead(34) / 4095.0) * 2.5;
  int soil_moisture = map(analogRead(35), 0, 4095, 15, 85);

  char payload[160];
  snprintf(payload, sizeof(payload),
           "{\"farm_id\":\"F001\",\"village_code\":507241,\"soil_ph\":%.2f,\"soil_moisture\":%d,\"source\":\"simulated_iot\"}",
           soil_ph, soil_moisture);

  client.publish(mqtt_topic, payload);
  Serial.println(payload);
  delay(5000);
}
