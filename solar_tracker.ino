/*
  Solar Tracking and Power Generation System
  Platform: Arduino Uno
  Sensors: 4x LDR (light dependent resistors) in a 2-axis quadrant layout
  Actuators: 2x servo motors (pan/tilt) driving the solar panel mount

  Behavior:
    - Reads 4 LDR voltages via the onboard ADC.
    - Computes horizontal (left/right) and vertical (up/down) light
      imbalance from the quadrant readings.
    - Generates PWM signals (via the Servo library) to rotate the panel
      toward the brightest light source, dynamically tracking the sun
      through the day.
    - Applies a dead-band and smoothing so the servos don't jitter under
      small light fluctuations (e.g. passing clouds).

  Wiring:
    LDR Top-Left     : A0
    LDR Top-Right    : A1
    LDR Bottom-Left  : A2
    LDR Bottom-Right : A3
    Horizontal servo (pan)  : D9
    Vertical servo (tilt)   : D10
*/

#include <Servo.h>

// ---------- Pin configuration ----------
const uint8_t LDR_TOP_LEFT     = A0;
const uint8_t LDR_TOP_RIGHT    = A1;
const uint8_t LDR_BOTTOM_LEFT  = A2;
const uint8_t LDR_BOTTOM_RIGHT = A3;

const uint8_t SERVO_PAN_PIN  = 9;
const uint8_t SERVO_TILT_PIN = 10;

Servo panServo;
Servo tiltServo;

// ---------- Tracking parameters ----------
const int LIGHT_DEAD_BAND = 40;   // ADC counts; ignore imbalance below this
const int STEP_DEGREES    = 1;    // servo step size per correction
const int PAN_MIN = 15,  PAN_MAX  = 165;
const int TILT_MIN = 15, TILT_MAX = 165;
const unsigned long SAMPLE_INTERVAL_MS = 100;

int panAngle  = 90; // start centered
int tiltAngle = 90;

unsigned long lastSampleMs = 0;

void setup() {
  Serial.begin(115200);

  panServo.attach(SERVO_PAN_PIN);
  tiltServo.attach(SERVO_TILT_PIN);
  panServo.write(panAngle);
  tiltServo.write(tiltAngle);
}

void loop() {
  if (millis() - lastSampleMs < SAMPLE_INTERVAL_MS) return;
  lastSampleMs = millis();

  // ---- Read quadrant LDRs (ADC, 0-1023) ----
  int topLeft     = analogRead(LDR_TOP_LEFT);
  int topRight    = analogRead(LDR_TOP_RIGHT);
  int bottomLeft  = analogRead(LDR_BOTTOM_LEFT);
  int bottomRight = analogRead(LDR_BOTTOM_RIGHT);

  int avgLeft   = (topLeft + bottomLeft) / 2;
  int avgRight  = (topRight + bottomRight) / 2;
  int avgTop    = (topLeft + topRight) / 2;
  int avgBottom = (bottomLeft + bottomRight) / 2;

  int horizontalDiff = avgLeft - avgRight; // + means brighter on left
  int verticalDiff   = avgTop - avgBottom; // + means brighter on top

  // ---- Pan (horizontal) correction ----
  if (abs(horizontalDiff) > LIGHT_DEAD_BAND) {
    if (horizontalDiff > 0) panAngle -= STEP_DEGREES; // move toward left (brighter)
    else                    panAngle += STEP_DEGREES; // move toward right
    panAngle = constrain(panAngle, PAN_MIN, PAN_MAX);
    panServo.write(panAngle);
  }

  // ---- Tilt (vertical) correction ----
  if (abs(verticalDiff) > LIGHT_DEAD_BAND) {
    if (verticalDiff > 0) tiltAngle -= STEP_DEGREES; // move toward top (brighter)
    else                  tiltAngle += STEP_DEGREES; // move toward bottom
    tiltAngle = constrain(tiltAngle, TILT_MIN, TILT_MAX);
    tiltServo.write(tiltAngle);
  }

  // ---- Telemetry ----
  Serial.print("TL="); Serial.print(topLeft);
  Serial.print(" TR="); Serial.print(topRight);
  Serial.print(" BL="); Serial.print(bottomLeft);
  Serial.print(" BR="); Serial.print(bottomRight);
  Serial.print(" | Pan="); Serial.print(panAngle);
  Serial.print(" Tilt="); Serial.println(tiltAngle);
}
