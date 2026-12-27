## tilt-game 🎮

A tiny maze game on an ESP32. Tilt the MPU-6050 to roll the ball to the goal to win.

## Parts
ESP32, 128×64 SSD1306 OLED, MPU-6050, buzzer, breadboard, jumper wires

## Wiring
|      Part pin    |    ESP32    |
|------------------|-------------|
| OLED and MPU VCC |     3V3     |
| OLED and MPU GND |     GND     |
| OLED and MPU SDA |   GPIO 21   |
| OLED and MPU SCL |   GPIO 22   |

## wiring for buzzer
| Buzzer S | GPIO 25 |
| Buzzer − |   GND   |

## Run it
Install the **esp32** board package and **Adafruit SSD1306** library, select **ESP32 Dev Module** and upload.

## What I learned
- Reading tilt data from an MPU-6050 over I2C
- Sharing the same I2C pins between a sensor and a display
- Drawing and moving objects on an OLED
- Detecting collisions with walls
- Fixing swapped axes when the sensor is mounted sideways
