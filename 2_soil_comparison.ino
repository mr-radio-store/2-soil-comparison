/*
capacitive and moitures soil sensor compare 

Wire Connection
1. Soil Sensor A
Sensor Pin	Connect to Arduino
VCC	5V
GND	GND
AO (Analog Output)	A0
2. Soil Sensor B
Sensor Pin	Connect to Arduino
VCC	5V (same line as A)
GND	GND (same line as A)
AO (Analog Output)	A1
3. OLED wire connecction
Wiring: I2C OLED
OLED Pin	Arduino Uno / Mega
VCC	5V
GND	GND
SDA	A4 (Uno) / 20 (Mega)
SCL	A5 (Uno) / 21 (Mega)

*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define SOIL_SENSOR_A A0
#define SOIL_SENSOR_B A1

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("SSD1306 init failed");
    while (true);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.display();
}

void loop() {
  int valA = analogRead(SOIL_SENSOR_A);
  int valB = analogRead(SOIL_SENSOR_B);

  // Print to Serial Monitor
  Serial.print("Sensor A: ");
  Serial.print(valA);
  Serial.print("  |  Sensor B: ");
  Serial.println(valB);

  display.clearDisplay();

  // Draw A: value and bar
  display.setCursor(0, 0);
  display.print("A: ");
  display.print(valA);
  int barA = map(valA, 1023, 0, 0, 60);
  display.drawRect(60, 0, 60, 8, SSD1306_WHITE);
  display.fillRect(60, 0, barA, 8, SSD1306_WHITE);

  // Draw B: value and bar
  display.setCursor(0, 16);
  display.print("B: ");
  display.print(valB);
  int barB = map(valB, 1023, 0, 0, 60);
  display.drawRect(60, 16, 60, 8, SSD1306_WHITE);
  display.fillRect(60, 16, barB, 8, SSD1306_WHITE);

  // Add title at the bottom
  display.setCursor(15, 54);
  display.print("Soil Moisture Comparison");

  display.display();
  delay(500);  // 500ms delay to match Serial output speed
}
