# Smart Botanical Garden System Using ESP32

## Project Overview

The **Smart Botanical Garden System** is an IoT-based gardening project
designed to monitor plant conditions and automate watering. An ESP32
microcontroller reads soil moisture and temperature/humidity data. When
the soil becomes too dry, the system switches on a water pump through a
relay module. The system displays sensor information on an OLED display.

## Objectives

-   Monitor soil moisture continuously.
-   Measure temperature and humidity.
-   Automatically switch the water pump based on soil moisture.
-   Display sensor readings and pump status on an OLED display.
-   Use a solar panel as part of the power arrangement.

## Hardware Components

-   ESP32 development board
-   Soil moisture sensor
-   DHT11 temperature and humidity sensor
-   Relay module
-   Water pump
-   OLED display (SSD1306, 128 × 64)
-   Solar panel
-   5 V power supply / suitable buck converter
-   Connecting wires and other required accessories

## System Working

1.  The soil moisture sensor measures the moisture level in the soil.
2.  The DHT11 sensor measures temperature and humidity.
3.  The ESP32 reads the sensor values.
4.  If the calculated soil moisture is **below 40%**, the ESP32 switches
    the pump ON through the relay.
5.  If the soil moisture is **40% or above**, the ESP32 switches the
    pump OFF.
6.  Sensor readings and pump status are shown on the OLED display.

> **Note:** The 40% threshold and sensor calibration values may need
> adjustment for the actual soil, sensor and wiring.

## Example Pin Configuration

The following pin assignments match the example ESP32 Arduino sketch
provided with this repository. Confirm them against your actual circuit
before uploading.

  Component                              ESP32 pin
  ------------------------------------ -----------
  Soil moisture sensor analog output       GPIO 34
  DHT11 data                                GPIO 4
  Relay input                              GPIO 26
  OLED SDA                                 GPIO 21
  OLED SCL                                 GPIO 22

## Software Requirements

-   Arduino IDE
-   ESP32 board support package for Arduino IDE
-   Adafruit GFX Library
-   Adafruit SSD1306 Library
-   DHT sensor library by Adafruit

## How to Use

1.  Install the Arduino IDE.
2.  Install ESP32 board support in the Arduino IDE.
3.  Install the libraries listed above using **Library Manager**.
4.  Open the `.ino` source file in the Arduino IDE.
5.  Check that the pin assignments match your circuit.
6.  Calibrate the soil moisture sensor's dry and wet readings in the
    source code.
7.  Select the correct ESP32 board and COM port.
8.  Upload the sketch and open Serial Monitor to view the readings.

## Repository Contents

Add your project files to this repository, for example:

-   `Smart_Botanical_Garden_ESP32.ino` -- ESP32 Arduino example source
    code
-   `README.md` -- Project documentation
-   `project-report.pdf` -- College project report (if you are allowed
    to share it)
-   `images/` -- Circuit diagram and project photographs

## Safety Notes

-   Do not connect the water pump directly to an ESP32 GPIO pin.
-   Use a relay or suitable driver and a power supply rated for the
    pump.
-   Check the relay module's voltage and trigger logic before connecting
    it.
-   Keep water away from exposed electrical connections and use
    appropriate insulation and supervision.

## Important Project Note

The example sketch in this repository is a starter implementation based
on the project description. It may not be the original code used in the
college prototype. Verify the wiring, calibration values, relay logic
and component models before using it.

## Author

**Project:** Smart Botanical Garden System Using ESP32\
**Project type:** Embedded Systems / IoT

------------------------------------------------------------------------

If you improve this project, you can update this README with your final
circuit diagram, actual pin connections, photographs, test results and
team details.
