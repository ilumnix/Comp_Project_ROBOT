/*
 * motors.cpp - Motor Control Implementation
 * CSCI 1063U - Elegoo Smart Car V4.0
 * 
 * Implementation of DC motor, servo, and LED control functions.
 */

#include "motors.h"
#include "sensors.h"

// ====== PRIVATE VARIABLES ======
CRGB leds[NUM_LEDS];
Servo scanServo;
static float straightAngle = 0.0f;

void initMotors() {
  FastLED.addLeds<NEOPIXEL, PIN_RBGLED>(leds, NUM_LEDS);
  FastLED.setBrightness(50);
  
  pinMode(PWR_R, OUTPUT);
  pinMode(PWR_L, OUTPUT);
  pinMode(MTR_L, OUTPUT);
  pinMode(MTR_R, OUTPUT);
  pinMode(MTR_ENABLE, OUTPUT);
  
  digitalWrite(MTR_ENABLE, HIGH);

  scanServo.attach(SERVO);
  centerServo();
}

// ====== MOTOR FUNCTIONS ======

void stopMotors() {
  analogWrite(PWR_R, 0);
  analogWrite(PWR_L, 0);
}

void startGyroStraight(){
  resetAngle();
  lastTime = millis();
  straightAngle = 0.0;
}

void stra(){
  analogWrite(PWR_R,  MOTOR_SPEED);
  analogWrite(PWR_L, MOTOR_SPEED);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, HIGH);
}

void goStraight() {
  updateGyroAngle();

  int baseRight = 70;
  int baseLeft = 70;

  float error = getAngle() - straightAngle;

  float deadZone = 1.0;
  if (abs(error) < deadZone) {
    error = 0;
  }

  static float lastError = 0;
  static float integral = 0;

  float Kp = 4.0;
  float Ki = 0.08;   
  float Kd = 2.0;

  integral += error;
  if (abs(integral) > 50) {
    integral = (integral > 0) ? 50 : -50;
  }

  float derivative = error - lastError;
  lastError = error;

  int correction = (int)(Kp * error + Ki * integral + Kd * derivative);
  correction = constrain(correction, -60, 60);

  int rightSpeed = baseRight + correction;
  int leftSpeed = baseLeft - correction;

  rightSpeed = constrain(rightSpeed, 20, 255);
  leftSpeed = constrain(leftSpeed, 20, 255);

  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, HIGH);

  analogWrite(PWR_R, rightSpeed);
  analogWrite(PWR_L, leftSpeed);
}

void linestra(){
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, HIGH);
  analogWrite(PWR_R, 30);
  analogWrite(PWR_L, 30);
}

void celebrate() {
  analogWrite(PWR_R, 150);
  analogWrite(PWR_L, 150);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, LOW);
  ledOn(CRGB::Green);
  delay(2500);

  digitalWrite(MTR_R, LOW);
  digitalWrite(MTR_L, HIGH);
  ledOn(CRGB::Blue);
  delay(2500);

  stopMotors();
  for (int i = 0; i < 5; i++) {
    ledOn(CRGB::Yellow);
    delay(150);
    ledOff();
    delay(150);
  }
}

void goBack() {
  analogWrite(PWR_R, MOTOR_SPEED);
  analogWrite(PWR_L, MOTOR_SPEED);
  digitalWrite(MTR_R, LOW);
  digitalWrite(MTR_L, LOW);
}

void turnRight() {
  analogWrite(PWR_R, SPEED_TURN);
  analogWrite(PWR_L, SPEED_TURN);
  digitalWrite(MTR_R, HIGH);  
  digitalWrite(MTR_L, LOW); 
}

void turnLeft() {
  analogWrite(PWR_R, SPEED_TURN);
  analogWrite(PWR_L, SPEED_TURN);
  digitalWrite(MTR_R, LOW);
  digitalWrite(MTR_L, HIGH);
}

void turn180() {
  resetAngle();
  lastTime = millis();
  
  analogWrite(PWR_R, TURN_180_SPEED);
  analogWrite(PWR_L, TURN_180_SPEED);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, LOW);
  
  while (abs(getAngle()) < TURN_180_ANGLE) {
    updateGyroAngle();
    delay(10);
  }
  
  stopMotors();
  delay(500);
}

void turn90R() {
  resetAngle();
  lastTime = millis();
  
  analogWrite(PWR_R, TURN_180_SPEED);
  analogWrite(PWR_L, TURN_180_SPEED);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, LOW);
  
  updateGyroAngle();
 
  while (abs(getAngle()) < 89) {
    updateGyroAngle();
  }
  
  updateGyroAngle();
  stopMotors();
  delay(500);
}

