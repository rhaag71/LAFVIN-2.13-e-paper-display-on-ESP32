#include <Arduino.h>
#include <SPI.h>
#include <GxEPD2_BW.h>
#include <Fonts/FreeMonoBold9pt7b.h>

static constexpr int PIN_EPD_CS   = 5;
static constexpr int PIN_EPD_DC   = 17;
static constexpr int PIN_EPD_RST  = 16;
static constexpr int PIN_EPD_BUSY = 4;

static constexpr int PIN_SPI_SCK  = 18;
static constexpr int PIN_SPI_MOSI = 23;

// GxEPD2 driver for the 2.13-inch 250x122 V4 monochrome panel.
GxEPD2_BW<GxEPD2_213_B74, GxEPD2_213_B74::HEIGHT> display(
    GxEPD2_213_B74(PIN_EPD_CS, PIN_EPD_DC, PIN_EPD_RST, PIN_EPD_BUSY)
);

void drawTestScreen()
{
    display.setRotation(1);
    display.setFont(&FreeMonoBold9pt7b);
    display.setTextColor(GxEPD_BLACK);

    display.setFullWindow();
    display.firstPage();

    do
    {
        display.fillScreen(GxEPD_WHITE);

        display.setCursor(10, 28);
        display.println("LAFVIN 2.13");

        display.setCursor(10, 52);
        display.println("ESP32 test");

        display.drawRect(4, 4, display.width() - 8, display.height() - 8,
                         GxEPD_BLACK);

        display.drawLine(0, 0, display.width() - 1,
                         display.height() - 1, GxEPD_BLACK);

        display.drawLine(display.width() - 1, 0, 0,
                         display.height() - 1, GxEPD_BLACK);
    }
    while (display.nextPage());
}

void setup()
{
    Serial.begin(115200);
    delay(3000);

    Serial.println();
    Serial.println("LAFVIN 2.13-inch e-paper V4 test");
    Serial.println("Initializing SPI");

    SPI.begin(
        PIN_SPI_SCK,
        -1,
        PIN_SPI_MOSI,
        PIN_EPD_CS
    );

    Serial.printf("BUSY before init: %d\n", digitalRead(PIN_EPD_BUSY));

    // 115200 is the diagnostic baud rate.
    // true enables the initial hardware reset.
    // 2 requests a 2 ms reset pulse.
    // false means no pulldown reset handling.
    display.init(115200, true, 2, false);

    Serial.println("Display initialized");
    Serial.println("Drawing test screen");

    drawTestScreen();

    Serial.println("Refresh complete");
    Serial.println("Putting display to sleep");

    display.hibernate();

    Serial.println("Done");
}

void loop()
{
}