#include <LibRobus.h>
#include "del_rgb.h"
#include "types.h"
#include "config.h"



void setup()
{
  BoardInit();
  del_init();
}


void loop()
{

  del_init();
  delay(3000);

  del_afficher(DEL_ATTENTE);
  LOG("DEL_ATTENTE : ROUGE : Le robot est en attente de la commande");
  delay(3000);

  del_afficher(DEL_EN_ROUTE);
  LOG("DEL_EN_ROUTE : JAUNE : Le robot est en route");
  delay(3000);

  del_afficher(DEL_PRET);
  LOG("DEL_PRET : BLEU :ASSEMBLAGE : Le robot est en train d'assembler la commande");
  delay(3000);

  del_afficher(DEL_EN_ROUTE);
  LOG("DEL_EN_ROUTE : JAUNE : Le robot est en route");
  delay(3000);

  del_afficher(DEL_PRISE);
  LOG("DEL_PRISE : VERTE : Le robot a pris un ingredient");
  delay(3000);

  del_afficher(DEL_ERREUR);
  LOG("DEL_ERREUR : VIOLET : Une erreur est survenue");
  delay(3000);

  del_init();
}
