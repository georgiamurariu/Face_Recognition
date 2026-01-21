#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Raul";
const char* password = "svll9855";

const char* serverURL = "http://10.248.108.105:8080/status";

const int LED_GREEN = 25;
const int LED_RED   = 26;

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("\nESP32 START");

  Serial2.begin(9600, SERIAL_8N1, 12, 13);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, HIGH);

  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverURL);

    int httpCode = http.GET();
    Serial.print("HTTP code: ");
    Serial.println(httpCode);

    if (httpCode == 200) {
      String payload = http.getString();
      Serial.print("Payload: ");
      Serial.println(payload);

      String statusText = "";
      int sPos = payload.indexOf("\"status\"");
      if (sPos >= 0) {
        int start = payload.indexOf("\"", payload.indexOf(":", sPos)) + 1;
        int end   = payload.indexOf("\"", start);
        statusText = payload.substring(start, end);
      }

      int count = 0;
      int cPos = payload.indexOf("\"count\"");
      if (cPos >= 0) {
        int start = payload.indexOf(":", cPos) + 1;
        int end   = payload.indexOf(",", start);
        if (end == -1) end = payload.indexOf("}", start);
        count = payload.substring(start, end).toInt();
      }

      Serial.print("Status: ");
      Serial.println(statusText);
      Serial.print("Count: ");
      Serial.println(count);


      if (statusText.indexOf("No face") == -1) {
        digitalWrite(LED_GREEN, HIGH);
        digitalWrite(LED_RED, LOW);
      } else {
        digitalWrite(LED_GREEN, LOW);
        digitalWrite(LED_RED, HIGH);
      }

      Serial2.print(statusText);
      Serial2.print("|");
      Serial2.println(count);
    }

    http.end();
  }

  delay(1000);
}
