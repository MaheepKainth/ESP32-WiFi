#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "";
const char* password = "";

const int ledPin = 4;

WebServer server(80);
bool ledState = false;

String getHTML() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 LED Control</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body {
      font-family: Arial, sans-serif;
      text-align: center;
      margin-top: 50px;
    }
    .button {
      display: inline-block;
      font-size: 22px;
      padding: 18px 40px;
      background-color: #008CBA;
      color: white;
      text-decoration: none;
      border-radius: 10px;
      user-select: none;
      touch-action: manipulation;
    }
    .button:active {
      background-color: #005f73;
    }
  </style>
</head>
<body>
  <h1>ESP32 Web Server</h1>
  <a href="/toggle" class="button">Toggle LED</a>
  <p>LED State: <strong>)rawliteral";

  html += (ledState ? "ON" : "OFF");

  html += R"rawliteral(</strong></p>
</body>
</html>
)rawliteral";

  return html;
}

void handleRoot() {
  server.send(200, "text/html", getHTML());
}

void handleToggle() {
  ledState = !ledState;
  digitalWrite(ledPin, ledState);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, handleRoot);

  server.on("/toggle", HTTP_GET, []() {
    ledState = !ledState;
    digitalWrite(ledPin, ledState);
    server.sendHeader("Location", "/");
    server.send(303);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}