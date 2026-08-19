// RFID ATTENDANCE SYSTEM
// RC522 + Arduino Uno + I2C LCD

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ===============================
// RFID CONNECTIONS
// ===============================

#define SS_PIN 10
#define RST_PIN 7

MFRC522 rfid(SS_PIN, RST_PIN);

// ===============================
// LCD
// ===============================

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ===============================
// REGISTERED RFID UIDs
// ===============================

byte cardUID[4] = {
  0xE7, 0x98, 0xD6, 0x05
};

byte keyUID[4] = {
  0x97, 0x0C, 0x98, 0x04
};


// ===============================
// SETUP
// ===============================

void setup()
{
  Serial.begin(9600);

  // Start SPI communication
  SPI.begin();

  // Start RFID reader
  rfid.PCD_Init();

  // Start LCD
  lcd.init();
  lcd.backlight();

  // Display starting screen
  homeScreen();

  Serial.println("RFID Attendance System Ready");
  Serial.println("Scan your RFID card or key fob...");
}


// ===============================
// MAIN LOOP
// ===============================

void loop()
{
  // Check if a new RFID card is present
  if (!rfid.PICC_IsNewCardPresent())
    return;

  // Read the RFID card
  if (!rfid.PICC_ReadCardSerial())
    return;


  // ===============================
  // DISPLAY UID IN SERIAL MONITOR
  // ===============================

  Serial.print("RFID Tag UID:");

  printHex(rfid.uid.uidByte, rfid.uid.size);

  Serial.println();


  // ===============================
  // CHECK AUTHORIZATION
  // ===============================

  if (isAuthorized())
  {
    Serial.println("Authorized");

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Welcome");

    lcd.setCursor(0, 1);
    lcd.print("Adam");

    delay(2000);


    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Status:");

    lcd.setCursor(0, 1);
    lcd.print("ACTIVE");

    delay(2000);
  }

  else
  {
    Serial.println("Unknown Card");

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Unknown Card");

    lcd.setCursor(0, 1);
    lcd.print("Access Denied");

    delay(2500);
  }


  // Return to home screen
  homeScreen();


  // Stop communication with current RFID card
  rfid.PICC_HaltA();
}


// ===============================
// CHECK IF RFID IS AUTHORIZED
// ===============================

bool isAuthorized()
{
  if (compareUID(cardUID))
    return true;

  if (compareUID(keyUID))
    return true;

  return false;
}


// ===============================
// COMPARE STORED UID WITH SCANNED UID
// ===============================

bool compareUID(byte storedUID[])
{
  for (byte i = 0; i < 4; i++)
  {
    if (storedUID[i] != rfid.uid.uidByte[i])
      return false;
  }

  return true;
}


// ===============================
// DISPLAY UID AS HEX
// ===============================

void printHex(byte *buffer, byte bufferSize)
{
  for (byte i = 0; i < bufferSize; i++)
  {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], HEX);
  }
}


// ===============================
// LCD HOME SCREEN
// ===============================

void homeScreen()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Attendance Sys");

  lcd.setCursor(0, 1);
  lcd.print("Scan Your Card");
}