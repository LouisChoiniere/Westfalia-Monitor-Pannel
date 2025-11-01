#include <Adafruit_Sensor.h>
#include <Arduino.h>
#include <DHT.h>
#include <DHT_U.h>

#include "CurrentValues.h"
#include "Layout.h"
#include "pinConfig.h"
#include "programConfig.h"
#include "render.h"

// Sensor configuration
#define DHTPIN 2
#define DHTTYPE DHT22

// Global objects
DHT_Unified dht(DHTPIN, DHTTYPE);

CurrentValues currentValues;
CurrentValues oldValues;
Layout layout(&currentValues);

// Macros
#define IS_FALIURE                                                                                                      \
    ((currentValues.MainVoltage < FALIURE_VOLTAGE_THRESHOLD && currentValues.AuxVoltage < FALIURE_VOLTAGE_THRESHOLD) || \
     currentValues.Temperature < FALIURE_TEMPERATURE_THRESHOLD)

// Functions
void getSensorReadings();

// Arduino setup function
void setup() {
    Serial.begin(115200);
    dht.begin();

    pinMode(PIN_TEMP_SCALE, INPUT_PULLUP);
    pinMode(PIN_LANGUAGE, INPUT_PULLUP);

    if (digitalRead(PIN_TEMP_SCALE) == HIGH) {
        layout.SetTempInFahrenheit();
    } else {
        layout.SetTempInCelsius();
    }
}

// Arduino main loop function
void loop() {
    delay(FULL_REFRESH_DELAY_MS);

    getSensorReadings();

    if (IS_FALIURE) {
        FaliureReason faliureReason = (currentValues.Temperature < FALIURE_TEMPERATURE_THRESHOLD)
                                          ? FaliureReason::TEMPERATURE
                                          : FaliureReason::VOLTAGE;
        renderFaliure(faliureReason);

        // Stay in failure state until resolved
        do {
            delay(FALIURE_REFRESH_DELAY_MS);
            getSensorReadings();
        } while (IS_FALIURE);

        // On recovery, force a full layout update
        layout.ApplyLayout();
        render(&layout);
    } else if (currentValues.RequiresUpdate(oldValues)) {
        layout.ApplyLayout();
        render(&layout);
    }
}

/*!
 * @brief  Reads sensor data and updates currentValues
 */
void getSensorReadings() {
    oldValues = currentValues;

    sensors_event_t event;
    dht.temperature().getEvent(&event);
    if (isnan(event.temperature)) {
        Serial.println(F("Error reading temperature!"));
    } else {
        currentValues.Temperature = event.temperature;
    }
    dht.humidity().getEvent(&event);
    if (isnan(event.relative_humidity)) {
        Serial.println(F("Error reading humidity!"));
    } else {
        currentValues.WaterLevelPercertage = event.relative_humidity;
    }

    int rawMainVoltage = analogRead(PIN_MAIN_VOLTAGE);
    float mainVoltage = rawMainVoltage * (3.3f / 1023.0f);
    currentValues.MainVoltage = mainVoltage;

    int rawAuxVoltage = analogRead(PIN_AUX_VOLTAGE);
    float auxVoltage = rawAuxVoltage * (3.3f / 1023.0f);
    currentValues.AuxVoltage = auxVoltage;
}