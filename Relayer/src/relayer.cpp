#include <Arduino.h>
#include "SenderCommands.h"

// goal: 
// create a way to transmit data without using Serial
// Need a universal timer, start bit, stop bit, so and so...
// So, transmit through a pin, digital read from the nano information about the LED and stuff.  
// Working on the itsybitsy 

#define BIT_TIME 1000 // 1 millisecond
// to make sure the signal is actually 100 micros, I offset by 10 to make it align more and be more readable. 
#define OUTPIN 13
#define IDLE_STATE HIGH
#define START_BIT LOW
#define END_BIT HIGH

#define CLOCK_PIN 11
#define SEND_BIT_STATE HIGH
#define READ_BIT_STATE LOW
#define REPLY_PIN 7

// Send something similar to an instruction: 
// four bits dedicated to instruction number, four bits dedicated to number of bytes following. 

// suppose instruction 1 is 0001-0011 0000-0000 0000-0000 0000-0000
//                          inst-byte   index     color      pad
// for now, the instruction number is just an arbitrary value that has no real meaning

void SendBit(uint32_t pin, uint32_t state, uint32_t time)
{
  // send the bit to the outputPIN
  digitalWrite(CLOCK_PIN, SEND_BIT_STATE);
  digitalWrite(pin, state); 
  delayMicroseconds(time / 2);
  digitalWrite(CLOCK_PIN, READ_BIT_STATE);
  delayMicroseconds(time / 2);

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


void SendByte(byte data)
{
  //SendBit(OUTPIN, START_BIT, BIT_TIME);
  for(byte i = 0; i < 8; i++)
  {
    byte val = data >> (7 - i) & 1;
    SendBit(OUTPIN, val, BIT_TIME);
  }
  //SendBit(OUTPIN, END_BIT, BIT_TIME);
}

byte ReadByte()
{
  byte returnVal = 0; 
  for(int i = 0; i < 8; i++)
  {// read on falling edge
    digitalWrite(CLOCK_PIN, SEND_BIT_STATE);
    delayMicroseconds(BIT_TIME / 2);
    
    returnVal |= digitalRead(REPLY_PIN) << (7 - i);
    
    digitalWrite(CLOCK_PIN, READ_BIT_STATE);
    delayMicroseconds(BIT_TIME / 2);
  }
  digitalWrite(CLOCK_PIN, IDLE_STATE); // back to idle
  return returnVal;
}


byte SendCommand(const Command& command)
{
  SendByte(command.id);
  uint32_t val = (byte)command.commandType;
  //returnVal |= val << 24;
  SendByte(val);
  val = (byte)command.length;
  //returnVal |= (val << 16);
  SendByte(val);
  for(int i = 0; i < command.length; i++)
  {
    val = command.data[i];
    //returnVal |= (val << (8 * (1 - i)));
    SendByte(val);
  }
  //SendByte(0b11111111); // extend clock cycle by 1 byte
  digitalWrite(OUTPIN, IDLE_STATE);
  digitalWrite(CLOCK_PIN, IDLE_STATE);
  byte reply = ReadByte();

  delay(command.delay);
  
  return reply;

}


void setup() 
{
  Serial.begin(9600);
  //Serial1.begin(9600);
  pinMode(OUTPIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(REPLY_PIN, INPUT_PULLUP);
  digitalWrite(OUTPIN, IDLE_STATE);
  digitalWrite(CLOCK_PIN, IDLE_STATE);

}

void loop() 
{
  SendCommand(commands[3]);
  SendCommand(commands[4]);
  SendCommand(commands[5]);
  SendCommand(commands[6]);
}

