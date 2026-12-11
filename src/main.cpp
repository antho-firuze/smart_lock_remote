#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include "esp_sleep.h"

const int LED_PIN = 8; // Internal LED PIN ESP32-C3 Mini
const int BUTTON_PIN = 3;
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

typedef struct struct_message
{
  bool buttonPressed;
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void sendState(bool state)
{
  myData.buttonPressed = state;
  esp_now_send(broadcastAddress, (uint8_t *)&myData, sizeof(myData));
}

void goToSleep()
{
  // Turn off Wi-Fi cleanly before sleeping
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  // Configure GPIO 3 to wake the ESP32-C3 when pulled LOW (button press)
  esp_deep_sleep_enable_gpio_wakeup(1ULL << BUTTON_PIN, ESP_GPIO_WAKEUP_GPIO_LOW);

  esp_deep_sleep_start();
}

void setup()
{
  // Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH); // Start with LED OFF

  // pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PIN, INPUT); // Uses your external 10k pull-up resistor

  // Initialize Wi-Fi and ESP-NOW as fast as possible on wake
  WiFi.mode(WIFI_STA);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  if (esp_now_init() != ESP_OK)
  {
    goToSleep();
  }

  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);

  // Turn ON the status LED if the button is currently pressed
  if (digitalRead(BUTTON_PIN) == LOW)
  {
    digitalWrite(LED_PIN, LOW); // Active-LOW (ON)
  }

  // Stay awake and transmit "ON" for as long as the button is held LOW
  while (digitalRead(BUTTON_PIN) == LOW)
  {
    sendState(true);
    delay(30); // Send heartbeat every 30ms while held
  }

  // Button was released: turn OFF the status LED immediately
  digitalWrite(LED_PIN, HIGH); // Active-LOW (OFF)

  // Button was released (or woke from a tiny glitch): send "OFF" multiple times to ensure delivery
  for (int i = 0; i < 3; i++)
  {
    sendState(false);
    delay(15);
  }

  // Go right back to deep sleep
  goToSleep();
}

void loop()
{
  // Never reached because setup() puts the chip into deep sleep
}
