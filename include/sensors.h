#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

// Pin Definitions
#define LDR_PIN 34
#define WATER_LEVEL_PIN 35
#define WATER_LEVEL_POWER 26
#define SOIL_MOISTURE_PIN 33
#define SOIL_MOISTURE_POWER 19
#define PUMP_PIN 23
#define ACTION_BUTTON 0

struct SensorData {
    int ldrValue;
    int waterLevelValue;
    int soilMoistureValue;
};

void initializeSensors();
SensorData readSensorValues();

#endif
