# Fingerprint-Based Smart Attendance System
![Prototype](images/WhatsApp Image 2026-12-16 at 12.56.27.jpeg)

STM32 NUCLEO-C031C6 + R307S fingerprint sensor + SSD1306 OLED + buzzer.
Marks PRESENT / ABSENT and logs to Google Sheets.

## Features
- Enroll with a short button press
- Attendance with name shown on the OLED
- Absent report with a 1-second hold
- Logging to Google Sheets via Python and Google Apps Script

## Hardware
- STM32 NUCLEO-C031C6
- R307S fingerprint module (USART1: PB6 TX, PB7 RX, 57600 baud)
- SSD1306 OLED 128x64 (I2C1: PB8 SCL, PB9 SDA)
- Buzzer (PB0), user button (PC13)

## How to run
1. Open the project in STM32CubeIDE, build and flash.
2. Create the Google Sheet and deploy google_apps_script.js as a web app.
3. Put the web app URL in pc_logger/logger.py and run: python logger.py
