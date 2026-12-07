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

void spatule_brake(){
    analogWrite(PIN_SPATULE_PWM, 0);
    delay(100);
}

void spatule_tasse_toi_du_bumper(){
    while (ROBUS_IsBumper(BUMPER_SPATULE))
    {
        analogWrite(PIN_SPATULE_PWM, VITESSE_SPATULE);
    }
    analogWrite(PIN_SPATULE_PWM, 0);
    delay(50);
};

// 1. Le moteur de la reguine demarre.
// 2. On compte les clics : une patte enfonce l'interrupteur. Un clic compte
//    seulement si l'interrupteur etait relache depuis DUREE_RELACHE_CLIC : un
//    rebond (relache tres court) n'est pas un clic. Ca ne depend pas du temps
//    entre les pattes, qui change d'un clic a l'autre.
//    Au depart, une patte est deja sur l'interrupteur : elle doit d'abord partir.
//    Apres CLICS_PAR_TOUR clics, la reguine a fait un tour complet.
// 3. Securite : tour pas fini apres DUREE_MAX_SPATULE, on arrete et on retourne false.
void spatule_init() {
    bool found_it = false;
    uint32_t start_time = 0;
    uint32_t time_between_click_prev = UINT32_MAX - 200;
    uint32_t time_between_click_now = 0;
    
    pinMode(PIN_SPATULE_PWM, OUTPUT); // Set le moteur en mode sortie
    pinMode(PIN_SPATULE_DIR, OUTPUT); // Set le moteur en mode sortie

    digitalWrite(PIN_SPATULE_DIR, SENS_SPATULE); // Going forward

    // Se tasse de la bump si la switch est cliquer
    spatule_tasse_toi_du_bumper();

    while (!found_it) {
        //Run les moteurs until bumper
        start_time = millis();
        analogWrite(PIN_SPATULE_PWM, VITESSE_SPATULE);

        // Run jusqua ce que tu hit the bumper
        while (!ROBUS_IsBumper(BUMPER_SPATULE))
        {
            /* do straight fuckall*/
            _NOP();
        }
        
        time_between_click_now = millis() - start_time;
        spatule_brake();
        LOG_VAL("millis", millis());
        LOG_VAL("start_time", start_time);
        LOG_VAL("time_between_click_now", time_between_click_now);
        LOG_VAL("time_between_click_prev", time_between_click_prev);

        if (time_between_click_now > time_between_click_prev + 200)
        {
            LOG("Found the biggest");
            found_it = true;
        }
        //delay(2000);
        time_between_click_prev = time_between_click_now;
        LOG("Tassage du bumpage");
        //delay(1000);
        spatule_tasse_toi_du_bumper();
        //delay(1000);
    }

    LOG("Doing the fuckass reset");
    //delay(2000);


    // Reset la spatule au top
    for (int i = 0; i < 3; i++)
    {
        analogWrite(PIN_SPATULE_PWM, VITESSE_SPATULE);
        while (!ROBUS_IsBumper(BUMPER_SPATULE))
        {
            /* do straight fuckall*/
            _NOP();
        }
        spatule_tasse_toi_du_bumper();
        LOG_VAL("Fruitloops", i);
        //delay(1000);
    }
    spatule_brake();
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
