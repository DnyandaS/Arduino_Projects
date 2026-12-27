#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
const int BUZZER = 25;
float x = 8, y = 8;   // start

// each wall: x, y, width, height
int walls[3][4] = {{30, 0, 3, 44}, {62, 20, 3, 44}, {94, 0, 3, 44}};

bool hitsWall(float bx, float by) {
  for (int i = 0; i < 3; i++) {
    int* w = walls[i];
    if (bx + 2 >= w[0] && bx - 2 < w[0] + w[2] &&
        by + 2 >= w[1] && by - 2 < w[1] + w[3]) return true;
  }
  return false;
}

void winTune() {
  int notes[] = {1047, 1319, 1568, 2093};
  for (int i = 0; i < 4; i++) {
    tone(BUZZER, notes[i]);
    delay(150);
  }
  noTone(BUZZER);
}

void setup() {
  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();
}

void loop() {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(0x68, 4);
  int16_t ax = Wire.read() << 8;
  ax |= Wire.read();
  int16_t ay = Wire.read() << 8;
  ay |= Wire.read();

  float nx = constrain(x - constrain(ax / 6000.0, -2, 2), 2, 125);
  float ny = constrain(y - constrain(ay / 6000.0, -2, 2), 2, 61);
  if (!hitsWall(nx, y)) x = nx;   // checked separately so it slides
  if (!hitsWall(x, ny)) y = ny;

  display.clearDisplay();
  for (int i = 0; i < 3; i++)
    display.fillRect(walls[i][0], walls[i][1], walls[i][2], walls[i][3], SSD1306_WHITE);
  display.drawRect(112, 48, 14, 14, SSD1306_WHITE);   // goal
  display.fillCircle(x, y, 2, SSD1306_WHITE);
  display.display();

  if (x > 112 && y > 48) {   // reached the goal
    winTune();
    delay(1000);
    x = 8;
    y = 8;
  }
  delay(10);
}