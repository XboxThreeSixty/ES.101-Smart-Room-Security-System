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
    Serial.println("Reed Switch detects movement");
    doc["reed"] = true;
  } else {
    doc["reed"] = false;
  }

  if(motionVal == HIGH) {
    Serial.println("PIR Sensor detects movement");
    doc["motion"] = true;
  } else {
    doc["motion"] = false;
  }

  serializeJson(doc, output);
  if(doc["reed"] || doc["motion"]) {
    if (client.connect(host, port)) {
      client.println("GET /event HTTP/1.1");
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

  delay(250);
}