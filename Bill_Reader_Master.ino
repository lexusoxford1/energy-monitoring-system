#include <Wire.h>
#include <WiFiS3.h>
#include <ArduinoHttpClient.h>

// WiFi Credentials
const char* ssid = "Hello-World";            //wifi name
const char* password = "CSharp07";  //wifi password

// Server Info
const char* serverHost = "192.168.101.100";  // replace with your local server IP, use ipconfig in cmd to see the ip
const int serverPort = 4000;
const int serverPort2 = 3000;

const char* serverPath = "/api/sensordata";
const char* serverPath2 = "/api/sensordata2";  //NEW

//IPAddress serverIP(192, 168, 254, 187);
WiFiClient wifiClient;

void setup() {
  Serial.begin(115200);
  Wire.begin();  // Master

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nWiFi connected");
}

void loop() {
  readFromSlave(8, "Slave 1"); 
  delay(10000);  // 10 seconds interval
  readFromSlave2(9, "Slave 2");
  delay(10000);  // 10 seconds interval
}

void readFromSlave(uint8_t address, const String& label) {
  Wire.requestFrom(address, 32);
  String response = "";
  while (Wire.available()) {
    char c = Wire.read();
    if (c >= 32 && c <= 126)  // Only printable characters
      response += c;
  }

  response.trim();
  response.replace(" ", "");  // Remove extra spaces
  Serial.println(label + " response: " + response);

  if (response == "ERR" || response.length() == 0) return;

  // float voltage = 0, watt = 0;
  // sscanf(response.c_str(), "%f,%f", &voltage, &watt);
  // sendToServer(voltage, watt, label);
  //float voltage = 0, watt = 0;
  int commaIndex = response.indexOf(',');
  if (commaIndex == -1) {
    Serial.println("No comma found in response.");
    return;
  }

  String voltageStr = response.substring(0, commaIndex);
  String wattStr = response.substring(commaIndex + 1);
  float voltage = voltageStr.toFloat();
  float watt = wattStr.toFloat();

  // Serial.print("Response hex: ");
  // for (int i = 0; i < response.length(); i++) {
  //   Serial.print((int)response[i], HEX);
  //   Serial.print(" ");
  // }
  // Serial.println();

  //int parsed = sscanf(response.c_str(), "%f,%f", &voltage, &watt);
  if (voltage == 0.0 && voltageStr != "0" && voltageStr != "0.0") {
    Serial.println("Failed to parse voltage.");
    return;
  }
  if (watt == 0.0 && wattStr != "0" && wattStr != "0.0") {
    Serial.println("Failed to parse watt.");
    return;
  }

  sendToServer(voltage, watt, label);

  
  // if (parsed == 2) {
  //   sendToServer(voltage, watt, label);
  // } else {
  //   Serial.println("Failed to parse data: " + response);
  // }

}

void readFromSlave2(uint8_t address, const String& label) {
  Wire.requestFrom(address, 32);
  String response = "";
  while (Wire.available()) {
    char c = Wire.read();
    if (c >= 32 && c <= 126)  // Only printable characters
      response += c;
  }

  response.trim();
  response.replace(" ", "");  // Remove extra spaces
  Serial.println(label + " response: " + response);

  if (response == "ERR" || response.length() == 0) return;

  // float voltage = 0, watt = 0;
  // sscanf(response.c_str(), "%f,%f", &voltage, &watt);
  // sendToServer(voltage, watt, label);
  //float voltage = 0, watt = 0;
  int commaIndex = response.indexOf(',');
  if (commaIndex == -1) {
    Serial.println("No comma found in response.");
    return;
  }

  String voltageStr = response.substring(0, commaIndex);
  String wattStr = response.substring(commaIndex + 1);
  float voltage = voltageStr.toFloat();
  float watt = wattStr.toFloat();

  // Serial.print("Response hex: ");
  // for (int i = 0; i < response.length(); i++) {
  //   Serial.print((int)response[i], HEX);
  //   Serial.print(" ");
  // }
  // Serial.println();

  //int parsed = sscanf(response.c_str(), "%f,%f", &voltage, &watt);s
  if (voltage == 0.0 && voltageStr != "0" && voltageStr != "0.0") {
    Serial.println("Failed to parse voltage.");
    return;
  }
  if (watt == 0.0 && wattStr != "0" && wattStr != "0.0") {
    Serial.println("Failed to parse watt.");
    return;
  }

  sendToServer2(voltage, watt, label);

  
  // if (parsed == 2) {
  //   sendToServer(voltage, watt, label);
  // } else {
  //   Serial.println("Failed to parse data: " + response);
  // }

}

void sendToServer(float voltage, float watt, const String& source) {
  HttpClient http(wifiClient, serverHost, serverPort);

  if (WiFi.status() == WL_CONNECTED) {
    String payload = "{\"Watt\":" + String(watt, 2) + ",\"Voltage\":" + String(voltage, 2) + ",\"Source\":\"" + source + "\"}";

    http.beginRequest();
    http.post(serverPath);
    http.sendHeader("Content-Type", "application/json");
    http.sendHeader("Content-Length", payload.length());
    http.beginBody();
    http.print(payload);
    http.endRequest();

    int statusCode = http.responseStatusCode();
    String response = http.responseBody();

    Serial.println("HTTP Code: " + String(statusCode));
    Serial.println("Server Response: " + response);
  } else {
    Serial.println("WiFi not connected.");
  }
}


void sendToServer2(float voltage, float watt, const String& source) {
  HttpClient http(wifiClient, serverHost, serverPort2);

  if (WiFi.status() == WL_CONNECTED) {
    String payload = "{\"Watt\":" + String(watt, 2) + ",\"Voltage\":" + String(voltage, 2) + ",\"Source\":\"" + source + "\"}";

    http.beginRequest();
    http.post(serverPath2);
    http.sendHeader("Content-Type", "application/json");
    http.sendHeader("Content-Length", payload.length());
    http.beginBody();
    http.print(payload);
    http.endRequest();

    int statusCode = http.responseStatusCode();
    String response = http.responseBody();

    Serial.println("HTTP Code: " + String(statusCode));
    Serial.println("Server Response: " + response);
  } else {
    Serial.println("WiFi not connected.");
  }
}
