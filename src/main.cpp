#include <Arduino.h>
#include "ultrasonic.h"

#define LED_PIN  2
#define TRIG_PIN 27
#define ECHO_PIN 21

Ultrasonic ultrasonic(TRIG_PIN, ECHO_PIN);

void setup() {
    pinMode(LED_PIN, OUTPUT);
    ultrasonic.begin();
    Serial.begin(9600);
}

void loop() {
    digitalWrite(LED_PIN, LOW);
    delay(1000);
    digitalWrite(LED_PIN, HIGH);
    delay(1000);

    float distance = ultrasonic.getDistance();
    Serial.print("distance=");
    Serial.print(distance);
    Serial.println(" cm");
}
