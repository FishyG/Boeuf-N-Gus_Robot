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
// 1. Le moteur de la reguine demarre.
// 2. On compte les clics : une patte enfonce l'interrupteur. Un clic compte
//    seulement si l'interrupteur etait relache depuis DUREE_RELACHE_CLIC : un
//    rebond (relache tres court) n'est pas un clic. Ca ne depend pas du temps
//    entre les pattes, qui change d'un clic a l'autre.
//    Au depart, une patte est deja sur l'interrupteur : elle doit d'abord partir.
//    Apres CLICS_PAR_TOUR clics, la reguine a fait un tour complet.
// 3. Securite : tour pas fini apres DUREE_MAX_SPATULE, on arrete et on retourne false.
void spatule_init() {
    pinMode(PIN_SPATULE_PWM, OUTPUT);
    pinMode(PIN_SPATULE_DIR, OUTPUT);
    digitalWrite(PIN_SPATULE_DIR, SENS_SPATULE);
}

bool spatule_ramasser() {
    unsigned long t_debut = millis();
    analogWrite(PIN_SPATULE_PWM, VITESSE_SPATULE);

    uint8_t nb_clics = 0;
    bool relache = !ROBUS_IsBumper(BUMPER_SPATULE);
    unsigned long t_relache = t_debut;  // depuis quand l'interrupteur est relache

    while (nb_clics < CLICS_PAR_TOUR) {
        if (millis() - t_debut > DUREE_MAX_SPATULE) {  // la reguine est bloquee
            analogWrite(PIN_SPATULE_PWM, 0);
            return false;
        }
        bool enfonce = ROBUS_IsBumper(BUMPER_SPATULE);
        if (!enfonce) {
            if (!relache) {
                relache = true;
                t_relache = millis();
            }
        } else {
            if (relache && millis() - t_relache >= DUREE_RELACHE_CLIC) {
                nb_clics++;
            }
            relache = false;
        }
    }
    analogWrite(PIN_SPATULE_PWM, 0);
    delay(DUREE_APRES_SPATULE);
    return true;
}
#endif
