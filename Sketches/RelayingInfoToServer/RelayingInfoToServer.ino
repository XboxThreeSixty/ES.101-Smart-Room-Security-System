#include <ESP8266WiFi.h>
#include <ArduinoJson.h>
const char* ssid = "BPstudent";
const char* pass = "studentuse";
const char* host = "10.30.1.1";
const int port = 3000;

WiFiClient client;

int reedPin = 14;
int motionPin = 13;
int reedVal = 0;
int motionVal = 0;

JsonDocument doc;
String output;

void setup() {
  Serial.begin(9600);
  pinMode(reedPin, INPUT_PULLUP);
  pinMode(motionPin, INPUT);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  
  WiFi.begin(ssid, pass);

  while(WiFi.status()!= WL_CONNECTED) {
    Serial.println("Connecting to WiFi...");
    delay(3000);
  }
  Serial.print("Connected, IP: ");
  Serial.println(WiFi.localIP());

  while(WiFi.localIP() == IPAddress(0, 0, 0, 0)) {
    delay(100);
  }
  Serial.println(WiFi.localIP());

}

void loop() {
  reedVal = digitalRead(reedPin);
  motionVal = digitalRead(motionPin);

  if(reedVal == HIGH) {
    doc["reed"] = 1;
  } else {
    doc["reed"] = 0;
  }

  if(motionVal == HIGH) {
    doc["motion"] = 1;
  } else {
    doc["motion"] = 0;
  }

  serializeJson(doc, output);
  if(doc["reed"] == 1 || doc["motion"] == 1) {
    if (client.connect(host, port)) {
      client.println("POST /event HTTP/1.1");
      client.print("Host: ");
      client.println(host);
      client.println("Content-Type: application/json");
      client.print("Content-Length: ");
      client.println(output.length());
      client.println("Connection: close");
      client.println();
      client.print(output);
    }
  }

  delay(500);
}