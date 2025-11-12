#pragma once

#include <stdint.h>

#ifdef WEMOSDIMINI
// Dip switch pin definitions
static const uint8_t PIN_TEMP_SCALE = 0;
static const uint8_t PIN_LANGUAGE = 0;

// Analog pin definitions
static const uint8_t PIN_MAIN_VOLTAGE = 17;
static const uint8_t PIN_AUX_VOLTAGE = 17;
static const uint8_t PIN_WATER_LEVEL = 17;
#endif

#ifdef WEACT_STM32G0B1CBTX
#include "variant_generic.h"
static const uint8_t PIN_TEMP_SCALE = 0;
static const uint8_t PIN_LANGUAGE = 0;

// Analog pin definitions
static const uint8_t PIN_MAIN_VOLTAGE = A5;
static const uint8_t PIN_AUX_VOLTAGE = A5;
static const uint8_t PIN_WATER_LEVEL = A5;
#endif