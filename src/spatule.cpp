#include "spatule.h"
#include <LibRobus.h>

#if STUB_SPATULE
void spatule_init() {}

bool spatule_ramasser() {
    LOG("[stub] spatule : tour");
    delay(DUREE_STUB_SPATULE);
    return true;
}

#else
// 1. Le moteur de la reguine demarre. Pendant DUREE_SORTIE_CLIC, on ignore l'interrupteur :
//    la reguine part de la position de depart, ou il est encore enfonce.
// 2. Le moteur de la reguine tourne jusqu'au clic suivant : la reguine a fait un tour.
// 3. Securite : sans clic apres DUREE_MAX_SPATULE, on arrete et on retourne false.
static void moteur(uint8_t vitesse) {
    analogWrite(PIN_SPATULE_PWM, vitesse);
}

void spatule_init() {
    pinMode(PIN_SPATULE_PWM, OUTPUT);
    pinMode(PIN_SPATULE_DIR, OUTPUT);
    digitalWrite(PIN_SPATULE_DIR, SENS_SPATULE);
}


bool spatule_ramasser() {
    unsigned long t_debut = millis();
    analogWrite(PIN_SPATULE_PWM, VITESSE_SPATULE);
    delay(DUREE_SORTIE_CLIC);

    // En gros tu run la reguine tant que ta pas click le bouton
    while (!ROBUS_IsBumper(BUMPER_SPATULE)) {
        if (millis() - t_debut > DUREE_MAX_SPATULE) { //lorsque la reguine est bloquee
            analogWrite(PIN_SPATULE_PWM, 0);
            return false;
        }
    }
    analogWrite(PIN_SPATULE_PWM, 0);
    delay(DUREE_APRES_SPATULE);
    return true;
}
#endif
