#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "U+Net3493";
const char* password = "4000004507";

WebServer server(5000);


void handleStatusPost() {
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method Not Allowed");
    return;
  }

  String body = server.arg("plain");  // POST 바디 전체를 문자열로 받음
  Serial.printf("[HTTP POST] Body Received: %s\n", body.c_str());

  if (body.length() == 0) {
    server.send(400, "text/plain", "Empty body");
    return;
  }

  if (body == "Drone detected" || body == "No drone") {
    // UART 전송 전에 Serial2가 활성화됐는지 확인
    if (Serial2) {
      Serial2.println(body);
      Serial.printf("Forwarded to STM32: %s\n", body.c_str());
    } else {
      Serial.println("Serial2 not ready!");
    }
    server.send(200, "text/plain", "OK");
  } 

  
  else {
    server.send(400, "text/plain", "Unknown message");
  }
}

void setup() {
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, 3, 1);

  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected to WiFi. IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/status", HTTP_POST, handleStatusPost);
  server.begin();
  Serial.println("HTTP Server started on port 5000");
}

void loop() {
  server.handleClient();
}
