/*
Projet: main.cpp robo swag
Equipe: P2
Auteurs: Jessy, RAJOUTER VOS CNOMS ICI
Description: Code epreuve du combattant
Date: Aujourd'hui lmao
*/

/* ****************************************************************************
Inclure les librairies de functions que vous voulez utiliser
**************************************************************************** */
#include <Arduino.h>  // Pour utiliser Arduino
#include <LibRobus.h> // Pour utiliser RobUS
#include "module_led.h"

int etape=1;

void init_led()
{
  etape=1;
}

void delrgb(int &etape)
{
  Serial.print(etape);
  if (etape == 1 || etape == 7)
  {
    digitalWrite(ROUGE, HIGH);
    digitalWrite(VERT, HIGH);
    digitalWrite(BLEU, HIGH);
  }

  if (etape == 2)
  {
    digitalWrite(ROUGE, LOW);
    digitalWrite(VERT, HIGH);
    digitalWrite(BLEU, HIGH);
  }

  if (etape == 3 || etape == 5)
  {
    digitalWrite(ROUGE, LOW);
    digitalWrite(VERT, LOW);
    digitalWrite(BLEU, HIGH);
  }

  if (etape == 4)
  {
    digitalWrite(ROUGE, HIGH);
    digitalWrite(VERT, HIGH);
    digitalWrite(BLEU, LOW);
  }

  if (etape == 6)
  {
    digitalWrite(ROUGE, HIGH);
    digitalWrite(VERT, LOW);
    digitalWrite(BLEU, HIGH);
  }

  /*if(etape==7)
    etape=1;*/

  etape += 1;
}



void test_ledrgb()
{
  
  //init_led();

  delrgb(etape);
  delay(6000);

  delrgb(etape);
  delay(3000);

  delrgb(etape);
  delay(3000);

  delrgb(etape);
  delay(3000);

  delrgb(etape);
  delay(3000);

  delrgb(etape);
  delay(3000);

  /*digitalWrite(LED_BUILTIN, HIGH);
  delay(1000); // Wait for 1000 millisecond(s)
  digitalWrite(LED_BUILTIN, LOW);
  delay(1000); // Wait for 1000 millisecond(s)*/
}
