#include <Arduino.h>
#include <LittleFS.h>
#include "wifi_credencial.h"
#include <ESPAsyncWebServer.h>
#include <ESPmDNS.h>
#include <AsyncJson.h>


const int output16 = 16;
const int output17 = 17; 
AsyncWebServer serve(80);


void setup() {

  Serial.begin(115200);
  Serial.println("Iniciando...");
  WiFi.begin(ssid, password);
  while(WiFi.waitForConnectResult() != WL_CONNECTED){  
    Serial.println("Conexão falhou! Tentando novamente...");
    delay(500);
    ESP.restart();
  }
  MDNS.begin("ESP32-WEBSOCKET.local");
  pinMode(output16, OUTPUT);
  pinMode(output17, OUTPUT);
  digitalWrite(output16, LOW);
  digitalWrite(output17, LOW);

  DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
}

void loop() {
 
}

