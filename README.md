# Smart Door Security System

An Arduino-based smart door access-control prototype that allows the door to be unlocked and locked using either an authorized RFID card or a keypad PIN.

## Project features

- RFID card authentication using the MFRC522 module.
- PIN entry through a 4x4 keypad.
- 16x2 I2C LCD messages for access and door status.
- Continuous-rotation servo motor to operate the door mechanism.
- Buzzer feedback for key presses, successful access, and denied access.
- The door can be toggled between locked and unlocked states.

## Main components

- Arduino board
- MFRC522 RFID reader and RFID card
- 4x4 matrix keypad
- 16x2 LCD with I2C module
- Continuous-rotation servo motor
- Buzzer
- Jumper wires and breadboard / prototype frame

## How it works

1. The system starts and displays a prompt on the LCD.
2. The user can present the registered RFID card or enter the PIN using the keypad.
3. If the credential is accepted, the servo runs for a configured time to operate the door and the LCD displays the new state.
4. If the credential is not accepted, the LCD displays an access-denied message and the buzzer sounds.
5. The keypad's `*` key clears the entered PIN, while `#` submits it.

## Arduino libraries

The sketch uses:
- SPI
- MFRC522
- Wire
- LiquidCrystal_I2C
- Keypad
- Servo

## Source code

The Arduino sketch is available in [Smart_Door.ino](./Smart_Door.ino).

## Prototype security note

The sample RFID UID and PIN are stored directly in the sketch for demonstration. Change these values before testing with your own card and PIN. This is an educational prototype, not a production-grade security system.
