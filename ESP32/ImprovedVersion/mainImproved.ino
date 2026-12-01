/*
 * ============================================================
 *  IoT Challenge #1 — Smart Home Motion Sensor Node
 *  Politecnico di Milano — ANTLab
 *  Gabriele Clara Di Gioacchino, Andrea Pazienza
 * ============================================================
*/

// Import Libraries
#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <esp_sleep.h>
#include <esp_wifi.h> // added for esp_wifi_set_max_tx_power

// Pin Definitions
#define PIR_PIN       13    // PIR motion sensor digital output
#define LDR_PIN       34    // LDR analog output (ADC1 — safe with Wi-Fi)


// Deep Sleep duration in microseconds
// leader_personcode = 10717254  →  AB = 54
// X = (54 % 50 + 5) / 10 = 0.9 seconds
#define DEEP_SLEEP_US   900000ULL   // 0.9 seconds

// ADC resolution: ESP32 ADC = 12-bit → values 0–4095
#define ADC_MAX         4095

// Define sink address (broadcast)
uint8_t sinkAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Timing Variables (for energy estimation)
unsigned long t_boot_start;
unsigned long t_sense_start;
unsigned long t_wifi_start;
unsigned long t_tx_start;
unsigned long t_boot_end;
unsigned long t_sense_end;
unsigned long t_wifi_end;
unsigned long t_tx_end;

// Transmission Flags
volatile bool txDone = false;
volatile bool txSuccess = false;

// RTC slow memory: Persists across deep sleep
RTC_DATA_ATTR bool lastMotion = false;
RTC_DATA_ATTR int lastIlluminance = -1;  // -1 forces TX on first boot

// Transmission Report
void onDataSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  txSuccess = (status == ESP_NOW_SEND_SUCCESS);
  txDone = true;
}

// Setup
void setup() {

  Serial.begin(115200);
  // Serial.begin() needs delay() to stabilize on ESP32
  delay(200);

  // Timing: mark boot start
  t_boot_start = micros(); // start timing after serial is ready

  // Pin configuration
  pinMode(PIR_PIN, INPUT);

  // Timing: boot phase ends here
  t_boot_end = micros();

  // Sensor reading
  // Timing: mark sensing start
  t_sense_start = micros();

  // Read PIR sensor: HIGH = motion detected, LOW = no motion
  bool motionDetected = digitalRead(PIR_PIN);
  // Single ADC read — sufficient for Wokwi simulation (no hardware noise)
  int ldrRaw = analogRead(LDR_PIN);
  // Convert raw ADC to a 0–100 illuminance percentage
  int illuminance = map(ldrRaw, 0, ADC_MAX, 0, 100);

  // DECISION: has state changed?
  bool motionChanged = (motionDetected != lastMotion);
  bool lightChanged  = (abs(illuminance - lastIlluminance) > 5); //
  bool stateChanged  = motionChanged || lightChanged;

  // Timing: sensing phase ends here
  t_sense_end = micros();

  Serial.printf("[SENSOR] Motion: %s | LDR raw: %d | Illuminance: %d%%\n",
    motionDetected ? "DETECTED" : "NOT DETECTED", ldrRaw, illuminance);

  if (stateChanged) {
    Serial.println("[TX] State changed — transmitting");

    // Timing: mark Wi-Fi start
    t_wifi_start = micros();

    // WI-FI init (only when needed)
    WiFi.mode(WIFI_STA);
    // Power setting to 2 dBm
    esp_wifi_set_max_tx_power(8);  //from standard 19.5 dBm to 2 dBm — optimization

    // Initialize ESP-NOW
    esp_now_init();
    // Send callback
    esp_now_register_send_cb(onDataSent);

    // Peer Registration: Register sink node as ESP-NOW peer
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, sinkAddress, 6);  // set MAC address

    peer.channel = 0;                        // 0 = current channel
    peer.encrypt = false;                    // no encryption needed

    esp_now_add_peer(&peer);

    // Timing: Wi-Fi phase ends here
    t_wifi_end = micros();

    // Build and transmit message
    // Timing: mark transmission start
    t_tx_start = micros();

    // Build message string in the required format
    char message[64];
    snprintf(message, sizeof(message), "%s-LUMINOSITY:%d",
             motionDetected? "MOTION_DETECTED" : "MOTION_NOT_DETECTED",
             illuminance);

    // Send via ESP-NOW to broadcast address
    esp_err_t result = esp_now_send(
      sinkAddress,
      (uint8_t*)message,
      strlen(message) + 1   // +1 to include null terminator
    );

    // Error check
    if (result != ESP_OK) {
      Serial.println("[ERROR] esp_now_send failed immediately.");
    }

    // Wait for TX callback to confirm delivery (max 200ms timeout)
    unsigned long wait = millis();
    while (!txDone && millis() - wait < 200) { delay(1); }

    // update RTC memory
    lastMotion = motionDetected;
    lastIlluminance = illuminance;

    // Timing: transmission phase ends here
    t_tx_end = micros();

    // Check TX callback success
    Serial.printf("[TX] Status: %s\n", txSuccess ? "SUCCESS" : "FAILED/TIMEOUT");


  } else {
    t_wifi_start = t_sense_end; // set both to same value
    t_wifi_end = t_sense_end;  // so Wi-Fi prints 0 us

    t_tx_start = t_wifi_end;  // set both to same value
    t_tx_end   = t_wifi_end;  // so TX prints 0 us

    Serial.println("[TX] Skipped — no state change");
    // Wi-Fi never initialized — massive energy saving
  }

  // Print full cycle timing summary
  Serial.println("---- CYCLE TIMING SUMMARY ----");
  Serial.printf("  Boot      : %lu us\n", t_boot_end  - t_boot_start);
  Serial.printf("  Sensing   : %lu us\n", t_sense_end - t_sense_start);
  Serial.printf("  Wi-Fi     : %lu us\n", t_wifi_end  - t_wifi_start);
  Serial.printf("  TX        : %lu us\n", t_tx_end    - t_tx_start);
  Serial.printf("  Deep Sleep: %llu us (from code)\n", DEEP_SLEEP_US);
  Serial.println("--------------------------------");

  // Deep sleep
  Serial.printf("[SLEEP] Entering Deep Sleep for %.1f seconds...\n", DEEP_SLEEP_US / 1e6);
  Serial.flush();

  esp_deep_sleep(DEEP_SLEEP_US);
}

// Loop function — never reached because deep sleep causes full reboot
void loop() {
  // Intentionally empty.
  // Deep sleep resets the ESP32, so setup() runs on every cycle.
}
