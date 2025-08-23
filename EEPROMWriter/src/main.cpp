#include <Arduino.h>
#include <EEPROM.h>

void setup() {
  Serial.begin(9600); 
  // put your setup code here, to run once:
  EEPROM.write(0, 1); // first one goes here
}

void loop() {
  // put your main code here, to run repeatedly:
  int value = EEPROM.read(0);
  Serial.println(value);
}