#include "sensors.h"

void initializeSensors() {
    pinMode(LDR_PIN, INPUT);
    pinMode(WATER_LEVEL_PIN, INPUT);
    pinMode(SOIL_MOISTURE_PIN, INPUT);
    pinMode(WATER_LEVEL_POWER, OUTPUT);
    pinMode(SOIL_MOISTURE_POWER, OUTPUT);
    pinMode(PUMP_PIN, OUTPUT);
    pinMode(ACTION_BUTTON, INPUT_PULLUP);

    digitalWrite(WATER_LEVEL_POWER, LOW);
    digitalWrite(SOIL_MOISTURE_POWER, LOW);
    digitalWrite(PUMP_PIN, LOW);
}

SensorData readSensorValues() {
    SensorData data;

    digitalWrite(WATER_LEVEL_POWER, HIGH);
    delay(100);
    data.waterLevelValue = analogRead(WATER_LEVEL_PIN);
    digitalWrite(WATER_LEVEL_POWER, LOW);

    digitalWrite(SOIL_MOISTURE_POWER, HIGH);
    delay(100);
    data.soilMoistureValue = analogRead(SOIL_MOISTURE_PIN);
    digitalWrite(SOIL_MOISTURE_POWER, LOW);

    data.ldrValue = analogRead(LDR_PIN);

    return data;
}
