# PPG Heart Rate Monitor with OLED Waveform Display

This project is an Arduino-based real-time PPG heart rate monitoring system. It reads pulse sensor data, detects heartbeat peaks, calculates BPM, and displays both the heart rate and live PPG waveform on a 0.96-inch SSD1306 OLED display.

## Project Overview

The system uses a PPG pulse sensor connected to the analog input of an Arduino. The analog signal is processed using a threshold-based beat detection method. The calculated BPM is displayed on the OLED screen along with a real-time waveform, making the project similar to a compact biomedical monitoring display.

## Features

- Real-time PPG signal reading
- Heartbeat detection using threshold logic
- BPM calculation
- Live waveform plotting on OLED
- Reference line for signal visualization
- Compact embedded biomedical monitoring system
- Simple Arduino-based implementation

## Components Used

- Arduino UNO / Arduino Nano
- PPG Pulse Sensor
- 0.96 inch OLED Display SSD1306 I2C
- Jumper wires
- Breadboard
- USB cable

## Circuit Connections

### Pulse Sensor

| Pulse Sensor Pin | Arduino Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| Signal | A0 |

### OLED Display SSD1306 I2C

| OLED Pin | Arduino UNO/Nano Pin |
|---|---|
| VCC | 5V / 3.3V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

## Libraries Required

Install these libraries in Arduino IDE:

- Adafruit GFX Library
- Adafruit SSD1306
- Wire Library

## Working Principle

1. The PPG sensor detects blood volume changes from the fingertip.
2. Arduino reads the analog PPG signal through pin A0.
3. The signal is compared with a threshold value.
4. When the signal crosses the threshold, a heartbeat is detected.
5. Time interval between two beats is used to calculate BPM.
6. The OLED displays BPM and real-time waveform.

## Code File

Main Arduino code:

```text
PPG_Heart_Rate_Monitor.ino