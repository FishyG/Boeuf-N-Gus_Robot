// test_assiette.cpp - Test du capteur IR de l'assiette seul
//   Affiche la valeur du capteur toutes les 500 ms.
//   Poser le burger : "burger present". L'enlever : "burger pris".
//   Bumper ARRIERE : reset, pour refaire le test.

#include <LibRobus.h>
#include "assiette.h"
#include "config.h"

void setup() {
    BoardInit();
    assiette_init();
    LOG("test_assiette : poser puis enlever le burger");
}

void loop() {
    static unsigned long t_log = 0;

    if (assiette_burger_pris()) LOG("*** Burger pris : test reussi");
    if (ROBUS_IsBumper(REAR)) {
        assiette_reset();
        LOG("Reset");
        delay(300);  // permis : test seulement, anti-rebond du bumper
    }
    if (millis() - t_log >= 500) {
        t_log = millis();
        LOG_VAL("Capteur", assiette_valeur());
    }
}
