#include <LibRobus.h>
#include "del_rgb.h"



void setup()
{
  BoardInit();
  del_init();
}


void loop()
{
  del_afficher(DEL_ATTENTE);
  LOG("DEL_ATTENTE : TURQUOISE : attente de la commande");
  delay(3000);

  del_afficher(DEL_EN_ROUTE);
  LOG("DEL_EN_ROUTE : JAUNE : deplacement");
  delay(3000);

  del_afficher(DEL_PRISE);
  LOG("DEL_PRISE : BLEU : assemblage");
  delay(3000);

  del_afficher(DEL_PRET);
  LOG("DEL_PRET : VERT : attend qu'on prenne le burger");
  delay(3000);

  del_afficher(DEL_ERREUR);
  LOG("DEL_ERREUR : ROUGE : erreur");
  delay(3000);

  del_afficher(DEL_URGENCE);
  LOG("DEL_URGENCE : ROUGE : bouton d'urgence");
  delay(3000);

  del_init();
  LOG("Eteinte");
  delay(3000);
}
