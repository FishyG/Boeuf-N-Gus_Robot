#include <LibRobus.h>
#include "capteurIR_assiette.h"
#include "types.h"
#include "config.h"

static const uint8_t Pin_Capteur = PIN_INPUT_CAPTEUR;

bool une_fois; // pour le test seulement

void setup()
{
  BoardInit();
  ASSiette_init();

  une_fois = false;
}


void loop(){

  if (verif_ASSiette()) { // si le burger a ete pris par le client

    LOG("Capteur : ");
    LOG(valeur);

    while(ROBUS_IsBumper(REAR)) { // si le burger a ete pris par le robot
      reset_assiette();
      LOG("Reset de l'assiette poUr prochain test !");
      LOG("Temps : ");
      LOG(millis());
      une_fois = false;
    }

  } else if (!une_fois) { // si le burger a ete pris par le robot

    une_fois = true;
    LOG("Capteur : ");
    LOG(valeur);
  } 
}
