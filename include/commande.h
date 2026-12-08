#pragma once
#include <LibRobus.h>
#include "config.h"
#include "recettes.h"

// Module commande : la manette lit une carte RFID et envoie par IR
// (NEC, adresse ADRESSE_MANETTE) le numero du chef. Le robot retrouve la
// recette de ce chef.

void commande_init();

// Non bloquant. true si une commande valide vient d'arriver : c contient la
// recette dans l'ordre de prise (pain du dessous en premier).
bool commande_recue(Commande& c);

// Les etapes de commande_recue(), publiques pour test_commande :
// Numero du chef recu par IR (1 = Bob ... 6 = Plankton), ou -1 si rien ou
// message invalide (mauvaise adresse, message abime).
int commande_lire_ir();

// Recette du chef dans l'ordre de prise. false si le numero est inconnu.
bool commande_recette(int chef, Commande& c);

// Nom du chef pour les logs, "?" si inconnu.
const char* commande_nom_chef(int chef);
