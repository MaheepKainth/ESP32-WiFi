# ESP32 Web Server LED Control

Controls an LED on the ESP32 DOIT DevKit V1 via a local web page.

## Functions
- `getHTML()` – Returns the webpage with a toggle button and LED status.
- `handleRoot()` – Serves the homepage (`/`).
- `server.on("/toggle", HTTP_GET, ...)` – Toggles the LED and redirects.
- `setup()` – Initializes Serial, Wi-Fi, GPIO, routes, and starts the server.
- `loop()` – Handles incoming client requests.

## Globals
- `WebServer server(80)` – HTTP server.
- `const int ledPin = 2` – LED pin.
- `bool ledState` – LED state tracker.
- `ssid`, `password` – Wi-Fi credentials.

## Usage
Upload, open Serial Monitor (115200), visit the printed IP, and press the button.
