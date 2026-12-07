#include "del_rgb.h"
#include <LibRobus.h>
#include "config.h"

#if STUB_DEL
// Fausse version : affiche l'etat seulement quand il change.
void del_init() {}

void del_afficher(EtatDel etape) {
    static int8_t derniere = -1;
    if (etape == derniere) return;
    derniere = etape;
    LOG(String("[stub] DEL : ") + etape);
}

#else

// Eteint la DEL.
void del_init()
{

pinMode(PIN_DEL_ROUGE, OUTPUT);
pinMode(PIN_DEL_VERT, OUTPUT);
pinMode(PIN_DEL_BLEU, OUTPUT);


digitalWrite(PIN_DEL_ROUGE, HIGH);
digitalWrite(PIN_DEL_VERT, HIGH);
digitalWrite(PIN_DEL_BLEU, HIGH);
LOG("DEL_INIT : LED RGB eteinte");
  
}


void del_afficher(EtatDel etape)
{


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


#endif
