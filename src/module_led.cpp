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

//int

//Cette fonction sera utiliser a l'etape 1 et a l'etape 7 afin d'eteindre (initialiser) la led RGB 
void init_led()
{
  digitalWrite(PIN_DEL_ROUGE, HIGH);
  digitalWrite(PIN_DEL_VERT, HIGH);
  digitalWrite(PIN_DEL_BLEU, HIGH);
  
}

void del_afficher(EtatDel etape)
{
  //Serial.println(etape);
  
  if (etape == DEL_ATTENTE)
  {
    digitalWrite(PIN_DEL_ROUGE, LOW);
    digitalWrite(PIN_DEL_VERT, HIGH);
    digitalWrite(PIN_DEL_BLEU, HIGH);
  }

  if (etape == DEL_EN_ROUTE)
  {
    digitalWrite(PIN_DEL_ROUGE, LOW);
    digitalWrite(PIN_DEL_VERT, LOW);
    digitalWrite(PIN_DEL_BLEU, HIGH);
  }

  if (etape == DEL_PRET)
  {
    digitalWrite(PIN_DEL_ROUGE, HIGH);
    digitalWrite(PIN_DEL_VERT, HIGH);
    digitalWrite(PIN_DEL_BLEU, LOW);
  }

  if (etape == DEL_PRISE)
  {
    digitalWrite(PIN_DEL_ROUGE, HIGH);
    digitalWrite(PIN_DEL_VERT, LOW);
    digitalWrite(PIN_DEL_BLEU, HIGH);
  }

  if (etape == DEL_ERREUR)
  {
    digitalWrite(PIN_DEL_ROUGE, LOW);
    digitalWrite(PIN_DEL_VERT, HIGH);
    digitalWrite(PIN_DEL_BLEU, LOW);
  }



  
}
