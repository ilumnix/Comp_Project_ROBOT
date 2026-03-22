/*
 * motors.h - Motor Control Interface Header
 * CSCI 1063U - Elegoo Smart Car V4.0
 * 
 * This header defines the interface for motor and actuator operations:
 * - DC drive motors (left and right)
 * - Servo motor for ultrasonic sensor scanning
 * - RGB LEDs for status indication
 */
 
#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>
#include <Servo.h>
#include <FastLED.h>

// ====== PIN DEFINITIONS ======
#define NUM_LEDS 2            // Number of RGB LEDs on the car
#define PIN_RBGLED 4          // NeoPixel LED data pin
#define PWR_R 5               // Right Motor PWM (speed control)
#define PWR_L 6               // Left Motor PWM (speed control)
#define MTR_R 8               // Right Motor Direction
#define MTR_L 7               // Left Motor Direction
#define SERVO 10              // Servo Motor signal pin
#define MTR_ENABLE 3          // Motor Driver Enable pin

// ====== SPEED SETTINGS ======
#define StraightSpeedR 49.4
#define StraightSpeedL 50
#define WALL_THRESHOLD 15
#define SPEED_NORMAL 150
#define SPEED_TURN 100
#define LINE_THRESHOLD 900

#define MOTOR_SPEED 50
#define TURN_SPEED 50

// ====== DELAY SETTINGS ======
#define LOOP_DELAY 75
#define TURN_DELAY 20

// ====== TURN 180 SETTINGS ======
#define TURN_180_SPEED 100
#define TURN_180_THRESHOLD 700
#define TURN_180_ANGLE 175

// ====== STUCK DETECTION ======
#define STUCK_TIME_THRESHOLD 2000
#define STUCK_DISTANCE_THRESHOLD 3

// ====== FUNCTION DECLARATIONS ======

void initMotors();

void stopMotors();

void goStraight();

void startGyroStraight();

void goStraightGyro();

void goBack();

void turnRight();

void turnLeft();

void turn180();

void turn90R();

void turn90L();

void ledOn(CRGB color);

void ledOff();

void setServoAngle(int angle);

void centerServo();

void robotHappy();

void robotSad();

void robotCrazy();

void robotConfused();

void robotDetermined();

void attemptEscape();

#endif // MOTORS_H