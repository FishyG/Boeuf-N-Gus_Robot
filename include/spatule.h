#pragma once
#include <LibRobus.h>
#include "config.h"

// Spatule : un moteur fait tourner une roue a 3 pattes. Chaque patte clique
// un interrupteur (branche sur un bumper de RobUS) : 3 clics = un tour.
// Tourne jusqu'a la position de depart, puis arrete le moteur.
// Appelee une fois par etats_init(). Bloquant (quelques secondes).
// false si la position n'est pas trouvee apres DUREE_MAX_RECHERCHE_SPATULE.
bool spatule_init();

// Fait un tour de spatule pour ramasser l'ingredient.
// false si le clic n'arrive pas apres DUREE_MAX_SPATULE.
bool spatule_ramasser();
