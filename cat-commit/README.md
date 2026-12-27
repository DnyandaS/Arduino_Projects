# cat-commit 🐱

An ESP32 desk cat that shows a happy face and a happy sound when you commit and shows an angry face and a buzzer sound when you don't.

## What it does
Every 5 minutes it checks a public GitHub repo for a commit made today (IST).

- Committed: happy cat and a little tune
- No commit: angry cat bouncing with beeps

## Parts
- ESP32 dev board
- 128×64 SSD1306 OLED (I2C)
- HW-508 buzzer module
- Breadboard and jumper wires

## Wiring for oled
| Part | Pin |  ESP32  |
|------|-----|---------|
| OLED | VCC |   3V3   |
| OLED | GND |   GND   |
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |

## wiring for buzzer
| Buzzer | S | GPIO 25 |
| Buzzer | − | GND     |

If the buzzer stays silent, connect its middle pin to 3V3.

## Setup
1. In Arduino IDE, install **esp32 by Espressif Systems** (Boards Manager).
2. Install **Adafruit SSD1306** and its dependencies (Library Manager).
3. Fill in your Wi-Fi name, password, GitHub username and your repo name.
4. Select **ESP32 Dev Module** and upload.

## wifi
Use a 2.4 GHz Wi-Fi network. Because your ESP32 can only use 2.4 GHz Wi-Fi.
The radio built into its chip has no 5 GHz support, so a 5 GHz network is invisible to it, even with the correct password.

## What I learned
Connecting an ESP32 to Wi-Fi, calling the GitHub API, syncing time over the internet and drawing bitmaps on an OLED.
