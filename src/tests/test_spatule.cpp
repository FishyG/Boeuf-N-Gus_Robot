// test_spatule.cpp - Test de la spatule seule
//   bumper AVANT : un tour de spatule
//
// Affiche si le clic est arrive et la duree du tour. Si le bras tourne dans
// le mauvais sens, changer SENS_SPATULE ; trop vite ou trop lent,
// VITESSE_SPATULE (config.h).

#include <LibRobus.h>

#include "config.h"
#include "spatule.h"

static int nb_tours = 0;
static int nb_echecs = 0;

static void faire_un_tour() {
    unsigned long t_debut = millis();
    bool reussi = spatule_ramasser();
    unsigned long duree = millis() - t_debut;

    if (reussi) {
        nb_tours++;
        LOG_VAL("Tour complet, duree (ms)", duree);
    } else {
        nb_echecs++;
        LOG("ECHEC : pas de clic, moteur arrete");
    }
    LOG(String("Bilan : ") + nb_tours + " reussi(s), " + nb_echecs + " echec(s)");
}

void setup() {
    BoardInit();
    spatule_init();
    LOG("test_spatule : bumper AVANT pour un tour");
}

void loop() {
    static bool avant_appuye = false;
    bool appuye = ROBUS_IsBumper(FRONT);

    if (appuye && !avant_appuye) {  // on vient d'appuyer
        faire_un_tour();
    }
    avant_appuye = appuye;
}
