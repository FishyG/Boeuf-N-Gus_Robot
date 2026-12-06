// test_suiveur.cpp - Test du suiveur de ligne seul (sans couleurs ni stations)
//   bumper AVANT   : suivre la ligne en avant
//   bumper ARRIERE : suivre la ligne en marche arriere
//   bumper GAUCHE  : arreter
//   bumper DROIT   : recommencer la calibration
//
// Calibration de SEUIL_LIGNE (a refaire si la surface ou la hauteur change) :
// robot arrete et pose au sol, au moins un capteur sur la ligne (le glisser
// d'un cote a l'autre, c'est encore mieux). Le programme garde le min (blanc)
// et le max (noir) de chaque capteur et affiche le seuil conseille : le milieu
// entre le blanc et le noir. Le copier dans SEUIL_LIGNE (config.h).
// Ne pas soulever le robot pendant la calibration.

#include <LibRobus.h>

#include "config.h"
#include "suiveur_ligne.h"

static bool en_route = false;
static Sens sens = SENS_AVANT;

static const uint8_t PINS[3] = {PIN_LIGNE_GAUCHE, PIN_LIGNE_CENTRE, PIN_LIGNE_DROITE};
static int mini[3], maxi[3];

static void calibration_reset() {
    for (uint8_t i = 0; i < 3; i++) {
        mini[i] = 1023;
        maxi[i] = 0;
    }
}

static void lire_bumpers() {
    if (ROBUS_IsBumper(FRONT)) {
        sens = SENS_AVANT;
        en_route = true;
        LOG("AVANT");
    }
    if (ROBUS_IsBumper(REAR)) {
        sens = SENS_ARRIERE;
        en_route = true;
        LOG("ARRIERE");
    }
    if (ROBUS_IsBumper(LEFT)) {
        en_route = false;
        suiveur_arreter();
        LOG("ARRET");
    }
    if (ROBUS_IsBumper(RIGHT)) {
        calibration_reset();
        LOG("Calibration recommencee");
    }
}

static void afficher_capteurs() {
    int val[3];
    for (uint8_t i = 0; i < 3; i++) {
        val[i] = analogRead(PINS[i]);
        mini[i] = min(mini[i], val[i]);
        maxi[i] = max(maxi[i], val[i]);
    }

    static unsigned long t = 0;
    if (millis() - t < 250) return;
    t = millis();
    int blanc = min(min(mini[0], mini[1]), mini[2]);
    int noir = max(max(maxi[0], maxi[1]), maxi[2]);
    for (uint8_t i = 0; i < 3; i++) {
        Serial.print(i == 0 ? "G " : i == 1 ? "  C " : "  D ");
        Serial.print(val[i]);
        Serial.print(" [");
        Serial.print(mini[i]);
        Serial.print("-");
        Serial.print(maxi[i]);
        Serial.print("]");
    }
    Serial.print("  seuil conseille ");
    Serial.print((blanc + noir) / 2);
    Serial.print(" (actuel ");
    Serial.print(SEUIL_LIGNE);
    Serial.println(")");
}

void setup() {
    BoardInit();
    suiveur_init();
    calibration_reset();
    LOG("test_suiveur : bumper AVANT / ARRIERE pour partir, GAUCHE pour arreter");
}

void loop() {
    lire_bumpers();
    afficher_capteurs();
    if (!en_route) return;
    suiveur_suivre(sens, sens == SENS_AVANT ? VITESSE_BASE : VITESSE_RECUL);
    if (suiveur_ligne_perdue()) {
        en_route = false;
        suiveur_arreter();
        LOG("Ligne perdue : arret");
    }
    delay(20);  // permis : programme de test (le temps d'une lecture de couleur)
}
