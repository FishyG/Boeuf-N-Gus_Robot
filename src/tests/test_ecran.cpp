// test_ecran.cpp - Test de l'ecran LCD seul
// Les yeux clignent toutes les 3 s. Tenir le bumper GAUCHE : yeux fermes.

#include <LibRobus.h>
#include "config.h"
#include "ecran.h"

void setup() {
    BoardInit();
    ecran_init();
}

void loop() {
    if (ROBUS_IsBumper(LEFT)) {
        ecran_dormir();
    } else {
        ecran_animer();
    }
}
