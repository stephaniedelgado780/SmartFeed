#include "HX711.h"

#define DT_PIN 4
#define SCK_PIN 5

HX711 scale;

void setup() {
    Serial.begin(115200);
    delay(2000);

    Serial.println("SmartFeed Load Cell Test");

    scale.begin(DT_PIN, SCK_PIN);
}

void loop() {

    if (scale.is_ready()) {

        long rawReading = scale.read();

        Serial.print("Raw reading: ");
        Serial.println(rawReading);
    }

    else {
        Serial.println("HX711 not ready");
    }

    delay(500);
}