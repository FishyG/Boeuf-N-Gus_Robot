#pragma once
#include "config.h"

// Spatule : un moteur fait faire un tour au bras. Un interrupteur (branche
// sur un bumper de RobUS) clique quand le bras revient a sa position de depart.

// Moteur arrete. Appelee une fois par etats_init().
void spatule_init();

// Fait un tour de spatule pour ramasser l'ingredient.
// false si le clic n'arrive pas apres DUREE_MAX_SPATULE.
bool spatule_ramasser();
