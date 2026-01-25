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
  WiFiClient client = server.available(); // Escuta novos clientes

  if (client) {
    currentTime = millis();
    previousTime = currentTime;
    Serial.println("Novo cliente conectado.");
    String currentLine = "";

    // Loop enquanto o cliente estiver conectado e não exceder o tempo limite
    while (client.connected() && currentTime - previousTime <= timeoutTime) {
      currentTime = millis();
      
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        header += c;

        if (c == '\n') {
          // Se a linha for vazia, a requisição HTTP acabou
          if (currentLine.length() == 0) {
            // Cabeçalhos HTTP
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            // --- CONTROLE DOS GPIOs ---
            
            // Controle do GPIO 16
            if (header.indexOf("GET /16/on") >= 0) {
              Serial.println("GPIO 16 LIGADO");
              output16State = "on";
              digitalWrite(output16, HIGH);
            } else if (header.indexOf("GET /16/off") >= 0) {
              Serial.println("GPIO 16 DESLIGADO");
              output16State = "off";
              digitalWrite(output16, LOW);
            }
            
            // Controle do GPIO 17
            else if (header.indexOf("GET /17/on") >= 0) {
              Serial.println("GPIO 17 LIGADO");
              output17State = "on";
              digitalWrite(output17, HIGH);
            } else if (header.indexOf("GET /17/off") >= 0) {
              Serial.println("GPIO 17 DESLIGADO");
              output17State = "off";
              digitalWrite(output17, LOW);
            }

            // --- PÁGINA HTML ---
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            
            
            client.println("<style>");
            client.println("html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
            client.println(".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px;");
            client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}");
            client.println(".button2 { background-color: #555555; border: none; color: white; padding: 16px 40px;");
            client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}");
            client.println("</style></head>");
            
            // Corpo da Página
            client.println("<body><h1>ESP32 Web Server</h1>");

            // Botão 16
            client.println("<p>GPIO 16 - Estado " + output16State + "</p>");
            if (output16State == "off") {
              client.println("<a href=\"/16/on\"><button class=\"button\">LIGAR</button></a>");
            } else {
              client.println("<a href=\"/16/off\"><button class=\"button button2\">DESLIGAR</button></a>");
            }

            // Botão 17
            client.println("<p>GPIO 17 - Estado " + output17State + "</p>");
            if (output17State == "off") {
              client.println("<a href=\"/17/on\"><button class=\"button\">LIGAR</button></a>");
            } else {
              client.println("<a href=\"/17/off\"><button class=\"button button2\">DESLIGAR</button></a>");
            }
            
            client.println("</body></html>");
            client.println();
            break; // Sai do loop while
            
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    
    // Limpa a variável header e fecha conexão
    header = "";
    client.stop();
    Serial.println("Cliente desconectado.");
    Serial.println("");
  }
}
>>>>>>> 3862c3732ecbc717289d96e76da7f9f4fa448015
