#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <DHT.h>

// NRF24 setup
RF24 radio(9, 10);  // CE, CSN
const byte address[6] = "node1";

// DHT setup
#define DHTPIN 2
#define DHTTYPE DHT11  // or DHT22 if you’re using that
DHT dht(DHTPIN, DHTTYPE);

// Soil moisture sensor
#define SOIL_PIN A0

// Structure to send
struct SensorData {
  float temperature;
  float humidity;
  int soil;
};

SensorData data;

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();

  Serial.println("📡 Transmitter Ready!");
}

void loop() {
  data.temperature = dht.readTemperature();
  data.humidity = dht.readHumidity();
  data.soil = analogRead(SOIL_PIN);

  // Debug print
  Serial.print("🌡 Temp: "); Serial.print(data.temperature);
  Serial.print("  💧 Humidity: "); Serial.print(data.humidity);
  Serial.print("  🌱 Soil: "); Serial.println(data.soil);

  // Send data
  bool sent = radio.write(&data, sizeof(data));
  if (sent)
    Serial.println("✅ Data sent successfully!");
  else
    Serial.println("❌ Data send failed!");

  delay(2000);
}