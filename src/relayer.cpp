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

// suppose instruction 1 is 0001-0011 0000-0000 0000-0000
//                          inst-byte   index    color  
// for now, the instruction number is just an arbitrary value that has no real meaning

enum Color
{
  RED,
  GREEN,
  BLUE
};


void SendBit(uint32_t pin, uint32_t state, uint32_t time)
{
  digitalWrite(pin, state); 
  delayMicroseconds(time - TIMING_OFFSET);
}


uint32_t Encode1(uint32_t index, uint32_t value) // turn command into the instruction
{
  uint32_t instruction = 0; 
  uint32_t part1 = 2;
  part1 <<= 16;
  uint32_t part2 = 1;
  part2 <<= 20;

  instruction |= value;
  instruction |= index << 8; 
  instruction |= part1;
  instruction |= part2;

  instruction <<= 8; // add the extra byte at the end? 

  return instruction;
}


void SendInt(uint32_t data)
{

  SendBit(OUTPIN, START_BIT, BIT_TIME);
  for(byte i = 0; i < 32; i++)
  {
    byte val = data >> (31 - i) & 1;
    SendBit(OUTPIN, val, BIT_TIME);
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
  uint32_t data = Encode1(GREEN, 183); // 0001-0011 0000-0001 1011-0111
  SendInt(data);
  Serial.println(data);
  delay(1000);
}

