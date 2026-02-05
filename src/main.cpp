#include <Arduino.h>
#include "screen.h"

constexpr uint8_t PROBE_PIN = 12;

// ---------------- PIN DEFINITIONS ----------------

enum HeaderPin : uint8_t {
    H_0_0, H_0_1, H_0_2, H_0_3, H_0_4,
    H_1_0, H_1_1, H_1_2, H_1_3, H_1_4,
};

struct PinDef {
    HeaderPin   id;
    const char* name;
    uint8_t     arduino;
};

constexpr PinDef pins[] = {
        { H_0_0, "0.0", 10 },
        { H_0_1, "0.1",  9 },
        { H_0_2, "0.2",  8 },
        { H_0_3, "0.3",  7 },
        { H_0_4, "0.4",  6 },
        { H_1_0, "1.0",  5 },
        { H_1_1, "1.1",  4 },
        { H_1_2, "1.2",  3 },
        { H_1_3, "1.3",  2 },
        { H_1_4, "1.4", 11 },
};

constexpr size_t PIN_COUNT = sizeof(pins) / sizeof(pins[0]);

// ---------------- STATE ----------------

const PinDef* current_pin = &pins[0];
bool touching = false;

// ---------------- SETUP ----------------

void setup() {
    Serial.begin(115200);

    if (!screen_begin()) {
        Serial.println("OLED failed!");
        while (1);
    }

    for (const auto& pin : pins) {
        Serial.print("Pin: ");
        Serial.print(pin.name);
        Serial.print(" = ");
        Serial.println(pin.arduino);
        Serial.print("Pin: ");
        Serial.print(pin.name);
        Serial.print(" = ");
        Serial.println(pin.arduino);

        pinMode(pin.arduino, OUTPUT);
    }

    pinMode(PROBE_PIN, INPUT);

    screen_clear();
    screen_set_text_size(2);
    screen_printf("PIN FINDER\n");
    screen_set_text_size(1);
    screen_printf("\nby CrazyPhil");
    screen_display();

    delay(1000);
}

// ---------------- LOOP ----------------

void loop() {
    touching = false;

    for (const auto& pin : pins) {

        // reset outputs fast
        PORTB = 0x00;
        PORTD = 0x00;

        digitalWrite(pin.arduino, HIGH);
        delayMicroseconds(100);

        if (digitalRead(PROBE_PIN)) {
            current_pin = &pin;
            touching = true;
        }

        delayMicroseconds(100);
    }

    // ---- Serial output ----
    Serial.println(touching ? "Current Header" : "Last Header");
    Serial.print(current_pin->name);
    Serial.print(" Touching=");
    Serial.println(touching ? "true" : "false");


    // ---- Screen output ----
    screen_clear();

    screen_set_text_size(2);
    screen_printf("PIN FINDER\n\n");

    screen_set_text_size(2);
    screen_printf("PIN: %s\n", current_pin->name);

    screen_set_text_size(1);
    screen_printf("Touching=%s\n", touching ? "true" : "false");

    screen_display();

    delay(200);
}
