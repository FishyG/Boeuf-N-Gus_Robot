// test_boucle_bob.cpp - Le robot au complet, mais sans manette
// Tout est reel (suiveur, couleur, spatule, DEL, ecran, bouton, assiette),
// sauf la commande : la recette de Bob arrive seule apres 10 s d'attente,
// en boucle (voir [env:test_boucle_bob] dans platformio.ini).
//   1. Poser le robot sur le JAUNE.
//   2. Apres chaque livraison, enlever le burger : 10 s plus tard, nouvelle commande.
// Moniteur a 115200. On voit :
//   -> ETAT                       chaque changement d'etat
//   [couleur] RGB ... lue / stable  ce que voit le capteur (200 ms)
//   >>> ARRET sur BLEU, position 0  chaque station comptee
//   [decision] position ... -> PRENDRE / AVANCER / RECULER / LIVRER

#include "etats.h"

void setup() {
    BoardInit();
    Serial.begin(BAUD_DEBUG);  // LOG_DEBUG : 115200 des le debut
    LOG("test_boucle_bob : commande de Bob toutes les 10 s d'attente");
    etats_init();
}

void loop() {
    etats_executer();
}
