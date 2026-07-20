# Smart Student Attendance Monitoring System

A mini Arduino-based attendance system that uses RFID cards to automatically record student attendance.

## Features

- RFID attendance
- Arduino Uno
- DS3231 RTC for date & time
- 16×2 I2C LCD display
- Buzzer indication
- Serial Monitor logging

## Hardware

- Arduino Uno
- RC522 RFID Reader
- DS3231 RTC Module
- 16×2 I2C LCD
- Active Buzzer
- RFID Cards

## Libraries

- SPI
- MFRC522
- Wire
- RTClib
- LiquidCrystal_I2C

## Working

1. Scan RFID card.
2. Arduino verifies the card.
3. LCD displays student name and status.
4. RTC records date and time.
5. Buzzer confirms attendance.
6. Attendance is shown on the Serial Monitor.

## Applications

- Schools
- Colleges
- Office Attendance

## Author

**P. Kishore**
