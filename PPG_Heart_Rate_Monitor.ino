/*
  PPG Heart Rate Monitor with OLED Waveform Display

  Description:
  This project reads pulse sensor data through an analog input,
  detects heart beats, calculates BPM, and displays both BPM and
  real-time PPG waveform on a 0.96-inch SSD1306 OLED display.

  Board: Arduino UNO / Nano
  Sensor: Pulse Sensor / PPG Sensor
  Display: 0.96 inch OLED SSD1306 I2C
  Author: Umar Fazil K
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int pulsePin = A0;
int threshold = 520;

unsigned long lastBeat = 0;
int bpm = 0;

int xPos = 0;
int prevY = 40;

// Reference line position
int refLine = 42;

void setup()
{
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
}

void loop()
{
  int value = analogRead(pulsePin);

  // Beat detection
  if (value > threshold && millis() - lastBeat > 300)
  {
    int interval = millis() - lastBeat;
    lastBeat = millis();

    bpm = 60000 / interval;

    if (bpm < 50 || bpm > 150)
    {
      bpm = 0;
    }
  }

  // Map PPG signal around reference line
  int y = map(value, 300, 800, refLine + 15, refLine - 15);

  // Draw waveform
  display.drawLine(xPos - 1, prevY, xPos, y, WHITE);

  prevY = y;
  xPos++;

  // Clear screen when waveform reaches end
  if (xPos >= 128)
  {
    xPos = 0;
    display.clearDisplay();
  }

  // Draw reference line
  display.drawLine(0, refLine, 127, refLine, WHITE);

  // Display BPM
  display.fillRect(0, 0, 128, 20, BLACK);
  display.setTextSize(2);
  display.setCursor(10, 0);
  display.print(bpm);
  display.print(" BPM");

  display.display();

  delay(15);
}