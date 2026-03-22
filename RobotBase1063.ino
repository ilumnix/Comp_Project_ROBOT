/*
 * elegoo_smart_car.ino - Main Program
 * CSCI 1063U - Elegoo Smart Car V4.0
 *
 * Starter Code for motor, pin, && sensor setup
 * Provided to students for use && understanding
 */

#include <Wire.h>
#include <FastLED.h>
#include <Servo.h>
#include "sensors.h"
#include "motors.h"

#define BUTTON 2

unsigned long stuckStartTime = 0;
bool isStuck = false;
unsigned long lastMotorCheckTime = 0;
int stuckCounter = 0;

int lastChosenDirection = 0;

extern unsigned long lastTime;


void setup() {
  // Initialize hardware modules
  initMotors();
  initSensors();

  // Button pin  
  pinMode(BUTTON, INPUT_PULLUP);
  
  // Initialize serial communication
  Serial.begin(9600);

  for (int i = 0; i < 3; i++) {
    ledOn(CRGB::Purple);
    delay(200);
    ledOff();
    delay(200);
  }

  ledOn(CRGB::White);
  while (digitalRead(BUTTON) == HIGH) {
  }

  delay(100);

  if (!setupGyro()) {
    ledOn(CRGB::Red);
    while (true);
  }

  calibrateGyro();

  startGyroStraight();  
  ledOn(CRGB::Green);
  delay(1000);
}

bool isDrivingStraight = false;

void loop() {
  digitalWrite(MTR_ENABLE, HIGH);
  centerServo();

  int distance = getDistance();
  int leftValue = analogRead(LEFT);
  int middleValue = analogRead(MIDDLE);
  int rightValue = analogRead(RIGHT);

  // stuck detect
  if (isDrivingStraight) {
    unsigned long now = millis();
    if (now - lastMotorCheckTime > 800) {
      float currentAngle = getAngle();
      static float lastAngle = 0;
      static int angleCheckCount = 0;
      
      if (angleCheckCount == 0) {
        lastAngle = currentAngle;
        angleCheckCount++;
        Serial.print("Angle sample 1: ");
        Serial.println(lastAngle);
      } else {
        float angleDifference = abs(currentAngle - lastAngle);
        
        Serial.print("Angle sample 2: ");
        Serial.print(currentAngle);
        Serial.print(" | Angle diff: ");
        Serial.println(angleDifference);
        
        // Only trigger if angle difference is less than 1 degree (completely stalled)
        if (angleDifference < 1.0) {
          stuckCounter++;
          Serial.print("Stuck count: ");
          Serial.println(stuckCounter);
          
          //  3 consecutive checks showing no movement
          if (stuckCounter >= 3) {
            Serial.println("STUCK DETECTED - ESCAPING NOW");
            isDrivingStraight = false;
            isStuck = true;
            
            stopMotors();
            delay(200);
            ledOn(CRGB::Red);
            robotConfused();
            delay(500);
            attemptEscape();
            isStuck = false;
            delay(500);
            robotHappy();
            delay(500);
            
            stuckCounter = 0;
            angleCheckCount = 0;
          }
        } else {
          stuckCounter = 0;
        }
        
        lastAngle = currentAngle;
        angleCheckCount = 0;
      }
      
      lastMotorCheckTime = now;
    }
  }

  if (distance < WALL_THRESHOLD && distance != 0) {
    isDrivingStraight = false;
    isStuck = false;
    stuckCounter = 0;

    stopMotors();
    delay(100);
    ledOn(CRGB::Red);
    robotSad();
    delay(300);

    goBack();
    delay(1000);
    stopMotors();
    delay(200);

    int rightDistance = scanDistanceAtAngle(0);
    int leftDistance = scanDistanceAtAngle(180);

    bool rightOpen = (rightDistance != 0 && rightDistance > WALL_THRESHOLD);
    bool leftOpen = (leftDistance != 0 && leftDistance > WALL_THRESHOLD);

    startGyroStraight();
    goStraight();
    delay(1000);
    stopMotors();
    delay(100);

    if (rightOpen && leftOpen) {
      if (rightDistance > leftDistance) {
        ledOn(CRGB::Blue);
        robotDetermined();
        delay(300);
        turn90R();
      } else if (rightDistance < leftDistance) {
        ledOn(CRGB::Green);
        robotCrazy();
        delay(300);
        turn90L();
      } else {
        ledOn(CRGB::Magenta);
        robotDetermined();
        delay(300);
        turn90R();
      }
    } else if (rightOpen) {
      ledOn(CRGB::Blue);
      robotDetermined();
      delay(300);
      turn90R();
    } else if (leftOpen) {
      ledOn(CRGB::Green);
      robotCrazy();
      delay(300);
      turn90L();
    } else {
      ledOn(CRGB::Red);
      robotConfused();
      delay(500);
      turn180();
      robotHappy();
      delay(300);
    }

    startGyroStraight();
    delay(200);

  }
  
  else if (distance > WALL_THRESHOLD || distance == 0) {
    isStuck = false;
    ledOn(CRGB::Yellow);

    if ((leftValue < LEFTCVALUE && middleValue < MIDDLECVALUE && rightValue < RIGHTCVALUE) ||
        (leftValue > 950 && middleValue > 950 && rightValue > 950)) {

      isDrivingStraight = false;

      ledOn(CRGB::Green);
      resetAngle();
      goBack();
      delay(500);
      turn90R();
      startGyroStraight();
      delay(250);

    } else if (leftValue < LEFTCVALUE) {
      isDrivingStraight = false;

      ledOn(CRGB::Green);
      turnLeft();

    } else if (rightValue < RIGHTCVALUE) {
      isDrivingStraight = false;

      ledOn(CRGB::Green);
      turnRight();

    } else if (leftValue > LEFTCVALUE && middleValue > MIDDLECVALUE && rightValue > RIGHTCVALUE) {

      if (!isDrivingStraight) {
        startGyroStraight();
        isDrivingStraight = true;
      }

      goStraight();
    }
  }
}