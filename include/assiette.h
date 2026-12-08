// assiette.h - Capteur IR de l'assiette (Christopher Plantevin)
#pragma once
#include <LibRobus.h>
#include "config.h"

void assiette_init();

// A appeler en arrivant au client : oublie la commande precedente.
void assiette_reset();

// true UNE fois : le burger etait sur l'assiette, puis le client l'a pris.
// Non bloquante, a appeler a chaque tour de loop().
bool assiette_burger_pris();

// Derniere lecture du capteur (pour les tests).
uint16_t assiette_valeur();
