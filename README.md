# ESP32 Temperature Controller Simulation ![Platform](https://img.shields.io/badge/Platform-ESP32-blue) ![Language](https://img.shields.io/badge/Language-C%2B%2B-orange)

A **temperature monitoring and control simulation** using an **ESP32**, **DHT11 sensor**, **OLED display**, and **potentiometer**.
The project simulates heating control with an LED indicator—**no actual boiler or high voltage is involved**.

---

## Table of Contents

* [Overview](#overview)
* [How It Works](#how-it-works)
* [Components](#components)
* [Pin Connections](#pin-connections)
* [Usage](#usage)
* [Key Concepts](#key-concepts)
* [License](#license)

---

## Overview

This project allows you to:

* Read **current temperature** from a DHT11 sensor.
* Set a **desired temperature (goal)** using a 10 kΩ potentiometer.
* Simulate heater activity with an LED indicator.
* Display both **current** and **goal** temperatures on an OLED display.

> **Simulation only:** The LED represents the heating action; no real boiler or relay is connected.

---

## How It Works

1. **Temperature Reading:**

   * ESP32 reads the temperature from the DHT11 sensor every 2 seconds.
   * A calibration offset ensures more accurate readings.

2. **Goal Temperature:**

   * Potentiometer sets the desired temperature.
   * Analog input is read by the ESP32 and mapped to a temperature range (e.g., 15–30 °C).

3. **LED Simulation:**

   * LED turns **ON** if current temperature < goal.
   * LED turns **OFF** if current temperature ≥ goal.
   * This simulates heater control logic.

4. **OLED Display:**

   * Shows **current temperature** and **goal temperature** in an easy-to-read format.

---

## Components

* ESP32 Dev Board
* DHT11 Temperature Sensor
* 0.96" OLED Display (I2C, SSD1306)
* 10 kΩ Potentiometer
* LED (simulated heating indicator)

---

## Pin Connections

| Component       | ESP32 Pin | Notes                      |
| --------------- | --------- | -------------------------- |
| DHT11 DATA      | GPIO18    | Temperature reading        |
| OLED SDA        | GPIO21    | I2C Data                   |
| OLED SCL        | GPIO22    | I2C Clock                  |
| Potentiometer   | GPIO35    | Analog input for goal temp |
| LED (simulated) | GPIO19    | Indicates temp < goal      |

> **Note:** No high-voltage devices are connected; this is a simulation.

---

## Usage

1. Upload the ESP32 code to your board.
2. Turn the potentiometer to set the desired temperature.
3. Observe the OLED display for **current** and **goal** temperatures.
4. The LED will turn on/off to simulate heating control.

---

## Key Concepts

* **Dynamic Goal Temperature:** Adjusted via potentiometer in real time.
* **Visual Feedback:** OLED shows temperatures; LED simulates heater activity.
* **Safe Simulation:** No high-voltage control; perfect for learning and testing logic.

---

## License

This project is open-source and available under the [MIT License](https://opensource.org/licenses/MIT).
