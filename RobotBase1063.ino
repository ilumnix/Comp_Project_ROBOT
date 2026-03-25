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

  int lastTurnDirection = 1; 
  static float lastAngle = 0;
  static bool angleBaseSaved = false;

  int lastDistance = 0;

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
    if (isDrivingStraight && !isStuck) {
      unsigned long now = millis();

      if (now - lastMotorCheckTime > 800) {
        lastMotorCheckTime = now;

        float currentAngle = getAngle();

        if (!angleBaseSaved) {
          // first check — save a baseline and come back next time
          lastAngle = currentAngle;
          angleBaseSaved = true;
          Serial.print("baseline angle saved: ");
          Serial.println(lastAngle);

        } else {
          // compare current angle to the baseline
          float angleDifference = abs(currentAngle - lastAngle);

          Serial.print("angle now: ");
          Serial.print(currentAngle);
          Serial.print("  diff: ");
          Serial.println(angleDifference);

          // update baseline for next check
          lastAngle = currentAngle;

          bool wallIsClose    = (distance != 0 && distance < WALL_THRESHOLD + 5);

          bool angleNotMoving = (angleDifference < 2.0);
          bool distanceNotChanging = abs(distance - lastDistance) < 3;

          lastDistance = distance;

          if (angleNotMoving && distanceNotChanging) {
            stuckCounter++;
            Serial.print("stuck counter: ");
            Serial.println(stuckCounter);

            if (stuckCounter >= 3) {
              Serial.println("stuck! starting recovery...");

              isStuck = true;
              isDrivingStraight = false;

              stopMotors();
              delay(200);
              ledOn(CRGB::Red);
              delay(500);

              attemptEscape();

              // reset everything so we start clean after recovery
              isStuck = false;
              stuckCounter = 0;
              angleBaseSaved = false;

              delay(500);
              delay(500);

              startGyroStraight();
            }

          } else {
            // robot is moving fine, reset the counter
            stuckCounter = 0;
          }
        }
      }
    }


    if (distance < WALL_THRESHOLD && distance != 0) {

      isDrivingStraight = false;
      isStuck = false;
      stuckCounter = 0;
      angleBaseSaved = false;

      stopMotors();
      delay(100);
      ledOn(CRGB::Red);
      delay(300);

      // back up to get some room
      goBack();
      delay(1000);
      stopMotors();
      delay(200);

      int rightDistance = scanDistanceAtAngle(0);
      int leftDistance  = scanDistanceAtAngle(180);

      // bool rightOpen = (rightDistance != 0 && rightDistance > WALL_THRESHOLD);
      // bool leftOpen  = (leftDistance  != 0 && leftDistance  > WALL_THRESHOLD);
      const int OPEN_MARGIN = 5;

      bool rightOpen = (rightDistance != 0 && rightDistance > WALL_THRESHOLD + OPEN_MARGIN);
      bool leftOpen  = (leftDistance  != 0 && leftDistance  > WALL_THRESHOLD + OPEN_MARGIN);

      int diff = rightDistance - leftDistance;
            
      startGyroStraight();
      goStraight();
      delay(1000);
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
          if (lastTurnDirection == 1) {
            ledOn(CRGB::Cyan);
            turn90R();
          } else {
            ledOn(CRGB::Yellow);
            turn90L();
          }
        }

      } else if (rightOpen) {
        ledOn(CRGB::Blue);
        turn90R();
        lastTurnDirection = 1;

      } else if (leftOpen) {
        ledOn(CRGB::Green);
        turn90L();
        lastTurnDirection = -1;

      } else {
        ledOn(CRGB::Red);

        if (lastTurnDirection == 1) {
          turn180();
          lastTurnDirection = -1;
        } else {
          turn180();
          lastTurnDirection = 1;
        }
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
        angleBaseSaved = false;

        ledOn(CRGB::Green);
        resetAngle();
        goBack();
        delay(500);
        turn90R();
        startGyroStraight();
        delay(250);

      } else if (leftValue < LEFTCVALUE) {
        isDrivingStraight = false;
        angleBaseSaved = false;

        ledOn(CRGB::Green);
        turnLeft();

      } else if (rightValue < RIGHTCVALUE) {
        isDrivingStraight = false;
        angleBaseSaved = false;

        ledOn(CRGB::Green);
        turnRight();

      } else if (leftValue > LEFTCVALUE && middleValue > MIDDLECVALUE && rightValue > RIGHTCVALUE) {

        if (!isDrivingStraight) {
          startGyroStraight();
          isDrivingStraight = true;
          angleBaseSaved = false;
        }

        goStraight();
      }
    }
  }