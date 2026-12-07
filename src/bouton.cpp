#include "bouton.h"

#include <Arduino.h>

#if STUB_BOUTON
void bouton_init() {}
bool bouton_appuye() { return false; }

#else
static bool stable = false;
static bool lu_avant = false;
static unsigned long t_changement = 0;

static bool lire() {
    return digitalRead(PIN_BOUTON) == BOUTON_ACTIF;
}

void bouton_init() {
    pinMode(PIN_BOUTON, INPUT);
    stable = lu_avant = lire();
}

bool bouton_appuye() {
    bool lu = lire();
    if (lu != lu_avant) {
        lu_avant = lu;
        t_changement = millis();
    }
    if (lu == stable || millis() - t_changement < DUREE_ANTI_REBOND) return false;
    stable = lu;
    return stable;  // true seulement quand le bouton vient d'etre enfonce
}
#endif
