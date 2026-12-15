/*
  Mechanical Seven Segment Display
  Arduino UNO + PCA9685 16-channel servo controller + 7 servo motors

  Each segment (a-g) is a paper-covered cardboard strip fixed to a servo.
  The program counts 0 to 9 and moves only the servos whose state changes.
  Uses only the built-in Wire library (no Adafruit library needed).
*/

#include <Wire.h>

#define PCA_ADDR 0x40
#define SERVOMIN 150  // pulse value for -90 degree
#define SERVOMAX 600  // pulse value for +90 degree

// Segment order: a b c d e f g -> PCA9685 channel
const byte segChannel[7] = { 0, 1, 2, 3, 4, 5, 6 };

// Angles from -90 to +90 (0 = middle)
// Adjust these per servo if a segment moves the wrong way
//                  a   b   c   d    e    f    g
int showAngle[7] = { 0,  0,  0,  0,   0,   0,   0 };
int hideAngle[7] = { 90, 90, 90, -90, -90, -90, -90 };

// Digit table: a b c d e f g  (1 = segment shown, 0 = hidden)
const byte digits[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}  // 9
};

int currentDigit = 8; // at start all segments are at 0 = all shown (same as digit 8)

void writeReg(byte reg, byte val) {
  Wire.beginTransmission(PCA_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission();
}

void pcaInit() {
  writeReg(0x00, 0x10); // sleep
  writeReg(0xFE, 121);  // 50 Hz
  writeReg(0x00, 0x00); // wake
  delay(5);
  writeReg(0x00, 0xA0); // restart + auto increment
}

void setPWM(byte ch, int on, int off) {
  Wire.beginTransmission(PCA_ADDR);
  Wire.write(0x06 + 4 * ch);
  Wire.write(on & 0xFF);
  Wire.write(on >> 8);
  Wire.write(off & 0xFF);
  Wire.write(off >> 8);
  Wire.endTransmission();
}

void moveServo(byte ch, int angle) {
  angle = constrain(angle, -90, 90);
  setPWM(ch, 0, map(angle, -90, 90, SERVOMIN, SERVOMAX));
}

void showDigit(int n) {
  for (int s = 0; s < 7; s++) {
    bool wasOn = digits[currentDigit][s];
    bool nowOn = digits[n][s];
    if (wasOn != nowOn) {
      moveServo(segChannel[s], nowOn ? showAngle[s] : hideAngle[s]);
      delay(300); // move one servo at a time to keep the current low
    }
  }
  currentDigit = n;
}

void setup() {
  delay(1000); // let the power become stable
  Wire.begin();
  pcaInit();
  delay(10);

  // Start: all servos at 0 degree (all segments visible)
  for (int s = 0; s < 7; s++) {
    moveServo(segChannel[s], 0);
    delay(200);
  }
  delay(1500);
}

void loop() {
  for (int n = 0; n <= 9; n++) {
    showDigit(n);
    delay(2500);
  }
}
