#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include "DHT.h"

#define DHTPIN 18      // D2 on extension board
#define DHTTYPE DHT11  // or DHT22
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define LED_PIN 19
#define POT_PIN 35     // Analog pin for potentiometer (goal temp)

DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(LED_PIN, OUTPUT);

  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Temp Monitor Ready");
  display.display();
  delay(2000);
}

// Function to read potentiometer and map to desired temperature
float readDesiredTemp() {
  int potValue = analogRead(POT_PIN);   // 0 - 4095
  float temp = map(potValue, 0, 4095, 150, 300) / 10.0;  // Map 0-4095 to 15-30°C
  return temp;
}

void loop() {
  delay(2000);
  float temp = dht.readTemperature();

  if (isnan(temp)) {
    Serial.println("Sensor read error!");
    return;
  }

  // Adjust inaccurate measure
  temp -= 3.5;

  // Read desired temperature from potentiometer
  float desiredTemp = readDesiredTemp();

  Serial.print("Current Temp: ");
  Serial.print(temp);
  Serial.print("°C | Desired Temp: ");
  Serial.println(desiredTemp);

  // Control LED
  if(temp < desiredTemp) {
    digitalWrite(LED_PIN, HIGH); // Turn LED on
  } else {
    digitalWrite(LED_PIN, LOW);  // Turn LED off
  }

  // Display on OLED
  display.clearDisplay();
  display.setTextSize(1.7);

  display.setCursor(0, 0);
  display.print("Now: ");
  display.print(temp);
  display.println(" C");

  display.setCursor(0, 30);
  display.print("Goal: ");
  display.print(desiredTemp);
  display.println(" C");

  display.display();
}
