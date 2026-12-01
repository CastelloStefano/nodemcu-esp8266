#include <Arduino.h>

  // --- IMPOSTAZIONI REALI PER NODEMCU V3 (env:nodemcuv2) ---
  #include <ESP8266WiFi.h>
  #include <ESP8266HTTPClient.h>
  #include <WiFiClient.h>

  #include "secrets.h"  // WIFI_SSID, WIFI_PASSWORD (see include/secrets.h.example)
  const char* ssid     = WIFI_SSID;
  const char* password = WIFI_PASSWORD;

  const int RELAY_ACTIVE_LEVEL = LOW;  // Il tuo relè eBay è Trigger Low Level
  const int RELAY_PIN = D1;            // GPIO 5 (pin D1 sulla NodeMCU)

  // Tempi reali di esercizio (in millisecondi)
  const unsigned long CHECK_INTERVAL = 120000; // 2 minuti
  const unsigned long BOOT_WAIT      = 240000; // 4 minuti
  const unsigned long OFF_DURATION   = 15000;  // 15 secondi

// =========================================================================
// PARAMETRI COMUNI
// =========================================================================
const int MAX_FAILED_CHECKS = 3;

// Per simulare la caduta di internet su Wokwi, cambia temporaneamente
// questo URL con uno inesistente (es. "http://test-fallimento-12345.it")
const char* testUrl =  "http://google.com";

int failedCount = 0;

// Prototipi delle funzioni
void connettiWiFi();
bool checkInternet();
void riavviaAntenna();

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(RELAY_PIN, OUTPUT);
  // Mette subito il relè a riposo (contatto COM-NC chiuso -> antenna ACCESA)
  digitalWrite(RELAY_PIN, !RELAY_ACTIVE_LEVEL);

  Serial.println("\n=== Avvio Watchdog Antenna 5G ===");

    Serial.println("[Modalità: PRODUZIONE NODEMCU - Tempi reali]");

  connettiWiFi();

  Serial.print("Attesa iniziale di ");
  Serial.print(BOOT_WAIT / 1000);
  Serial.println(" secondi prima di iniziare i controlli...");
  delay(BOOT_WAIT);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi locale disconnesso. Tentativo di riconnessione...");
    connettiWiFi();
  }

  Serial.print("Verifica connessione internet... ");

  if (checkInternet()) {
    Serial.println("OK! Connessione attiva.");
    failedCount = 0;
  } else {
    failedCount++;
    Serial.print("FALLITO! Errori consecutivi: ");
    Serial.print(failedCount);
    Serial.print("/");
    Serial.println(MAX_FAILED_CHECKS);
  }

  if (failedCount >= MAX_FAILED_CHECKS) {
    riavviaAntenna();
    failedCount = 0;

    Serial.print("Attesa di ");
    Serial.print(BOOT_WAIT / 1000);
    Serial.println(" secondi per il riavvio dell'antenna...");
    delay(BOOT_WAIT);
  } else {
    delay(CHECK_INTERVAL);
  }
}

bool checkInternet() {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  http.setTimeout(5000);


    WiFiClient client;
    if (!http.begin(client, testUrl)) return false;

  int httpCode = http.GET();
  http.end();

  return (httpCode > 0);
}

void connettiWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  int tentativi = 0;
  while (WiFi.status() != WL_CONNECTED && tentativi < 30) {
    delay(500);
    Serial.print(".");
    tentativi++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnesso al Wi-Fi! IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nRouter Wi-Fi non raggiungibile al momento.");
  }
}

void riavviaAntenna() {
  Serial.println("!!! RIAVVIO ANTENNA 5G IN CORSO !!!");

  // Attiva il relè -> apre il contatto COM-NC -> toglie corrente
  digitalWrite(RELAY_PIN, RELAY_ACTIVE_LEVEL);
  Serial.print("Corrente tolta. Attesa ");
  Serial.print(OFF_DURATION / 1000);
  Serial.println(" secondi...");
  delay(OFF_DURATION);

  // Disattiva il relè -> richiude il contatto COM-NC -> ridà corrente
  digitalWrite(RELAY_PIN, !RELAY_ACTIVE_LEVEL);
  Serial.println("Corrente ripristinata.");
}
 