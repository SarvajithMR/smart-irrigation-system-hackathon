#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// =================================
// OLED CONFIGURATION
// =================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// =================================
// SENSOR PINS
// =================================

#define SOIL_SENSOR 34
#define WATER_SENSOR 35

// =================================
// CALIBRATION VALUES
// Replace with actual readings
// =================================

// Soil sensor
int SOIL_DRY_VALUE = 3000;
int SOIL_WET_VALUE = 1200;

// Water sensor
int WATER_DRY_VALUE = 1000;
int WATER_WET_VALUE = 3000;

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  // OLED I2C CONNECTION
  Wire.begin(21, 22);

  // ESP32 ADC CONFIGURATION
  analogReadResolution(12);

  // START OLED
  if (!display.begin(
    SSD1306_SWITCHCAPVCC,
    OLED_ADDRESS
  )) {

    Serial.println("OLED NOT FOUND!");

    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(5, 10);
  display.println("SMART");
  display.setCursor(5, 32);
  display.println("MONITOR");

  display.display();

  delay(2000);
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  // READ BOTH SENSORS
  int soilValue = analogRead(SOIL_SENSOR);
  int waterValue = analogRead(WATER_SENSOR);

  // =================================
  // SOIL MOISTURE CALCULATION
  // =================================

  int soilMoisture = map(
    soilValue,
    SOIL_DRY_VALUE,
    SOIL_WET_VALUE,
    0,
    100
  );

  soilMoisture = constrain(
    soilMoisture, 0, 100
  );

  String soilStatus;

  if (soilMoisture < 30) {
    soilStatus = "DRY";
  }
  else if (soilMoisture < 70) {
    soilStatus = "MODERATE";
  }
  else {
    soilStatus = "WET";
  }

  // =================================
  // WATER LEVEL CALCULATION
  // =================================

  int waterLevel = map(
    waterValue,
    WATER_DRY_VALUE,
    WATER_WET_VALUE,
    0,
    100
  );

  waterLevel = constrain(
    waterLevel, 0, 100
  );

  String waterStatus;

  if (waterLevel < 30) {
    waterStatus = "LOW";
  }
  else if (waterLevel < 70) {
    waterStatus = "MEDIUM";
  }
  else {
    waterStatus = "HIGH";
  }

  // =================================
  // SERIAL MONITOR
  // =================================

  Serial.println();
  Serial.println("================================");
  Serial.println(" SMART AGRICULTURE MONITOR");
  Serial.println("================================");

  Serial.println("SOIL MOISTURE:");

  Serial.print("Sensor Value: ");
  Serial.println(soilValue);

  Serial.print("Moisture: ");
  Serial.print(soilMoisture);
  Serial.println("%");

  Serial.print("Status: ");
  Serial.println(soilStatus);

  Serial.println("--------------------------------");

  Serial.println("WATER LEVEL:");

  Serial.print("Sensor Value: ");
  Serial.println(waterValue);

  Serial.print("Water Level: ");
  Serial.print(waterLevel);
  Serial.println("%");

  Serial.print("Status: ");
  Serial.println(waterStatus);

  Serial.println("================================");

  // =================================
  // OLED DISPLAY
  // =================================

  display.clearDisplay();

  display.setTextSize(1);

  // TITLE
  display.setCursor(0, 0);
  display.println("SMART AGRI MONITOR");

  display.drawLine(
    0, 11, 127, 11,
    SSD1306_WHITE
  );

  // SOIL INFORMATION
  display.setCursor(0, 15);
  display.print("SOIL: ");
  display.print(soilMoisture);
  display.print("% ");
  display.println(soilStatus);

  display.setCursor(0, 26);
  display.print("Raw: ");
  display.println(soilValue);

  // WATER INFORMATION
  display.setCursor(0, 37);
  display.print("WATER: ");
  display.print(waterLevel);
  display.print("% ");
  display.println(waterStatus);

  display.setCursor(0, 48);
  display.print("Raw: ");
  display.println(waterValue);

  // DISPLAY UPDATE
  display.display();

  delay(1000);
}