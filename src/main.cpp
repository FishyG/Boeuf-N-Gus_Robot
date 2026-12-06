#include <LibRobus.h>
#include <Arduino.h>
#include "module_led.h"
//#include "types.h"
//int etape;

//unsigned long duree = millis();

void setup()
{
  Serial.begin(9600);

  BoardInit(); // Balls XD

  pinMode(PIN_DEL_ROUGE, OUTPUT);
  pinMode(PIN_DEL_VERT, OUTPUT);
  pinMode(PIN_DEL_BLEU, OUTPUT);

   
}


void loop()
{
  
  // code
}