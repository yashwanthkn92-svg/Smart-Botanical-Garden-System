/*
  Project: Smart Botanical Garden System Using ESP32
  Functions: soil moisture, DHT11, SSD1306 OLED, automatic pump relay.

  IMPORTANT:
  - Confirm pin numbers against your actual wiring.
  - Calibrate SOIL_DRY_RAW and SOIL_WET_RAW for your sensor.
  - Never connect a pump directly to an ESP32 GPIO. Use a suitable relay/driver
    and a separately rated pump power supply.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// Change these pins to match your wiring.
#define SOIL_SENSOR_PIN 34
#define DHT_PIN         4
#define DHT_TYPE        DHT11
#define RELAY_PIN       26
#define OLED_SDA        21
#define OLED_SCL        22

// Most relay modules are active LOW. Change if yours is active HIGH.
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDRESS  0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHT_PIN, DHT_TYPE);

// EXAMPLE calibration values only: measure your own sensor in dry and wet soil.
const int SOIL_DRY_RAW = 3000;
const int SOIL_WET_RAW = 1200;
const int MOISTURE_THRESHOLD = 40;

bool pumpIsOn = false;
unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL_MS = 2000;

int readSoilMoisturePercent() {
  int rawValue = analogRead(SOIL_SENSOR_PIN);
  int moisture = map(rawValue, SOIL_DRY_RAW, SOIL_WET_RAW, 0, 100);
  return constrain(moisture, 0, 100);
}

void setPump(bool turnOn) {
  pumpIsOn = turnOn;
  digitalWrite(RELAY_PIN, turnOn ? RELAY_ON : RELAY_OFF);
}

void showReadings(int moisture, float temperature, float humidity) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("SMART BOTANICAL GARDEN");

  display.setCursor(0, 16);
  display.print("Soil: ");
  display.print(moisture);
  display.println("%");

  display.setCursor(0, 29);
  display.print("Temp: ");
  if (isnan(temperature)) display.println("Sensor error");
  else {
    display.print(temperature, 1);
    display.println(" C");
  }

  display.setCursor(0, 42);
  display.print("Humidity: ");
  if (isnan(humidity)) display.println("Sensor error");
  else {
    display.print(humidity, 1);
    display.println("%");
  }

  display.setCursor(0, 55);
  display.print("Pump: ");
  display.println(pumpIsOn ? "ON" : "OFF");
  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);                 // Pump OFF at startup
  analogReadResolution(12);       // ESP32 ADC: 0-4095

  Wire.begin(OLED_SDA, OLED_SCL);
  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED initialization failed. Check wiring/address.");
    while (true) delay(1000);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Smart Botanical");
  display.println("Garden System");
  display.println("Initializing...");
  display.display();
  delay(1500);
}

void loop() {
  if (millis() - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = millis();

    int soilMoisture = readSoilMoisturePercent();
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Pump ON below 40%; pump OFF at or above 40%.
    if (soilMoisture < MOISTURE_THRESHOLD) setPump(true);
    else setPump(false);

    showReadings(soilMoisture, temperature, humidity);

    Serial.print("Soil Moisture: ");
    Serial.print(soilMoisture);
    Serial.print("% | Temperature: ");
    Serial.print(temperature);
    Serial.print(" C | Humidity: ");
    Serial.print(humidity);
    Serial.print("% | Pump: ");
    Serial.println(pumpIsOn ? "ON" : "OFF");
  }
}
