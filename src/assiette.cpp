// assiette.cpp - Capteur IR de l'assiette (Christopher Plantevin)
#include "assiette.h"
#include <LibRobus.h>
#include "config.h"

#if STUB_ASSIETTE
// Le client prend le burger DUREE_STUB_ASSIETTE ms apres assiette_reset().
static unsigned long t_reset = 0;
static bool pris = false;

void assiette_init() { assiette_reset(); }

void assiette_reset() {
    t_reset = millis();
    pris = false;
}

bool assiette_burger_pris() {
    if (pris || millis() - t_reset < DUREE_STUB_ASSIETTE) return false;
    pris = true;
    LOG("[stub] assiette : burger pris");
    return true;
}

uint16_t assiette_valeur() { return 0; }

#else

static uint16_t valeur = 0;
static unsigned long t_lecture = 0;
static bool burger_vu = false;  // le burger a ete vu sur l'assiette

static void lire() {
    if (millis() - t_lecture < PERIODE_ASSIETTE) return;
    t_lecture = millis();
    valeur = ROBUS_ReadIR(PIN_CAPTEUR_ASSIETTE);
}

void assiette_init() {
    valeur = 0;
    t_lecture = 0;
    burger_vu = false;
}

void assiette_reset() {
    burger_vu = false;
}

bool assiette_burger_pris() {
    lire();
    bool present = valeur > SEUIL_ASSIETTE;
    if (present && !burger_vu) {
        burger_vu = true;
        LOG("Assiette : burger present");
    } else if (!present && burger_vu) {
        burger_vu = false;
        LOG("Assiette : burger pris par le client");
        return true;
    }
    return false;
}

uint16_t assiette_valeur() {
    return valeur;
}
#endif
