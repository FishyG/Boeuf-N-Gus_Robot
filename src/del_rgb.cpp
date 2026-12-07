
//Ce module permet d'avoir une couleur spécifique de la led en fonction de l'état du robot.

//Cette led a une anode commune, donc pour allumer une couleur, il faut mettre le pin correspondant à LOW et les autres à HIGH.
/* ****************************************************************************
Inclure les librairies de functions que vous voulez utiliser
**************************************************************************** */
#include <Arduino.h>  // Pour utiliser Arduino
#include <LibRobus.h> // Pour utiliser RobUS
#include "del_rgb.h"
#include "types.h" 
#include "config.h"


#if STUB_DEL_RGB

static EtatDel etat = DEL_ERREUR;  // Valeur par defaut : DEL_ERREUR = violet

  del_init();
  del_afficher(etat);
  

#else

//Cette fonction sera utiliser a l'etape 1 et a l'etape 7 afin d'eteindre (initialiser) la led RGB 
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


#endif
