#include <WiFi.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Firebase_ESP_Client.h>

// Firebase helper headers
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

// ------------------- USER DETAILS -------------------
#define WIFI_SSID "TEST"
#define WIFI_PASSWORD "12345678"

#define DATABASE_URL "https://smartfarmsystem-2acf6-default-rtdb.asia-southeast1.firebasedatabase.app/" // <-- Replace with your database URL
#define DATABASE_SECRET "FDHrtB5B57AUlWXI1dAjFhBjqrRvHlkCn2JshiU8"  // <-- Replace with your Firebase database secret
// ----------------------------------------------------

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// NRF24L01 setup
RF24 radio(4, 5);  // CE, CSN
const byte address[6] = "node1";

// Data structure
struct SensorData {
  float temperature;
  float humidity;
  int soil;
};

void setup() {
  Serial.begin(115200);

  // Wi-Fi connection
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Wi-Fi connected!");

  // Firebase setup using Legacy Token
  config.database_url = DATABASE_URL;
  config.signer.tokens.legacy_token = DATABASE_SECRET;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  // NRF24 setup
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();

  Serial.println("✅ System Ready: Listening for sensor data...");
}

void loop() {
  if (radio.available()) {
    SensorData data;
    radio.read(&data, sizeof(data));

    Serial.println("\n📡 Data Received:");
    Serial.print("🌡 Temperature: "); Serial.println(data.temperature);
    Serial.print("💧 Humidity: "); Serial.println(data.humidity);
    Serial.print("🌱 Soil Moisture: "); Serial.println(data.soil);

    String path = "/FarmNode1/";

    // Upload Temperature
    if (Firebase.RTDB.setFloat(&fbdo, path + "Temperature", data.temperature)) {
      Serial.println("✅ Temperature uploaded!");
    } else {
      Serial.println("❌ Temp upload failed: " + fbdo.errorReason());
    }

    // Upload Humidity
    if (Firebase.RTDB.setFloat(&fbdo, path + "Humidity", data.humidity)) {
      Serial.println("✅ Humidity uploaded!");
    } else {
      Serial.println("❌ Humidity upload failed: " + fbdo.errorReason());
    }

    // Upload Soil Moisture
    if (Firebase.RTDB.setInt(&fbdo, path + "Soil", data.soil)) {
      Serial.println("✅ Soil Moisture uploaded!");
    } else {
      Serial.println("❌ Soil upload failed: " + fbdo.errorReason());
    }

    Serial.println("-----------------------------");
  }

  delay(5000);
} what type of file is it