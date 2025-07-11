#include <Arduino.h>

// goal: 
// create a way to transmit data without using Serial
// Need a universal timer, start bit, stop bit, so and so...
// So, transmit through a pin, digital read from the nano information about the LED and stuff.  
// Working on the itsybitsy 

#define BIT_TIME 100 // 100 micros
#define TIMING_OFFSET 10 // to make sure the signal is actually 100 micros, I offset by 10 to make it align more and be more readable. 
#define OUTPIN 13
#define IDLE_STATE HIGH
#define START_BIT LOW
#define END_BIT HIGH


// Send something similar to an instruction: 
// four bits dedicated to instruction number, four bits dedicated to number of bytes following. 

enum Color
{
  RED,
  GREEN,
  BLUE
};


long SendBit(int pin, int state, int time)
{
  digitalWrite(pin, state); 
  delayMicroseconds(time - TIMING_OFFSET);
}


long EncodeColor(Color index, byte value) // turn command into the instruction
{
  uint16_t INDEXANDCOLOR = 0;

  INDEXANDCOLOR |= index << 8;
  INDEXANDCOLOR |= value;

  long length = 16; // the start bit is encoded inside the length, it is 1 here but will be converted to 0. 
  length <<= 16;
  return (long)(length | INDEXANDCOLOR); // make sure not to bitshift by length, because that will also include the startbit
}


void SendData(long data)
{

  bool isFound = false;
  SendBit(OUTPIN, START_BIT, BIT_TIME);

  for(int i = 63; i >= 0; i--)
  {
    byte currBit = data >> i & 1;
    if(!isFound)
    {
      if(currBit == 1)
      {
        isFound = true;
        SendBit(OUTPIN, LOW, BIT_TIME);
      }
    }
    else // have hit the start bit
    {
      SendBit(OUTPIN, currBit, BIT_TIME);
    }
  }

    SendBit(OUTPIN, END_BIT, BIT_TIME);
  
}




void setup() 
{
  Serial.begin(9600);
  Serial1.begin(9600);
  pinMode(OUTPIN, OUTPUT);
  digitalWrite(OUTPIN, IDLE_STATE);

}

void loop() 
{
  long data = EncodeColor(GREEN, 183); // 1001-0000 0000-0001 1011-0111
  SendData(data);
  delay(10);
}

