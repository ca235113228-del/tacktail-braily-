#include <stdio.h>
#include <conio.h>
#include <ESP8266WiFi.h>

WiFiClient client;
WiFiServer server(80);

const char* ssid = "iot";
const char* password = "1234567890";

String command = "";   // Command received from Android device

// Motor Control Pins
int rightRelay2 = 13;   // D7
int rightRelay1 = 15;   // D8
int leftRelay2  = 0;    // D3
int leftRelay1  = 2;    // D4
int eneLeftRelay  = 12; // D6
int eneRightRelay = 14; // D5

int relaySpeed = 255;   // Default speed (0-255)

void setup() {
  Serial.begin(115200);

  pinMode(eneLeftRelay, OUTPUT);
  pinMode(eneRightRelay, OUTPUT);
  pinMode(leftRelay1, OUTPUT);
  pinMode(leftRelay2, OUTPUT);
  pinMode(rightRelay1, OUTPUT);
  pinMode(rightRelay2, OUTPUT);

  digitalWrite(eneLeftRelay, LOW);
  digitalWrite(eneRightRelay, LOW);
  digitalWrite(leftRelay1, LOW);
  digitalWrite(leftRelay2, LOW);
  digitalWrite(rightRelay1, LOW);
  digitalWrite(rightRelay2, LOW);

  connectWiFi();
  server.begin();
}

void loop() {

  client = server.available();
  if (!client) return;

  command = checkClient();
  Serial.println(command);

  if (command == "on" || command == "frente" || command == "a frente")
      onRelay();

  else if (command == "reverse" || command == "reverso" || command == "voltar")
      reverseRelay();

  else if (command == "left" || command == "esquerda")
      leftRelay();

  else if (command == "right" || command == "direita")
      rightRelay();

  else if (command == "stop" || command == "pare" || command == "parar" || command == "parando")
      stopRelay();

  sendBackEcho(command);
  command = "";
}

/* Relay Forward */
void onRelay() {

  analogWrite(eneLeftRelay,150);
  analogWrite(eneRightRelay,150);

  digitalWrite(leftRelay1,HIGH);
  digitalWrite(leftRelay2,LOW);

  digitalWrite(rightRelay1,HIGH);
  digitalWrite(rightRelay2,LOW);
}

/* Relay Reverse */
void reverseRelay() {

  analogWrite(eneLeftRelay,150);
  analogWrite(eneRightRelay,150);

  digitalWrite(leftRelay1,LOW);
  digitalWrite(leftRelay2,HIGH);

  digitalWrite(rightRelay1,LOW);
  digitalWrite(rightRelay2,HIGH);
}

/* Turn Left */
void leftRelay() {

  analogWrite(eneLeftRelay,150);
  analogWrite(eneRightRelay,150);

  digitalWrite(leftRelay1,LOW);
  digitalWrite(leftRelay2,HIGH);

  digitalWrite(rightRelay1,HIGH);
  digitalWrite(rightRelay2,LOW);
}

/* Turn Right */
void rightRelay() {

  analogWrite(eneLeftRelay,150);
  analogWrite(eneRightRelay,150);

  digitalWrite(leftRelay1,HIGH);
  digitalWrite(leftRelay2,LOW);

  digitalWrite(rightRelay1,LOW);
  digitalWrite(rightRelay2,HIGH);
}

/* Stop */
void stopRelay() {

  analogWrite(eneLeftRelay,0);
  analogWrite(eneRightRelay,0);

  digitalWrite(leftRelay1,LOW);
  digitalWrite(leftRelay2,LOW);

  digitalWrite(rightRelay1,LOW);
  digitalWrite(rightRelay2,LOW);
}

/* Connect WiFi */
void connectWiFi() {

  Serial.println("Connecting to WIFI");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print("..");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("NodeMCU Local IP is : ");
  Serial.println(WiFi.localIP());
}

/* Check command from Android */
String checkClient() {

  while(!client.available())
    delay(1);

  String request = client.readStringUntil('\r');

  request.remove(0,5);
  request.remove(request.length()-9,9);

  return request;
}

/* Send command back to Android */
void sendBackEcho(String echo) {

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("");

  client.println("<!DOCTYPE HTML>");
  client.println("<html>");
  client.println(echo);
  client.println("</html>");

  client.stop();
  delay(1);
}