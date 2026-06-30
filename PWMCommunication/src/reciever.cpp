#include <Arduino.h>
#define RISING_PIN 2
#define FALLING_PIN 3
#define SCALAR_BITS 6
#define STARTING_CHAR ' '
#define timingFunc(n) micros(n)

//works!!

bool isReading = false;
enum class CharReadingState : byte {None, StartedTiming, Done};


// volatile variables are for when you are manipulating variables with interrupts
volatile unsigned long startCharTime = 0;
volatile unsigned long charLengthTime = 0;

volatile CharReadingState charReadingState = CharReadingState::None;

void startChar_ISR()
{
  startCharTime = timingFunc();
  charReadingState = CharReadingState::StartedTiming;
}

void findTimePassed_ISR()
{
  // Handle bad state
  if(charReadingState != CharReadingState::StartedTiming) return;

  charLengthTime = timingFunc()- startCharTime;
  charReadingState = CharReadingState::Done;
}

void printLetterIfReady(unsigned long signalWidth)
{
  if(charReadingState != CharReadingState::Done) return;

  charReadingState = CharReadingState::None;

  char letter = (signalWidth >> SCALAR_BITS) + STARTING_CHAR -1;
 
  // if(letter == '[')
  // {
  //   isReading = true;
  // }
  // else if(letter == ']')
  // {
  //   isReading = false;
  // }
 
  // if(!isReading) return;
 
  Serial.print(letter);
  Serial.print(" (");
  Serial.print(signalWidth);
  Serial.println(" )");
}

void setup() {
  pinMode(RISING_PIN, INPUT);
  pinMode(FALLING_PIN, INPUT);

  attachInterrupt(digitalPinToInterrupt(FALLING_PIN), findTimePassed_ISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(RISING_PIN), startChar_ISR, RISING);

  Serial.begin(115200);
}

void loop() 
{
  printLetterIfReady(charLengthTime);
}
