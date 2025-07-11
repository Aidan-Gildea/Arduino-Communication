#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define RED 11
#define GREEN 10
#define BLUE 9

#define READPIN 8
#define SPIKE_PIN 7

#define BIT_TIME 10000 // 100 micros
#define HALF_BIT_TIME (BIT_TIME / 2)

#define IDLE_STATE HIGH
#define START_BIT LOW
#define END_BIT HIGH

#define DEBUG_SIGNAL_ENABLED

#define NEOPIN 2

#define NUMPIXELS 12

Adafruit_NeoPixel pixels(NUMPIXELS, NEOPIN, NEO_GRB + NEO_KHZ800);
void SetRGB(byte red, byte green, byte blue)
{
  analogWrite(RED, red);
  analogWrite(GREEN, green);
  analogWrite(BLUE, blue);
}

void Command1(uint32_t command)
{
  byte index = (command << 8) >> 24;
  Serial.println(index);
  byte color = (command << 16) >> 24;
  Serial.println(color);

  switch(index)
  {
    case 0:
      SetRGB(color, 0, 0);
      break;

    case 1:
      SetRGB(0, color, 0);
      break;

    case 2:
      SetRGB(0, 0, color);
      break;

    default: 

      SetRGB(255, 255, 255);
  }
}

void Command2(uint32_t command) // opcode + index, color, color, color
{
  Serial.println("2 reached");
  byte index = (command << 4) >> 24;
  Serial.println(index);
  uint32_t color = (command << 8) >> 8;
  Serial.println(color);
  pixels.setPixelColor(index, color);
}


void Interpret(uint32_t command)
{
  byte opcode = command >> 28;
  switch(opcode)
  {
    case 1: 
      Command1(command);
      break;
    
    case 2: // set neopixel
      Command2(command);
      break;
  }
}


void Spike()
{
#ifdef DEBUG_SIGNAL_ENABLED
  digitalWrite(SPIKE_PIN, HIGH);
  digitalWrite(SPIKE_PIN, LOW);
#endif
}


void setup() 
{
  Serial.begin(9600);
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
  
  pinMode(READPIN, INPUT);
  pinMode(SPIKE_PIN, OUTPUT);
  pinMode(NEOPIN, OUTPUT);
  
  pixels.begin();
  pixels.clear();
  pixels.setBrightness(50);
}




byte previousState = IDLE_STATE;
byte currentState = IDLE_STATE;





void loop() 
{
  previousState = currentState;
  currentState = digitalRead(READPIN);

  if(!(previousState == IDLE_STATE && currentState == START_BIT)) // the start bit detected
  {
    return;
  }
  Spike();
  uint32_t command = 0;

  delayMicroseconds(BIT_TIME);
  delayMicroseconds(HALF_BIT_TIME);

  for(int i = 0; i < 32; i++)
  {
    Spike();
    command |= (((uint32_t)digitalRead(READPIN)) << (31 - i));
    delayMicroseconds(BIT_TIME);
  }
  Interpret(command);
}




