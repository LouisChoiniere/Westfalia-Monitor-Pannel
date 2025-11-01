#pragma once

#include "CurrentValues.h"

char* layout_lines[] = {
    (char*)"Water Level : -- %",
    (char*)"Main Volt : -.- V",
    (char*)"Aux Volt  : -.- V",
    (char*)"Temp : --.- °C"};

class Layout {
   private:
    CurrentValues* currentValues;

    bool tempInCelsius = true;
    bool hasAuxVoltage = true;

   public:
    Layout(CurrentValues* currentValues);
    ~Layout() {};

    void SetTempInCelsius() { tempInCelsius = true; };
    void SetTempInFahrenheit() { tempInCelsius = false; };
    void SetHasAuxVoltage(bool hasAux) { hasAuxVoltage = hasAux; };

    void ApplyLayout();

    static uint32_t GetLineCount();
};

Layout::Layout(CurrentValues* currentValues) {
    this->currentValues = currentValues;
};

void Layout::ApplyLayout() {
    snprintf(layout_lines[0], 26, "Water Level : %.0f %%", currentValues->WaterLevelPercertage);
    snprintf(layout_lines[1], 26, "Main Volt : %.1f V", currentValues->MainVoltage);
    snprintf(layout_lines[2], 26, "Aux Volt  : %.1f V", currentValues->AuxVoltage);

    if (tempInCelsius)
        snprintf(layout_lines[3], 26,
                 "Temp : %.1f \xC2\xB0"
                 "C",
                 currentValues->Temperature);
    else
        snprintf(layout_lines[3], 26,
                 "Temp : %.1f \xC2\xB0"
                 "F",
                 currentValues->Temperature * 9.0 / 5.0 + 32.0);
};

uint32_t Layout::GetLineCount() {
    return sizeof(layout_lines) / sizeof(layout_lines[0]);
};