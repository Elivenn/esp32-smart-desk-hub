# ESP32 Smart Desk Hub

A small desk assistant I made with an ESP32, OLED screen, DHT11 sensor, buzzer, and a push button. It shows the real time and date over Wi-Fi, reads room temperature and humidity, has a Pomodoro timer, and comes with a simple web page so I can control it from my laptop or phone.

![Web Dashboard](./assets/dashboard.jpg)

## What it does
- **Clock & Date:** Gets the current time and date from the internet over Wi-Fi.
- **Temperature & Humidity:** Reads the room temperature and humidity from the DHT11 sensor every 2 seconds.
- **Pomodoro Timer:** 25-minute study / 5-minute break timer with a progress bar on the OLED and a short buzzer sound when time is up.
- **Note Screen:** Lets me send a note from the web page to the OLED screen (and clear it).
- **Button Control:**
  - Short press switches between screens (Menu, Home, Pomodoro, Note).
  - Long press starts or pauses the Pomodoro timer.
- **Web Page:** Updates the clock, sensor values, and timer live without refreshing the page, and lets me control everything from my browser.

## OLED Screens

![OLED Screens](./assets/oled_screens.png)

## Setup

![Hardware Setup](./assets/setup.jpg)

## Wiring Diagram

![Wiring Diagram](./assets/wiring.svg)

## Pin Connections (ESP32)

| Component | Pin |
| :--- | :--- |
| OLED `VCC` / `GND` | `3V3` / `GND` |
| OLED `SDA` / `SCL` | `D21` / `D22` |
| DHT11 `Pin 1 (VCC)` | `3V3` |
| DHT11 `Pin 2 (DATA)` | `D4` *(with 10kΩ resistor to `3V3`)* |
| DHT11 `Pin 3 (NC)` | Not connected |
| DHT11 `Pin 4 (GND)` | `GND` |
| Buzzer `+` / `-` | `D27` / `GND` |
| Push Button | `D32` & `GND` |

## Libraries
- `Adafruit GFX`
- `Adafruit SSD1306`
- `DHT sensor library` (Adafruit)

## How to Run
1. Open `deskHUB/deskHUB.ino` in Arduino IDE.
2. Put your own 2.4 GHz Wi-Fi name and password in the code.
3. If you're not in GMT+3, change the timezone offset (`3 * 3600`) in `configTime(...)`.
4. Upload it to the ESP32 and open the IP address shown on the OLED screen in your browser.
