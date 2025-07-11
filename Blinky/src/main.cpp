#include <Arduino.h>
// subtract ascii 
#define dot 1
#define dash 3
#define ignore 0
#define space 7
#define morseLength 4
#define unitLength 500


const int ledMask = B10000000;

const int letters[43][5] = 
{
  {dot, dash, dash, dash, dash},//0
  {dot, dot, dash, dash, dash},//1
  {dot, dot, dot, dash, dash},//2
  {dot, dot, dot, dot, dash},//3
  {dot, dot, dot, dot, dot},//4
  {dash, dot, dot, dot, dot},//5
  {dash, dash, dot, dot, dot},//6
  {dash, dash, dash, dot, dot},//7
  {dash, dash, dash, dash, dot},//8
  {dash, dash, dash, dash, dash},//9


  {ignore, ignore, ignore, ignore},//filler
  {ignore, ignore, ignore, ignore},//filler
  {ignore, ignore, ignore, ignore},//filler
  {ignore, ignore, ignore, ignore},//filler
  {ignore, ignore, ignore, ignore},//filler
  {ignore, ignore, ignore, ignore},//filler
  {ignore, ignore, ignore, ignore},//filler


  {dot, dash, ignore, ignore, ignore},//A
  {dash, dot, dot, dot, ignore},//B
  {dash, dot, dash, dot, ignore},//C
  {dash, dot, dot, ignore, ignore},//D
  {dot, ignore, ignore, ignore, ignore},//E
  {dot, dot, dash, dot, ignore},//F
  {dash, dash, dot, ignore, ignore},//G
  {dot, dot, dot, dot, ignore},//H
  {dot, dot, ignore, ignore, ignore},//i
  {dot, dash, dash, dash, ignore},//j
  {dash, dot, dash, ignore, ignore},//k
  {dot, dash, dot, dot, ignore},//l
  {dash, dash, ignore, ignore, ignore},//m
  {dash, dot, ignore, ignore, ignore},//n
  {dash, dash, dash, ignore, ignore},//o
  {dot, dash, dash, dot, ignore},//p
  {dash, dash, dot, dash, ignore},//Q
  {dot, dash, dot, ignore, ignore},//R
  {dot, dot, dot, ignore, ignore},//s
  {dash, ignore, ignore, ignore, ignore},//t
  {dot, dot, dash, ignore, ignore},//u
  {dot, dot, dot, dash, ignore},//v
  {dot, dash, dash, ignore, ignore},//w
  {dash, dot, dot, dash, ignore},//x
  {dash, dot, dash, dash, ignore},// y
  {dash, dash, dot, dot, ignore}//z
};

int checkWordLength(String inputWord)
{
  return inputWord.length();
}

int returnLetter(int index)
{
  return index - '0';
}

void setup() 
{
  pinMode(LED_BUILTIN, OUTPUT);
}

String worda = "HIPPO25";

void loop() 
{
  delay(5000);
  int length = checkWordLength(worda);

  // Serial.print("Start Word: ");
  for(int i = 0; i < length; i++)
  {
    int index = returnLetter(worda[i]);

    // Serial.print(worda[i]);//prints letter
    // Serial.print(": ");

    for(int j = 0; j < morseLength; j++)
    {
      int currentBeep = letters[index][j];
      if (currentBeep == ignore) break;

      // Serial.print(currentBeep);
      // Serial.print(" ");

      PORTC ^= ledMask;
      delay(currentBeep*unitLength);
      PORTC ^= ledMask;
      delay(unitLength);

      
      
    } 
    delay(3 * unitLength);
    // Serial.print("    ");
  }
  // Serial.println("   Done!");

}
