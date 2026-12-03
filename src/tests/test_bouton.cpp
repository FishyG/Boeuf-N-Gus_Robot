// test_bouton.cpp - Test du bouton poussoir seul
// Affiche chaque appui (une seule fois par appui, meme si on le tient).
// La lecture brute, 2 fois par seconde, doit valoir 0 relache et 1 enfonce :
// si elle change sans toucher au bouton, A0 flotte (pull-down manquante).

#include <LibRobus.h>
#include "bouton.h"
#include "config.h"

void setup() {
    BoardInit();
    bouton_init();
    LOG("test_bouton : appuyer sur le bouton");
}

void loop() {
    static int nb_appuis = 0;
    if (bouton_appuye()) LOG_VAL("appui", ++nb_appuis);

    static unsigned long t = 0;
    if (millis() - t >= 500) {
        t = millis();
        LOG_VAL("lecture brute", digitalRead(PIN_BOUTON) == BOUTON_ACTIF);
    }
}
