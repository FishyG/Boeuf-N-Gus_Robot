// test_boucle_bob.cpp - Le robot au complet, mais sans manette
// Tout est reel (suiveur, couleur, spatule, DEL, ecran, bouton, assiette),
// sauf la commande : la recette de Bob arrive seule apres 10 s d'attente,
// en boucle (voir [env:test_boucle_bob] dans platformio.ini).
//   1. Poser le robot sur le JAUNE, le capteur juste avant le ruban.
//   2. Apres chaque livraison, enlever le burger : 10 s plus tard, nouvelle commande.

#include "etats.h"

void setup() {
    BoardInit();
    LOG("test_boucle_bob : commande de Bob toutes les 10 s d'attente");
    etats_init();
}

void loop() {
    etats_executer();
}
