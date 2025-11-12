#pragma once

#include <stdio.h>

#include "CurrentValues.h"


constexpr size_t LINE_COUNT = 4;
constexpr size_t LINE_LEN = 32;

static char layout_lines[LINE_COUNT][LINE_LEN] = {
    "Water Level : -- %",
    "Main Volt : -.- V",
    "Aux Volt  : -.- V",
    "Temp : --.- °C"};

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
    snprintf(layout_lines[0], LINE_LEN, "Water Level : %.0f %%", currentValues->WaterLevelPercertage);
    snprintf(layout_lines[1], LINE_LEN, "Main Volt : %.1f V", currentValues->MainVoltage);
    snprintf(layout_lines[2], LINE_LEN, "Aux Volt  : %.1f V", currentValues->AuxVoltage);

    if (tempInCelsius)
        snprintf(layout_lines[3], LINE_LEN,
                 "Temp : %.1f \xC2\xB0"
                 "C",
                 currentValues->Temperature);
    else
        snprintf(layout_lines[3], LINE_LEN,
                 "Temp : %.1f \xC2\xB0"
                 "F",
                 currentValues->Temperature * 9.0 / 5.0 + 32.0);
};

uint32_t Layout::GetLineCount() {
    return sizeof(layout_lines) / sizeof(layout_lines[0]);
};