void turn90L() {
  resetAngle();
  lastTime = millis();
  
  analogWrite(PWR_R, TURN_180_SPEED);
  analogWrite(PWR_L, TURN_180_SPEED);
  digitalWrite(MTR_R, LOW);
  digitalWrite(MTR_L, HIGH);
  
  updateGyroAngle();
 
  while (abs(getAngle()) < 85) {
    updateGyroAngle();
  }
  
  updateGyroAngle();
  stopMotors();
  delay(500);
}

// ====== LED PERSONALITY FUNCTIONS ======

void robotHappy() {
  for (int i = 0; i < 3; i++) {
    leds[0] = CRGB::Green;
    leds[1] = CRGB::Green;
    FastLED.show();
    delay(100);
    leds[0] = CRGB::Black;
    leds[1] = CRGB::Black;
    FastLED.show();
    delay(100);
  }
  
  analogWrite(PWR_R, 80);
  analogWrite(PWR_L, 80);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, HIGH);
  delay(200);
  stopMotors();
}

void robotSad() {
  for (int i = 0; i < 2; i++) {
    leds[0] = CRGB::Red;
    leds[1] = CRGB::Red;
    FastLED.show();
    delay(300);
    leds[0] = CRGB::Black;
    leds[1] = CRGB::Black;
    FastLED.show();
    delay(300);
  }
  
  goBack();
  delay(400);
  stopMotors();
  delay(200);
  goBack();
  delay(400);
  stopMotors();
  delay(200);
  
  analogWrite(PWR_R, 49.5);
  analogWrite(PWR_L, 50);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, HIGH);
  delay(400);
  stopMotors();
  delay(200);

  analogWrite(PWR_R, 49.5);
  analogWrite(PWR_L, 50);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, HIGH);
  delay(400);
  stopMotors();
  delay(200);  
  stopMotors();
}

void robotCrazy() {
  for (int i = 0; i < 5; i++) {
    leds[0] = CRGB::Cyan;
    leds[1] = CRGB::Cyan;
    FastLED.show();
    delay(50);
    leds[0] = CRGB::Yellow;
    leds[1] = CRGB::Yellow;
    FastLED.show();
    delay(50);
  }
  leds[0] = CRGB::Black;
  leds[1] = CRGB::Black;
  FastLED.show();
  
  analogWrite(PWR_R, 120);
  analogWrite(PWR_L, 120);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, LOW);
  delay(150);
  digitalWrite(MTR_R, LOW);
  digitalWrite(MTR_L, HIGH);
  delay(150);
  stopMotors();
}

void robotConfused() {
  for (int i = 0; i < 4; i++) {
    leds[0] = CRGB::Yellow;
    leds[1] = CRGB::Yellow;
    FastLED.show();
    delay(100);
    leds[0] = CRGB::Black;
    leds[1] = CRGB::Black;
    FastLED.show();
    delay(100);
  }
  
  analogWrite(PWR_R, 50);
  analogWrite(PWR_L, 50);
  digitalWrite(MTR_R, HIGH);
  digitalWrite(MTR_L, HIGH);
  delay(200);
  stopMotors();
  delay(200);
  goBack();
  delay(200);
  stopMotors();
}

void robotDetermined() {
  for (int i = 0; i < 3; i++) {
    leds[0] = CRGB::Blue;
    leds[1] = CRGB::Blue;
    FastLED.show();
    delay(150);
    leds[0] = CRGB::Black;
    leds[1] = CRGB::Black;
    FastLED.show();
    delay(100);
  }
}

void attemptEscape() {
  stopMotors();
  delay(100);
  
  goBack();
  delay(800);
  stopMotors();
  delay(200);
  turn180();
  startGyroStraight();
  
  delay(500);
  
  if (getDistance() < WALL_THRESHOLD) {
    turn90L();
    startGyroStraight();
  }
  
  stopMotors();
}

// ====== LED FUNCTIONS ======

void ledOn(CRGB color) {
  leds[0] = color;
  leds[1] = color;  
  FastLED.show();
}

void ledOff() {
  leds[0] = CRGB::Black;
  leds[1] = CRGB::Black;
  FastLED.show();
}

// ===== SERVO FUNCTIONS =====

void setServoAngle(int angle) {
  static int lastAngle = -1;
  angle = constrain(angle, 0, 180);

  if (angle != lastAngle) {
    scanServo.write(angle);
    delay(15);
    lastAngle = angle;
  }
}

void centerServo() {
  setServoAngle(90);
}
