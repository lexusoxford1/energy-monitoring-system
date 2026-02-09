#include <Wire.h>
#include <PZEM004Tv30.h>
#include <SoftwareSerial.h>

SoftwareSerial pzemSerial(10, 11);  // RX, TX
//SoftwareSerial pzemSerial(1, 0); // RX, TX
PZEM004Tv30 pzem(pzemSerial);
//PZEM004Tv30 pzem(Serial);  //

float voltage = 0;
float power = 0;
float energy = 0;

void setup() {
  Wire.begin(9);  // use 8 on the first slave
  Wire.onRequest(sendData);
  Serial.begin(9600);
  pzemSerial.begin(9600);
}

void loop() {
  voltage = pzem.voltage();
  delay(100);
  energy = pzem.energy(); //NEW
  delay(100);
  power = pzem.power();


  // voltage = 215.80;
  // power = 6.40;
  Serial.print("Voltage: ");
  Serial.println(voltage);
  Serial.print("Power: ");
  Serial.println(power);
  Serial.print("Energy: ");  //NEW
  Serial.println(energy);
  sendData();
  delay(1000);
}

void sendData() {
  char vbuf[10], pbuf[10], buffer[30];

  if (isnan(voltage) || isnan(energy)) { //NEW from power to energy
    Wire.write("ERR");
    Serial.println("ERR");
    return;
  }
  dtostrf(voltage, 6, 2, vbuf);
  dtostrf(energy, 6, 2, pbuf); //NEW from power to energy
  snprintf(buffer, sizeof(buffer), "%s,%s", vbuf, pbuf);

  Serial.print("Sending: ");
  Serial.println(buffer);

  Wire.write((const uint8_t*)buffer, strlen(buffer));
  //Wire.write(buffer);
}
