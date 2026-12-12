#include "HomeSpan.h"
#include "DEV_RELAY.h"
#include <WiFi.h>

void customWiFiBegin(const char *ssid, const char *pwd) {

  Serial.println("\n[WiFi] Starting connection...");

  WiFi.begin(ssid, pwd);

  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  uint8_t result = WiFi.waitForConnectResult(20000);

  Serial.print("[WiFi] Connection result: ");
  Serial.println(result);

  if (result == WL_CONNECTED) {
    Serial.print("[WiFi] IP Address: ");
    Serial.println(WiFi.localIP());
  }
}

void setup() {

  Serial.begin(115200);

  homeSpan.setPairingCode("14323675");

  homeSpan.setWifiBegin(customWiFiBegin);

  homeSpan.begin(Category::Lighting, "Ceiling Light");

  new SpanAccessory();

    new Service::AccessoryInformation();
      new Characteristic::Identify();

    new DEV_RELAY(0);
}

void loop() {
  homeSpan.poll();
}