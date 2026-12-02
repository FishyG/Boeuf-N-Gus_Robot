// test_commande.cpp - Test de la reception des commandes par la manette IR
// Presenter une carte de chef a la manette : le robot affiche le chef et sa
// recette dans l'ordre de prise (pain du dessous en premier).
// Les messages refuses (mauvaise adresse, message abime, chef inconnu)
// sont affiches aussi.

#include <LibRobus.h>

#include "commande.h"
#include "config.h"

void setup() {
    BoardInit();
    commande_init();
    LOG("test_commande : presenter une carte a la manette");
}

void loop() {
    Commande c;
    commande_recue(c);  // affiche la commande recue, s'il y en a une
}
