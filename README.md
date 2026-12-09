# GSM Based OTP Generation

An embedded system that generates a one-time password (OTP) and sends it to a mobile phone through a GSM module. The OTP is also shown on an LCD display.

## Hardware
- LPC21xx (ARM7) microcontroller
- GSM module
- LCD display
- Power supply

## Software
- Embedded C
- Keil uVision / Flash Magic (edit to match your tools)

## Project Files
- `OTP (1).c` - main program
- `pins.h` - pin definitions
- `lcdheaderr.h` - LCD driver functions

## How It Works
1. The microcontroller generates a random OTP.
2. The OTP is sent to the user's mobile number through the GSM module using AT commands.
3. The OTP is shown on the LCD.
4. The user enters the OTP to verify it.

## How to Run
1. Open the project in your IDE.
2. Build the code and generate the hex file.
3. Flash the hex file to the LPC21xx board.
4. Connect the GSM module and LCD as per `pins.h`.
5. Power on the board.

## Author
Vishnupriya R
B.E. Electrical and Electronics Engineerins.
