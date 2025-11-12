#pragma once

// base class GxEPD2_GFX can be used to pass references or pointers to the display instance as parameter, uses ~1.2k more code
// enable or disable GxEPD2_GFX base class
#define ENABLE_GxEPD2_GFX 0

#include <Fonts/FreeMonoBold12pt7b.h>
#include <GxEPD2_3C.h>

#include "Layout.h"
#include "programConfig.h"

#ifdef WEMOSDIMINI
#define CS_PIN (15)
#define BUSY_PIN (16)
#define RES_PIN (5)
#define DC_PIN (4)
#endif

#ifdef WEACT_STM32G0B1CBTX
#include "variant_generic.h"
#define CS_PIN (PIN_SPI_SS)
#define BUSY_PIN (PB3)
#define RES_PIN (PB4)
#define DC_PIN (PB5)
#endif

GxEPD2_3C<GxEPD2_290_C90c, GxEPD2_290_C90c::HEIGHT> display(GxEPD2_290_C90c(/*CS=5*/ CS_PIN, /*DC=*/DC_PIN, /*RES=*/RES_PIN, /*BUSY=*/BUSY_PIN));  // GDEM029C90 128x296, SSD1680

/*!
 *  @brief  Render the layout on the e-paper display
 *  @param  layout Pointer to the Layout instance with the contant to render
 */
void render(Layout* layout) {
    display.init(115200, true, 50, false);

    // 1. Configure display settings
    display.setRotation(3);                // Rotate screen (likely landscape)
    display.setFont(&FreeMonoBold12pt7b);  // Set the font
    display.setTextColor(GxEPD_BLACK);     // Set the default color to black

    // 2. Calculate coordinates
    int16_t tbx, tby;
    uint16_t tbw, tbh;
    // Get height of a single line
    display.getTextBounds("A", 0, 0, &tbx, &tby, &tbw, &tbh);

    tbh += 5;

    // 3. Start the paged rendering process
    display.setFullWindow();
    display.firstPage();

    // 4. The rendering loop
    do {
        display.fillScreen(GxEPD_WHITE);

        for (uint32_t i = 0; i < Layout::GetLineCount(); i++) {
            uint16_t y_pos = tbh * (i + 1);

            display.setCursor(0, y_pos);
            display.print(layout_lines[i]);
        }

    } while (display.nextPage());

    display.hibernate();
}

/*!
 *  @brief  Reasons for rendering the failure screen
 */
enum FaliureReason {
    VOLTAGE,
    TEMPERATURE
};

/*!
 *  @brief  Render the failure screen on the e-paper display
 */
void renderFaliure(FaliureReason reason) {
    const char** messagePointer;

    switch (reason) {
        case VOLTAGE:
            messagePointer = FAILIURE_VOLTAGE_MSG;
            break;
        case TEMPERATURE:
        default:
            messagePointer = FAILIURE_TEMPERATURE_MSG;
            break;
    }

    display.init(115200, true, 50, false);
    display.setRotation(3);
    display.setFont(&FreeMonoBold12pt7b);

    // Calculate text bounds for centering
    int16_t tbx, tby;
    uint16_t tbw, tbh;
    display.getTextBounds("a", 0, 0, &tbx, &tby, &tbw, &tbh);

    tbh += 5;  // Add spacing between lines

    // Calculate vertical center position for two lines
    uint16_t y_base = (display.height() - (2 * tbh)) / 2;

    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        display.setTextColor(GxEPD_RED);

        for (int i = 0; i < 2; i++) {
            // Calculate center position for each line
            display.getTextBounds(messagePointer[i], 0, 0, &tbx, &tby, &tbw, &tbh);
            uint16_t x = (display.width() - tbw) / 2;
            uint16_t y = y_base + (tbh * (i + 1));

            display.setCursor(x, y);
            display.print(messagePointer[i]);
        }
    } while (display.nextPage());

    display.hibernate();
}
