#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>

#define SS_PIN 10   // SDA pin
#define RST_PIN 9   // RST pin
MFRC522 rfid(SS_PIN, RST_PIN);

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo doorServo;
const int servoPin = A1;

// 360-degree servo settings
const int stopSpeed = 90;
const int openDirection = 130;
const int closeDirection = 50;
const int moveTimeMs = 800;

bool isDoorOpen = false;

const int buzzerPin1 = A2;
const int buzzerPin2 = A3;

const byte ROWS = 4;
const byte COLS = 4;
char hexaKeys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {8, 7, 6, 5};
byte colPins[COLS] = {4, 3, 2, A0};
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

String whiteCardUID = "22 E3 31 03";
String correctPass = "1234";
String enteredPass = "";

// Rotate the continuous-rotation servo for a set time, then stop and detach it.
void spinServo360(int directionSpeed, int duration) {
  doorServo.attach(servoPin);
  doorServo.write(directionSpeed);
  delay(duration);
  doorServo.write(stopSpeed);
  delay(100);
  doorServo.detach();
}

void loudBeep(int frequency, int durationMs) {
  long delayMicros = 1000000L / frequency / 2;
  long cycles = (long)frequency * durationMs / 1000;
  for (long i = 0; i < cycles; i++) {
    digitalWrite(buzzerPin1, HIGH);
    digitalWrite(buzzerPin2, LOW);
    delayMicroseconds(delayMicros);
    digitalWrite(buzzerPin1, LOW);
    digitalWrite(buzzerPin2, HIGH);
    delayMicroseconds(delayMicros);
  }
  digitalWrite(buzzerPin1, LOW);
  digitalWrite(buzzerPin2, LOW);
}

void showHomeScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (isDoorOpen) {
    lcd.print("Door is OPEN");
    lcd.setCursor(0, 1);
    lcd.print("PIN/Card to Lock");
  } else {
    lcd.print("Scan Card or PIN");
    lcd.setCursor(0, 1);
  }
}

void toggleDoor() {
  lcd.clear();
  if (!isDoorOpen) {
    isDoorOpen = true;
    lcd.setCursor(0, 0);
    lcd.print("Door Unlocked!");
    lcd.setCursor(0, 1);
    lcd.print("Welcome!");
    loudBeep(2000, 120);
    delay(50);
    loudBeep(2800, 250);
    spinServo360(openDirection, moveTimeMs);
  } else {
    isDoorOpen = false;
    lcd.setCursor(0, 0);
    lcd.print("Door Locked!");
    lcd.setCursor(0, 1);
    lcd.print("Goodbye!");
    loudBeep(2800, 120);
    delay(50);
    loudBeep(2000, 250);
    spinServo360(closeDirection, moveTimeMs);
  }

  delay(1000);
  enteredPass = "";
  showHomeScreen();
}

void accessDenied(String reason) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Denied!");
  lcd.setCursor(0, 1);
  lcd.print(reason);

  loudBeep(1500, 500);

  delay(1500);
  enteredPass = "";
  showHomeScreen();
}

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  doorServo.attach(servoPin);
  doorServo.write(stopSpeed);
  delay(100);
  doorServo.detach();

  pinMode(buzzerPin1, OUTPUT);
  pinMode(buzzerPin2, OUTPUT);
  digitalWrite(buzzerPin1, LOW);
  digitalWrite(buzzerPin2, LOW);

  pinMode(RST_PIN, OUTPUT);
  digitalWrite(RST_PIN, HIGH);

  SPI.begin();
  rfid.PCD_Init();

  showHomeScreen();
}

void loop() {
  byte v = rfid.PCD_ReadRegister(rfid.VersionReg);
  if (v == 0x00 || v == 0xFF) {
    digitalWrite(RST_PIN, LOW);
    delay(10);
    digitalWrite(RST_PIN, HIGH);
    delay(20);
    rfid.PCD_Init();
  }

  char key = customKeypad.getKey();
  if (key) {
    loudBeep(2500, 60);

    if (isDoorOpen && enteredPass.length() == 0 && key != '#' && key != '*') {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enter PIN to Lock");
      lcd.setCursor(0, 1);
    }

    if (key == '#') {
      if (enteredPass == correctPass) {
        toggleDoor();
      } else {
        accessDenied("Wrong Password!");
      }
    } else if (key == '*') {
      enteredPass = "";
      loudBeep(1800, 120);
      showHomeScreen();
    } else {
      if (enteredPass.length() < 16) {
        enteredPass += key;
        lcd.print("*");
      }
    }
  }

  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    String content = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      content.concat(String(rfid.uid.uidByte[i] < 0x10 ? " 0" : " "));
      content.concat(String(rfid.uid.uidByte[i], HEX));
    }
    content.toUpperCase();
    content = content.substring(1);

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();

    if (content == whiteCardUID) {
      toggleDoor();
    } else {
      accessDenied("Invalid Card!");
    }
  }
}
