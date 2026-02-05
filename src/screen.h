#ifndef PINFINDER_SCREEN_H
#define PINFINDER_SCREEN_H

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <stdarg.h>   // for va_list
#include <stdio.h>    // for vsnprintf

// ================= DISPLAY CONFIG =================
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT   64
#define OLED_RESET     -1
#define SCREEN_ADDRESS 0x3C  // 0x3C or 0x3D

// ================= DISPLAY OBJECT =================
static Adafruit_SSD1306 display(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        &Wire,
        OLED_RESET
);

// ================= API =================

inline bool screen_begin() {
    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        return false;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.display();
    return true;
}

inline void screen_clear() {
    display.clearDisplay();
    display.setCursor(0, 0);
}

inline void screen_display() {
    display.display();
}

inline void screen_set_cursor(uint8_t x, uint8_t y) {
    display.setCursor(x, y);
}

inline void screen_set_text_size(uint8_t size) {
    display.setTextSize(size);
}

// ================= PRINTF-LIKE FUNCTION =================
inline void screen_printf(const char *fmt, ...) {
    char buffer[128];  // adjust size if needed

    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    display.print(buffer);
}

#endif // PINFINDER_SCREEN_H
