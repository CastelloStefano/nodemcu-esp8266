#include <Arduino.h>

// NodeMCU onboard LED is on GPIO2 (D4) and is active LOW.
static const uint8_t kLedPin = LED_BUILTIN;

void setup() {
  Serial.begin(DEBUG_SERIAL_BAUD);
  pinMode(kLedPin, OUTPUT);
  Serial.println();
  Serial.printf("NodeMCU ready, chip id %08X, flash %u bytes\n",
                ESP.getChipId(), ESP.getFlashChipRealSize());
}

void loop() {
  digitalWrite(kLedPin, LOW);   // on
  delay(500);
  digitalWrite(kLedPin, HIGH);  // off
  delay(500);
}
