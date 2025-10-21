#include <ESPAsyncWebServer.h>
#include <ESP8266WiFi.h>
#include "FS.h"

const char* ssid = "8266dukdik";
const char* password = "88888888";

AsyncWebServer server(80);

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);

  if (!SPIFFS.begin()) {
    Serial.println("Failed to mount SPIFFS");
    return;
  }

  // Check if a file exists
  if (SPIFFS.exists("/index.html")) {
    Serial.println("File exists");
  } else {
    Serial.println("File does not exist");
  }
  // Configure ESP32/ESP8266 as an access point
  WiFi.softAP(ssid, password);
  Serial.print("Access Point IP address: ");
  Serial.println(WiFi.softAPIP());

  // Route to toggle LED
  server.on("/toggle", HTTP_GET, [](AsyncWebServerRequest *request) {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    request->send(200, "application/json", "{\"status\": \"success\"}");
  });

  // Route to serve index.html
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    AsyncWebServerResponse *response = request->beginResponse(SPIFFS, "/index.html", "text/html");
    request->send(response);
  });
  
  // Start web server
  server.begin();
}


void loop() {
  // Handle client requests
}
