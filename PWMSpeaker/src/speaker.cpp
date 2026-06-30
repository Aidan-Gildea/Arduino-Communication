#include <Arduino.h>

// toggle pin 7
#define ledMask B10000000
#define SCALAR_BITS 4 
#define HALF_CHAR 8 
const char startChar = ' '; 

#define beginChar "[" 
#define endChar "]" 
 
void giveSignal() 
{
  PORTC ^= ledMask;
  PORTC ^= ledMask;
} 


void setup()
{
  pinMode(13, OUTPUT);
  PORTC = B00000000;
  Serial.begin(115200);
}

int calculateWidthHigh(char charToSend, char startCharacter)
{
  return ((charToSend - startCharacter) << SCALAR_BITS) + HALF_CHAR;
}

void loop()
{
  if(!Serial.available()) return;

  String sendMe = "[";
  sendMe.concat(Serial.readString());
  sendMe.concat("]");
  // String sendMe = "am";

  sendMe.trim();
  sendMe.toUpperCase();
  Serial.print(sendMe);
  for(unsigned int i = 0; i < sendMe.length(); i++)
  {
    char sendChar = sendMe[i];
    int widthHigh = calculateWidthHigh(sendChar, startChar);
    PORTC ^= ledMask;
    delayMicroseconds(widthHigh);
    PORTC ^= ledMask;
    delayMicroseconds(1000 - widthHigh);
    
  }
}