#include <LibRobus.h>
#include "del_rgb.h"


#define  PIN_DEL_ROUGE  13
#define  PIN_DEL_BLEU   33
#define  PIN_DEL_VERT   11


void setup()
{
  Serial.begin(9600);

  BoardInit(); // Balls XD

  pinMode(PIN_DEL_ROUGE, OUTPUT);
  pinMode(PIN_DEL_VERT, OUTPUT);
  pinMode(PIN_DEL_BLEU, OUTPUT);

  void del_init();
}

void del_init()
{
  digitalWrite(PIN_DEL_ROUGE, HIGH);
  digitalWrite(PIN_DEL_VERT, HIGH);
  digitalWrite(PIN_DEL_BLEU, HIGH);
  
}



void del_afficher(EtatDel etape)
{
  //Serial.println(etape);
  
  if (etape == DEL_ATTENTE) //etape 2
  {
    digitalWrite(PIN_DEL_ROUGE, LOW);
    digitalWrite(PIN_DEL_VERT, HIGH);
    digitalWrite(PIN_DEL_BLEU, HIGH);
  }

  if (etape == DEL_EN_ROUTE) //etape 3 et etape 4
  {
    digitalWrite(PIN_DEL_ROUGE, LOW);
    digitalWrite(PIN_DEL_VERT, LOW);
    digitalWrite(PIN_DEL_BLEU, HIGH);
  }

  if (etape == DEL_PRET) //etape 5
  {
    digitalWrite(PIN_DEL_ROUGE, HIGH);
    digitalWrite(PIN_DEL_VERT, HIGH);
    digitalWrite(PIN_DEL_BLEU, LOW);
  }

  if (etape == DEL_PRISE) //etape 6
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

void loop()
{

  init_led();
  delay(1000);

  del_afficher();
  //test_ledrgb();
}
