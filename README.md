# RFID Attendance & Access Control System

An Arduino-based RFID attendance and access-control prototype using an RC522 RFID reader and a 16×2 I2C LCD.

## 📌 Project Overview

This project demonstrates how RFID technology can be used to identify registered users.

When an RFID card or key fob is scanned, the RC522 reader retrieves its unique identifier (UID). The Arduino compares the UID with registered IDs and displays the result on the LCD.

### Current Workflow

```text
Scan RFID
    ↓
Read UID
    ↓
Compare with registered UID
    ↓
┌───────────────────┐
│                   │
Authorized       Unknown
│                   │
↓                   ↓
Welcome           Access Denied
ACTIVE
```

## 🎯 Aim

To build a simple automated attendance and access-control system that identifies registered users using RFID and provides visual feedback through an LCD.

## 🛠️ Components

| Component         | Quantity | Purpose                   |
| ----------------- | -------: | ------------------------- |
| Arduino Uno       |        1 | Main controller           |
| RC522 RFID Reader |        1 | Reads RFID cards/key fobs |
| RFID Card         |        1 | Registered identity       |
| RFID Key Fob      |        1 | Registered identity       |
| I2C 16×2 LCD      |        1 | Displays system messages  |

## 🔌 Connections

### RC522 → Arduino Uno

| RC522    | Arduino Uno |
| -------- | ----------- |
| SDA / SS | D10         |
| SCK      | D13         |
| MOSI     | D11         |
| MISO     | D12         |
| RST      | D7          |
| 3.3V     | 3.3V        |
| GND      | GND         |

### I2C LCD → Arduino Uno

| LCD | Arduino Uno |
| --- | ----------- |
| VCC | 5V          |
| GND | GND         |
| SDA | A4          |
| SCL | A5          |

## 💻 Software

* Arduino IDE
* Arduino Uno
* SPI library
* MFRC522 library
* Wire library
* LiquidCrystal_I2C library

## 🆔 Registered RFID IDs

The current prototype contains two registered RFID identities:

* RFID Card: `E7 98 D6 05`
* RFID Key Fob: `97 0C 98 04`

These values are stored in the Arduino program and used for authorization.

## ⚙️ How It Works

1. The Arduino initializes the RC522 RFID reader.
2. The LCD displays the system's home screen.
3. The system waits for an RFID card or key fob.
4. The RC522 reads the RFID UID.
5. The Arduino compares the UID with the registered UIDs.
6. If the UID matches, the LCD displays `Welcome Adam` and `Status: ACTIVE`.
7. If the UID does not match, the LCD displays `Unknown Card` and `Access Denied`.
8. The system returns to the scanning screen.

## 📂 Files

```text
RFID-Attendance-System/
│
├── Attendance System.ino
├── README.md
└── RFID-Attendance-System-Documentation.docx
```

## 🧪 Project Status

**Current Status: 🟢 Working Prototype**

### Working

* [x] RC522 RFID reader
* [x] RFID UID detection
* [x] RFID card recognition
* [x] RFID key-fob recognition
* [x] UID authorization
* [x] I2C LCD
* [x] Authorized-user display
* [x] Unknown-card rejection

### Planned

* [ ] Green LED for authorized access
* [ ] Red LED for denied access
* [ ] Buzzer feedback
* [ ] Different user names for different RFID IDs
* [ ] Keypad PIN fallback
* [ ] Attendance time/date
* [ ] Electronic door lock
* [ ] Attendance logging
* [ ] ESP32/cloud database integration
* [ ] Physical enclosure

## 📚 Documentation

The detailed project documentation contains:

* Project aim and use cases
* Component explanations
* Wiring diagrams/connections
* Full source code
* Testing results
* Troubleshooting history
* Problems encountered
* Lessons learned
* Future improvements
* Project progress

See:

**`RFID-Attendance-System-Documentation.docx`**

## ⚠️ Security Note

This project is an educational prototype.

The system currently uses RFID UID comparison for identification. UID-only authentication should not be considered strong security for a real-world access-control system because some RFID identifiers may be copied or emulated.

For a production system, stronger authentication and appropriate security measures would be required.

## 🧠 What I Learned

* How the RC522 communicates with Arduino using SPI.
* How to read RFID UIDs.
* How to identify different RFID cards and key fobs.
* How to compare a scanned UID with stored values.
* How to use an I2C LCD with Arduino.
* How multiple hardware components can work together in one system.
* How to troubleshoot RFID communication and wiring problems.

## 🚀 Future Goal

The long-term goal is to expand this prototype into a more complete attendance and access-control system with:

```text
RFID
  ↓
User Identification
  ↓
Attendance Record
  ↓
Date + Time
  ↓
Access Decision
  ↓
LED + Buzzer
  ↓
Electronic Lock
  ↓
Database / Cloud
```

---

**Project:** RFID Attendance & Access Control System
**Platform:** Arduino Uno
**Main Hardware:** RC522 RFID + I2C 16×2 LCD
**Status:** Working Prototype
**Repository:** `RFID-Attendance-System`
