#include <Wire.h>
#include <Servo.h>
#include <Adafruit_TCS34725.h>

Adafruit_TCS34725 colorSensor(
  TCS34725_INTEGRATIONTIME_50MS,
  TCS34725_GAIN_4X
);

Servo redServo;
Servo greenServo;

const uint8_t RED_SERVO_PIN = 9;
const uint8_t GREEN_SERVO_PIN = 10;

// Servo positions
const int RED_HOME_POSITION = 0;
const int RED_SORT_POSITION = 90;

const int GREEN_HOME_POSITION = 0;
const int GREEN_SORT_POSITION = 90;

// Color thresholds
const int BLACK_THRESHOLD = 40;
const int WHITE_THRESHOLD = 180;

const int NUM_READINGS = 5;

bool sensorReady = false;

void setup() {

  Serial.begin(9600);

  redServo.attach(RED_SERVO_PIN);
  greenServo.attach(GREEN_SERVO_PIN);

  redServo.write(RED_HOME_POSITION);
  greenServo.write(GREEN_HOME_POSITION);

  sensorReady = colorSensor.begin();

  if (!sensorReady) {
    Serial.println("TCS34725 NOT FOUND!");
    return;
  }

  Serial.println("COLOR SEED SORTER READY!");
}

void loop() {

  if (!sensorReady) {
    delay(500);
    return;
  }

  unsigned long totalRed = 0;
  unsigned long totalGreen = 0;
  unsigned long totalBlue = 0;
  unsigned long totalClear = 0;

  // Take multiple readings
  for (int i = 0; i < NUM_READINGS; i++) {

    uint16_t r, g, b, c;

    colorSensor.getRawData(&r, &g, &b, &c);

    totalRed += r;
    totalGreen += g;
    totalBlue += b;
    totalClear += c;

    delay(10);
  }

  // Calculate average
  float red = totalRed / (float)NUM_READINGS;
  float green = totalGreen / (float)NUM_READINGS;
  float blue = totalBlue / (float)NUM_READINGS;
  float clear = totalClear / (float)NUM_READINGS;

  Serial.println("----------------------");

  Serial.print("R: ");
  Serial.print(red);

  Serial.print(" G: ");
  Serial.print(green);

  Serial.print(" B: ");
  Serial.print(blue);

  Serial.print(" C: ");
  Serial.println(clear);

  // Normalize RGB
  float totalRGB = red + green + blue;

  if (totalRGB <= 0) {
    Serial.println("COLOR NOT RECOGNIZED");
    delay(300);
    return;
  }

  float rNorm = (red / totalRGB) * 100.0;
  float gNorm = (green / totalRGB) * 100.0;
  float bNorm = (blue / totalRGB) * 100.0;

  Serial.print("R%: ");
  Serial.print(rNorm);

  Serial.print(" G%: ");
  Serial.print(gNorm);

  Serial.print(" B%: ");
  Serial.println(bNorm);

  // Keep servos at home
  redServo.write(RED_HOME_POSITION);
  greenServo.write(GREEN_HOME_POSITION);

  // BLACK DETECTION
  if (clear < BLACK_THRESHOLD) {

    Serial.println("BLACK DETECTED");

  }

  // WHITE DETECTION
  else if (
    clear > WHITE_THRESHOLD &&
    abs((int)rNorm - (int)gNorm) < 8 &&
    abs((int)gNorm - (int)bNorm) < 8
  ) {

    Serial.println("WHITE DETECTED");

  }

  // RED DETECTION
  else if (
    rNorm > gNorm * 1.25 &&
    rNorm > bNorm * 1.25
  ) {

    Serial.println("RED DETECTED");

    redServo.write(RED_SORT_POSITION);
    delay(1000);
    redServo.write(RED_HOME_POSITION);

  }

  // GREEN DETECTION
  else if (
    gNorm > rNorm * 1.25 &&
    gNorm > bNorm * 1.25
  ) {

    Serial.println("GREEN DETECTED");

    greenServo.write(GREEN_SORT_POSITION);
    delay(1000);
    greenServo.write(GREEN_HOME_POSITION);

  }

  // OTHER COLORS
  else {

    Serial.println("COLOR NOT RECOGNIZED");

  } 

  delay(300);
}