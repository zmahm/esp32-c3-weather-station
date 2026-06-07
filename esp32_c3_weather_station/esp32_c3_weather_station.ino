#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include "index.h"

const char* ssid = "ESP32-Weather-Station";
const char* password = "12345678";

WebServer server(80);
Adafruit_BMP280 bmp(&Wire);
bool sensorOK = false;

void handleRoot() {
  server.send_P(200, "text/html", HTML_PAGE);
}

void handleData() {
  float temp = bmp.readTemperature();
  float press = bmp.readPressure() / 100.0F;

  Serial.print("T:"); Serial.print(temp); Serial.print(" P:"); Serial.println(press);

  String tStr = isnan(temp) ? "null" : String(temp, 1);
  String pStr = isnan(press) ? "null" : String(press, 1);

  String json = "{\"temperature\":" + tStr +
                ",\"pressure\":" + pStr +
                ",\"sensor_ok\":" + (sensorOK ? "true" : "false") + "}";
  server.sendHeader("Cache-Control", "no-cache");
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n--- Booting Weather Station ---");

  Wire.begin(8, 10);

  sensorOK = bmp.begin(0x76);
  if (!sensorOK) {
    Serial.println("BMP280 not found.");
  } else {
    Serial.println("BMP280 found.");
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                    Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16,
                    Adafruit_BMP280::FILTER_OFF,
                    Adafruit_BMP280::STANDBY_MS_63);
  }

  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();

  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("URL: http://");
  Serial.println(IP);

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
}

void loop() {
  server.handleClient();
}
