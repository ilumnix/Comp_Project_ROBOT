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

int lastTurnDirection = 1; 

bool wasOnLine = true; 

int mode = 0;
int count = 0;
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

  digitalWrite(MTR_ENABLE, HIGH);
}

bool isDrivingStraight = false;

void loop() {
  Serial.println(count);

  centerServo();

  int distance = getDistance();
  int leftValue = analogRead(LEFT);
  int middleValue = analogRead(MIDDLE);
  int rightValue = analogRead(RIGHT);
  
  if (count == 2){
    
    stra();
    delay(1000); 
    stopMotors();
    celebrate();
    delay(100);
    digitalWrite(MTR_ENABLE, LOW);
  }

  else if ((distance < WALL_THRESHOLD && distance != 0)&&(mode == 0)) {

    isDrivingStraight = false;

    stopMotors();
    delay(100);
    ledOn(CRGB::Red);
    delay(300);

    // back up to adjust for the servo to scan right-left
    goBack();
    delay(500);
    stopMotors();
    delay(200);

    int rightDistance = scanDistanceAtAngle(0);
    int leftDistance  = scanDistanceAtAngle(180);

    const int OPEN_MARGIN = 5;

    bool rightOpen = (rightDistance != 0 && rightDistance > WALL_THRESHOLD + OPEN_MARGIN);
    bool leftOpen  = (leftDistance  != 0 && leftDistance  > WALL_THRESHOLD + OPEN_MARGIN);

    int diff = rightDistance - leftDistance;
          
    stra();
    delay(500);
    stopMotors();
    delay(100);

    if (rightOpen && leftOpen) {
      if (abs(diff) > 10) {
        if (diff > 0) {
          ledOn(CRGB::Blue);
          turn90R();
          lastTurnDirection = 1;
        } else {
          ledOn(CRGB::Green);
          turn90L();
          lastTurnDirection = -1;
        }
      } else {
        // distances are similar, always go left
        ledOn(CRGB::Green);
        turn90L();
        lastTurnDirection = -1;
      }
    } else if (rightOpen) {
      ledOn(CRGB::Blue);
      turn90R();
      lastTurnDirection = 1;

      centerServo();
      delay(100);
      int forwardCheck = getDistance();
      if (forwardCheck < WALL_THRESHOLD && forwardCheck != 0) {
        turn180();
        lastTurnDirection = -1;
      }
    } else if (leftOpen) {
      ledOn(CRGB::Green);
      turn90L();
      lastTurnDirection = -1;

      centerServo();
      delay(100);
      int forwardCheck = getDistance();
      if (forwardCheck < WALL_THRESHOLD && forwardCheck != 0) {
        turn180();
        lastTurnDirection = 1;
      }
    } else {
      // fully trapped 
      ledOn(CRGB::Red);

      // alternate 180 direction to avoid loops
      if (lastTurnDirection == 1) {
        turn180();
        lastTurnDirection = -1;
      } else {
        turn180();
        lastTurnDirection = 1;
      }
    }

    // re-zero the gyro so the next straight drive starts clean
    startGyroStraight();
    delay(200);
  }

  else if (distance > WALL_THRESHOLD || distance == 0) {
    ledOn(CRGB::Yellow);  
    //white line detected set line tracking mode
    if ((leftValue < LEFTCVALUE && middleValue < MIDDLECVALUE && rightValue < RIGHTCVALUE) ||
        (leftValue > 950 && middleValue > 950 && rightValue > 950)) {
      
      wasOnLine = false;
      mode = 1;      
      ledOn(CRGB::Red);
      isDrivingStraight = false;

      stra();

    
    } else if ((leftValue < LEFTCVALUE)&&(mode == 1)) {
      isDrivingStraight = false;

      ledOn(CRGB::Green);
      turnLeft();

    
    } else if ((rightValue < RIGHTCVALUE)&&(mode == 1)) {
      isDrivingStraight = false;

      ledOn(CRGB::Green);
      turnRight();

    } 
    //black line detected go back to normal mode
    else if((leftValue < LEFTCVALUE && middleValue < MIDDLECVALUE && rightValue < RIGHTCVALUE) ||
        (leftValue > 200 && middleValue > 200 && rightValue > 200)&&(mode == 1)){
      mode = 0;
      
      if (!wasOnLine) {         
        count++;
        wasOnLine = true;
        Serial.println(count);
      }
    }

    
    else if (mode == 0){
      if (!isDrivingStraight) {
        startGyroStraight();
        isDrivingStraight = true;
      }
      goStraight();
    }
  }
}
