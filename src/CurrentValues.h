#pragma once

#include "programConfig.h"

class CurrentValues {
   private:
   public:
    CurrentValues() {};
    ~CurrentValues() {};

    float WaterLevelPercertage = -1;
    float MainVoltage = 0;
    float AuxVoltage = 0;
    float Temperature = 0;

    /*!
     *  @brief  Calculate the maximum delta between this and another CurrentValues instance
     *  @param  b Previous current values to compare against
     *  @return The maximum delta value among all monitored parameters
     */
    float Delta(CurrentValues b) {
        float deltaWaterLevelPercentage = WaterLevelPercertage - b.WaterLevelPercertage;
        float mainVoltage = MainVoltage - b.MainVoltage;
        float auxVoltage = AuxVoltage - b.AuxVoltage;
        float deltaTemperature = Temperature - b.Temperature;

        return max(max(abs(deltaWaterLevelPercentage), abs(deltaTemperature)),
                   max(abs(mainVoltage), abs(auxVoltage)));
    }

    /*!
     *  @brief  Determine if an update is required based on hysteresis thresholds
     *  @param  b Previous current values to compare against
     *  @return True if an update is required, false otherwise
     */
    bool RequiresUpdate(CurrentValues b) {
        float deltaWaterLevelPercentage = WaterLevelPercertage - b.WaterLevelPercertage;
        float mainVoltage = MainVoltage - b.MainVoltage;
        float auxVoltage = AuxVoltage - b.AuxVoltage;
        float deltaTemperature = Temperature - b.Temperature;

        return abs(deltaWaterLevelPercentage) > HYSTERESIS_WATER_LEVEL_PERCENTAGE ||
               abs(mainVoltage) > HYSTERESIS_VOLTAGE ||
               abs(auxVoltage) > HYSTERESIS_VOLTAGE ||
               abs(deltaTemperature) > HYSTERESIS_TEMPERATURE;
    }
};