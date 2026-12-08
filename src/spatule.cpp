#include "spatule.h"
#include <LibRobus.h>

#if STUB_SPATULE
bool spatule_init() { return true; }

bool spatule_ramasser() {
    LOG("[stub] spatule : tour");
    delay(DUREE_STUB_SPATULE);
    return true;
}

#else

static unsigned long t_debut_init = 0;  // securite : l'init ne doit pas bloquer pour toujours

static bool init_trop_longue() {
    if (millis() - t_debut_init <= DUREE_MAX_RECHERCHE_SPATULE) return false;
    analogWrite(PIN_SPATULE_PWM, 0);
    LOG("Spatule : position de depart pas trouvee");
    return true;
}

static void spatule_brake(){
    analogWrite(PIN_SPATULE_PWM, 0);
    delay(100);
}

static bool spatule_tasse_toi_du_bumper(){
    while (ROBUS_IsBumper(BUMPER_SPATULE))
    {
        if (init_trop_longue()) return false;
        analogWrite(PIN_SPATULE_PWM, VITESSE_SPATULE);
    }
    analogWrite(PIN_SPATULE_PWM, 0);
    delay(50);
    return true;
}

// Position de depart : les pattes ne sont pas a egale distance.
// 1. Le bras avance d'un clic a l'autre en s'arretant a chaque clic, et mesure
//    le temps entre deux clics.
// 2. Un temps plus long que le precedent de MARGE_GRAND_ECART : c'est le grand
//    ecart, la position de depart est trouvee.
// 3. Reset : encore CLICS_PAR_TOUR clics (un tour), puis arret.
// Securite : pas fini apres DUREE_MAX_RECHERCHE_SPATULE, moteur arrete, false.
bool spatule_init() {
    bool found_it = false;
    uint32_t start_time = 0;
    uint32_t time_between_click_prev = UINT32_MAX - MARGE_GRAND_ECART;
    uint32_t time_between_click_now = 0;
    t_debut_init = millis();

    pinMode(PIN_SPATULE_PWM, OUTPUT); // Set le moteur en mode sortie
    pinMode(PIN_SPATULE_DIR, OUTPUT); // Set le moteur en mode sortie

    digitalWrite(PIN_SPATULE_DIR, SENS_SPATULE); // Going forward

    // Se tasse de la bump si la switch est cliquer
    if (!spatule_tasse_toi_du_bumper()) return false;

    while (!found_it) {
        //Run les moteurs until bumper
        start_time = millis();
        analogWrite(PIN_SPATULE_PWM, VITESSE_SPATULE);

        // Run jusqua ce que tu hit the bumper
        while (!ROBUS_IsBumper(BUMPER_SPATULE))
        {
            if (init_trop_longue()) return false;
        }

        time_between_click_now = millis() - start_time;
        spatule_brake();

        if (time_between_click_now > time_between_click_prev + MARGE_GRAND_ECART)
        {
            LOG("Spatule : grand ecart trouve");
            found_it = true;
        }
        time_between_click_prev = time_between_click_now;
        if (!spatule_tasse_toi_du_bumper()) return false;
    }

    // Reset la spatule au top
    for (int i = 0; i < CLICS_PAR_TOUR; i++)
    {
        analogWrite(PIN_SPATULE_PWM, VITESSE_SPATULE);
        while (!ROBUS_IsBumper(BUMPER_SPATULE))
        {
            if (init_trop_longue()) return false;
        }
        if (!spatule_tasse_toi_du_bumper()) return false;
    }
    spatule_brake();
    LOG("Spatule : position de depart");
    return true;
}

// Ramasser : un tour complet = CLICS_PAR_TOUR clics.
// Un clic compte seulement si l'interrupteur etait relache depuis
// DUREE_RELACHE_CLIC : un rebond (relache tres court) n'est pas un clic.
// Securite : tour pas fini apres DUREE_MAX_SPATULE, on arrete et on retourne false.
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
