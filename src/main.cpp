#include <LibRobus.h>
#include <arduino.h>
#include "module_led.h"
int etape=1;

//unsigned long duree = millis();

void setup()
{
  Serial.begin(9600);

  BoardInit(); // Balls XD

  pinMode(ROUGE, OUTPUT);
  pinMode(VERT, OUTPUT);
  pinMode(BLEU, OUTPUT);
}

void test_ledrgb()
{
  //Serial.println(duree);
  //init_led();
  
    delrgb(etape);
  delay(3000);
   
  
    delrgb(etape);
 // delrgb(etape);
  delay(3000);
  

 
    delrgb(etape);
 // delrgb(etape);
  delay(3000);
  

  
    delrgb(etape);
  //delrgb(etape);
  delay(3000);
  

  
    delrgb(etape);
  //delrgb(etape);
  delay(3000);
  
    delrgb(etape);
 // delrgb(etape);
  delay(3000);
  
  
}
void loop()
{
  
  test_ledrgb();
}