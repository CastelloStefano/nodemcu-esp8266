// Router watchdog v2 (env: watchdog_v2).
// - Connects to Wi-Fi and checks internet every CHECK_INTERVAL.
// - If internet (or Wi-Fi) is down for OUTAGE_LIMIT, power-cycles the router
//   through the relay, then waits BOOT_WAIT before checking again.
// - After MAX_REBOOTS failed power cycles, waits LONG_PAUSE and starts over.
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

#include "secrets.h"  // WIFI_SSID, WIFI_PASSWORD (see include/secrets.h.example)

const int RELAY_ACTIVE_LEVEL = LOW;  // relay module is low-level trigger
const int RELAY_PIN = D1;            // GPIO5

const unsigned long CHECK_INTERVAL = 5000UL;      // 5 s between checks
const unsigned long OUTAGE_LIMIT   = 30000UL;     // 30 s down -> power cycle
const unsigned long OFF_DURATION   = 15000UL;     // router unpowered for 15 s
const unsigned long BOOT_WAIT      = 300000UL;    // 5 min for router to boot
const unsigned long LONG_PAUSE     = 3600000UL;   // 1 h after MAX_REBOOTS fails
const unsigned long WIFI_TIMEOUT   = 10000UL;     // max wait per Wi-Fi connect
const int MAX_REBOOTS = 2;

// Returns HTTP 204 with empty body when internet works.
const char* TEST_URL = "http://clients3.google.com/generate_204";

bool inOutage = false;
unsigned long outageStartMs = 0;
int rebootCount = 0;

void connectWiFi();
bool checkInternet();
void powerCycleRouter();
void waitWithLog(unsigned long ms, const char* reason);

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(RELAY_PIN, OUTPUT);
  // Relay at rest: COM-NC closed -> router powered.
  digitalWrite(RELAY_PIN, !RELAY_ACTIVE_LEVEL);

  Serial.println("\n=== Router watchdog v2 ===");

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  connectWiFi();

  // Router and NodeMCU may have just powered up together.
  waitWithLog(BOOT_WAIT, "initial wait before first check");
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi disconnected, reconnecting...");
    connectWiFi();
  }

  bool ok = checkInternet();

  if (ok) {
    if (inOutage || rebootCount > 0) {
      Serial.println("Internet is back. Counters reset.");
    }
    Serial.println("Internet OK");
    inOutage = false;
    rebootCount = 0;
  } else {
    if (!inOutage) {
      inOutage = true;
      outageStartMs = millis();
    }
    unsigned long downMs = millis() - outageStartMs;
    Serial.printf("Internet DOWN for %lu s (limit %lu s)%s\n",
                  downMs / 1000, OUTAGE_LIMIT / 1000,
                  WiFi.status() == WL_CONNECTED ? "" : " [no Wi-Fi]");

    if (downMs >= OUTAGE_LIMIT) {
      if (rebootCount < MAX_REBOOTS) {
        rebootCount++;
        Serial.printf("Power cycle attempt %d/%d\n", rebootCount, MAX_REBOOTS);
        powerCycleRouter();
        waitWithLog(BOOT_WAIT, "router boot");
      } else {
        Serial.printf("%d power cycles did not help.\n", MAX_REBOOTS);
        waitWithLog(LONG_PAUSE, "long pause before retrying");
        rebootCount = 0;
      }
      // Start a fresh 30 s window after the wait.
      inOutage = false;
      return;
    }
  }

  delay(CHECK_INTERVAL);
}

bool checkInternet() {
  if (WiFi.status() != WL_CONNECTED) return false;

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(5000);
  if (!http.begin(client, TEST_URL)) return false;

  int httpCode = http.GET();
  http.end();
  return httpCode == 204;
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < WIFI_TIMEOUT) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWi-Fi connected, IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nWi-Fi not reachable right now.");
  }
}

void powerCycleRouter() {
  // Relay on -> COM-NC opens -> router loses power.
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_LEVEL);
  Serial.printf("Router power OFF for %lu s...\n", OFF_DURATION / 1000);
  delay(OFF_DURATION);

  // Relay off -> COM-NC closes -> router powered again.
  digitalWrite(RELAY_PIN, !RELAY_ACTIVE_LEVEL);
  Serial.println("Router power ON.");
}

void waitWithLog(unsigned long ms, const char* reason) {
  Serial.printf("Waiting %lu s (%s)...\n", ms / 1000, reason);
  delay(ms);
}
