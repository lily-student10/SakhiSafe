# SakhiSafe

### IoT-Based Personal Safety Alert System

SakhiSafe is an IoT-based personal safety project designed to send emergency notifications when a user presses a dedicated SOS button.

Built using the NodeMCU ESP8266, the system connects to Wi-Fi and uses the ntfy notification service to deliver emergency alerts to a subscribed mobile device.

The GPS-enabled version integrates a NEO-6M GPS module to obtain geographical coordinates and include a Google Maps location link in the emergency notification.

## Features

- Dedicated emergency SOS button.
- Wireless connectivity using ESP8266 Wi-Fi.
- Instant emergency notifications through ntfy.
- GPS integration using the NEO-6M module.
- Latitude and longitude extraction using TinyGPS++.
- Google Maps location link in SOS notifications.
- Button debouncing to prevent accidental repeated triggers.
- Five-second alert cooldown.
- GPS status diagnostics through Serial Monitor.

## Hardware Requirements

| Component         | Purpose                  |
| ----------------- | ------------------------ |
| NodeMCU ESP8266   | Main microcontroller     |
| Push button       | Emergency SOS activation |
| NEO-6M GPS module | Location tracking        |
| USB cable         | Power and programming    |

## Pin Connections

### SOS Button

| NodeMCU Pin | Connection            |
| ----------- | --------------------- |
| D5          | Push button           |
| GND         | Other button terminal |

The firmware uses `INPUT_PULLUP`, so pressing the button produces a LOW signal.

### GPS Module

| GPS Pin | NodeMCU Pin |
| ------- | ----------- |
| TX      | D6 (GPIO12) |
| RX      | D7 (GPIO13) |

GPS communication uses SoftwareSerial at 9600 baud.

Check your GPS module's voltage requirements before connecting its power supply.

## Software and Technologies

- Arduino IDE
- ESP8266 Arduino Core
- C++
- ESP8266WiFi
- ESP8266HTTPClient
- TinyGPS++
- SoftwareSerial
- ntfy notification service
- HTTPS communication using BearSSL

## How It Works

1. The NodeMCU connects to the configured Wi-Fi network.
2. The GPS module continuously provides location data.
3. TinyGPS++ processes the incoming GPS information.
4. When the SOS button is pressed, the firmware prepares an emergency notification.
5. If a valid and sufficiently recent GPS location is available, the notification includes latitude, longitude and a Google Maps link.
6. If GPS coordinates are unavailable, the notification indicates that location could not be obtained.
7. The notification is sent through ntfy to the subscribed device.

## GPS Testing Status

The GPS module has successfully communicated with the NodeMCU, and GPS diagnostic information is available through the Serial Monitor.

However, GPS reception can be limited indoors, so outdoor testing is required to confirm accurate coordinate acquisition and location sharing.

## Setup and Installation

### 1. Install Arduino IDE

Install the Arduino IDE and configure ESP8266 board support.

### 2. Install Required Libraries

Install:

- TinyGPS++
- ESP8266 board package

Other ESP8266 networking libraries are included with the board package.

### 3. Configure Credentials

Before uploading the firmware, configure:

- Wi-Fi SSID
- Wi-Fi password
- ntfy topic

Keep actual credentials and private notification topics out of public repositories.

### 4. Upload Firmware

1. Connect the NodeMCU ESP8266 to your computer.
2. Open `firmware/SakhiSafe_GPS.ino`.
3. Select the appropriate ESP8266 board and COM port.
4. Upload the firmware.
5. Open Serial Monitor at 115200 baud.

### 5. Test the System

- Verify Wi-Fi connectivity.
- Check GPS diagnostic output.
- Test the SOS button.
- Confirm that the notification reaches the subscribed mobile device.
- Test GPS coordinate acquisition outdoors.

## Project Objective

SakhiSafe explores how IoT technology can support personal safety through accessible emergency alert systems.

The project demonstrates the integration of embedded systems, wireless communication, GPS technology and mobile notifications.

---

**Developed as an academic IoT mini-project.**
