/*
 * sensors.h - Sensor Interface Header
 * CSCI 1063U - Elegoo Smart Car V4.0
 * 
 * This header defines the interface for all sensor operations including:
 * - Ultrasonic distance sensor
 * - Line tracking sensors (left, middle, right)
 * - Gyroscope (MPU6050)
 */

#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <Wire.h>

// ====== PIN DEFINITIONS ======
#define US_OUT 13             // Ultrasonic Sensor Trigger Pin
#define US_IN 12              // Ultrasonic Sensor Echo Pin
#define LEFT A2               // Left Line Tracker
#define MIDDLE A1             // Center Line Tracker
#define RIGHT A0              // Right Line Tracker
#define GYRO 0x68             // MPU6050 I2C Address

// ====== LINE SENSOR THRESHOLDS ======
#define LEFTCVALUE 790
#define MIDDLECVALUE 790
#define RIGHTCVALUE 790

// ====== SHARED VARIABLES ======
extern unsigned long lastTime;  // Last read time for gyro calculations

// ====== FUNCTION DECLARATIONS ======

void initSensors();

int getDistance();

int scanDistanceAtAngle(int angle);

bool setupGyro();

void calibrateGyro();

void updateGyroAngle();

void resetAngle();

float getAngle();

int16_t readGyroZ();

#endif // SENSORS_H 
