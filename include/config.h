#pragma once
#include "types.h"

// =============================================================================
// Stubs : 1 = fausse version, 0 = vrai materiel
// =============================================================================
#ifndef STUB_COULEUR
#define STUB_COULEUR 0 
#endif
#ifndef STUB_SUIVEUR
#define STUB_SUIVEUR 0
#endif
#ifndef STUB_COMMANDE
#define STUB_COMMANDE 0  // 1 : la recette de CHEF_DEMO arrive seule, sans manette
#endif
#ifndef STUB_SPATULE
#define STUB_SPATULE 0   // 1 : pas de moteur, attend DUREE_STUB_SPATULE
#endif
#ifndef STUB_ECRAN
#define STUB_ECRAN 0
#endif
#ifndef STUB_BOUTON
#define STUB_BOUTON 0
#endif
#ifndef STUB_DEL
#define STUB_DEL 0
#endif
#ifndef STUB_ASSIETTE
#define STUB_ASSIETTE 0  // 1 : le client prend le burger apres DUREE_STUB_ASSIETTE
#endif


// =============================================================================
// Parcours (A CONFIRMER avec le vrai parcours)
// =============================================================================
// Parcours en BOUCLE. Le ruban JAUNE est le depart ET le client : le robot y
// part, et apres le pain dessus il continue en avancant jusqu'au jaune pour
// livrer. Il y attend qu'on prenne le burger.
//
// Une station par ingredient, 2 couleurs en alternance : la couleur ne dit
// pas OU est le robot, arret_robot COMPTE les stations. L'alternance sert de
// verification (meme couleur 2 fois = station manquee).
//
//   position :  -1      0          1       2        3       4       5       6          7
//   couleur  :  JAUNE   BLEU       ROUGE   BLEU     ROUGE   BLEU    ROUGE   BLEU       ROUGE
//   station  :  depart  pain sous  viande  fromage  salade  tomate  oignon  cornichon  pain dessus
//               client
#define NB_STATIONS        8
#define POSITION_DEPART    -1  // le ruban jaune

#define COULEUR_DEPART           COULEUR_JAUNE
#define COULEUR_STATION_PAIRE    COULEUR_BLEU   // positions 0, 2, 4, 6
#define COULEUR_STATION_IMPAIRE  COULEUR_ROUGE  // positions 1, 3, 5, 7
#define COULEUR_STATION(pos)     ((pos) % 2 == 0 ? COULEUR_STATION_PAIRE : COULEUR_STATION_IMPAIRE)

#define POS_PAIN_SOUS    0
#define POS_VIANDE       1
#define POS_FROMAGE      2
#define POS_SALADE       3
#define POS_TOMATE       4
#define POS_OIGNON       5
#define POS_CORNICHON    6
#define POS_PAIN_DESSUS  7
#define POS_CLIENT       POSITION_DEPART

// =============================================================================
// Broches (A AJUSTER selon le cablage)
// =============================================================================
// LibRobus utilise deja : IR 37, Serial2 (Bluetooth), Serial3 (audio).
// Chaque responsable ajoute ICI les broches de son module (PIN_xxx).
// Capteur de couleur TCS34725 : I2C (SDA 20, SCL 21), pas de broche a choisir.
// Manette : recepteur IR de LibRobUS (broche 37), messages NEC.
#define ADRESSE_MANETTE   0x17
// Suiveur de ligne : 3 capteurs analogiques, vus de dessus robot vers l'avant.
#define PIN_LIGNE_GAUCHE  A1
#define PIN_LIGNE_CENTRE  A2
#define PIN_LIGNE_DROITE  A3
#define PIN_BOUTON        38   // A0 est pris par le capteur de l'assiette
#define BOUTON_ACTIF      HIGH
// Ecran LCD 16x4, mode 4 bits.
// Pas 50 a 53 : bus SPI des encodeurs de LibRobUS (ENCODER_Read).
#define PIN_LCD_RS        48
#define PIN_LCD_EN        49
#define PIN_LCD_D4        40
#define PIN_LCD_D5        42
#define PIN_LCD_D6        44
#define PIN_LCD_D7        46
#define LCD_COLONNES      16
#define LCD_LIGNES        4
// Spatule : moteur (pont en H, PWM + sens) et interrupteur de fin de tour.
#define PIN_SPATULE_PWM   3
#define PIN_SPATULE_DIR   2
#define BUMPER_SPATULE    LEFT   // l'interrupteur est branche sur le bumper gauche

// =============================================================================
// Reglages
// =============================================================================
#define VITESSE_BASE        0.2f
#define VITESSE_RECUL       0.15f
#ifndef DUREE_ARRET
#define DUREE_ARRET         500UL   // ms d'arret a chaque station
#endif
#define DUREE_ANTI_REBOND    30UL

// Bips (TEMPORAIRE : en attendant les DEL de Christian)
#define BIP_PRISE_FREQ       1000  // Hz, bonne station
#define BIP_PRISE_DUREE      300   // ms
#define BIP_LIVRE_FREQ       1500  // Hz, burger livre au client
#define BIP_LIVRE_DUREE      1000  // ms

// Spatule
#define VITESSE_SPATULE      180     // PWM 0 a 255
#define SENS_SPATULE         HIGH    // LOW : tourne dans l'autre sens
#define CLICS_PAR_TOUR       3       // la roue a 3 pattes : 3 clics = un tour complet
#define DUREE_RELACHE_CLIC   50UL    // ms relache avant un clic : plus court = rebond
#define DUREE_MAX_SPATULE    10000UL // ms pour un tour : au-dela, le bras est bloque
#define DUREE_MAX_RECHERCHE_SPATULE 20000UL // ms au demarrage pour trouver la position de depart
#define MARGE_GRAND_ECART    200UL   // ms : le grand ecart entre clics depasse les autres d'au moins ca
#define DUREE_APRES_SPATULE  1000UL  // ms d'attente apres le tour

// Suiveur de ligne
#define SEUIL_LIGNE          700     // milieu blanc/noir (coroplast ~25, ruban noir ~470), voir test_suiveur
#define GAIN_SUIVEUR         1.0f    // force de la correction (plus haut = tourne plus fort)
#define DUREE_LIGNE_PERDUE   2000UL  // ms sans voir la ligne : ERREUR
#define DELAI_RECHERCHE_LIGNE 500UL  // ms tout droit avant de chercher (ruban sur la ligne)
// Marche arriere en ligne droite
#define GAIN_RECUL_DROIT     0.0005f // encodeurs : garde le cap du depart
#define GAIN_RECUL_LIGNE     1.0f    // ramene vers la ligne (0 = encodeurs seulement)

// =============================================================================
// Capteur de couleur TCS34725
// =============================================================================
#define COULEUR_INTEGRATION   TCS34725_INTEGRATIONTIME_24MS  // une lecture = ~24 ms
#define COULEUR_GAIN          TCS34725_GAIN_60X

// Reference : le plancher de la piste, en valeurs brutes. FIXE : le robot peut
// demarrer n'importe ou (le capteur sur le jaune ou non).
// Mesure sur la piste (log test_boucle_bob). A remesurer si la piste ou
// l'eclairage change : test_couleur, valeurs "brut" sur le plancher.
#define REF_PLANCHER_R  3930
#define REF_PLANCHER_G  4860
#define REF_PLANCHER_B  5390

// Valeurs divisees par la reference : 1.0 = autant que le plancher.
#define RAPPORT_MIN     1.10f  // ROUGE si rouge/bleu >= 1.10, BLEU si bleu/rouge >= 1.10
#define VERT_SUR_BLEU_JAUNE  1.05f  // rouge/bleu >= RAPPORT_MIN ET vert/bleu >= 1.05 : JAUNE
                                    // (test_trois_couleurs : rouge 0.98-0.99, jaune 1.10-1.33)
#define LUMINOSITE_MIN  0.10f  // plus sombre que 10 % du plancher : ligne noire ou rien
#define LECTURES_ANTIREBOND   3     // lectures identiques de suite avant de changer de couleur

// =============================================================================
// DEL RGB
//=============================================================================
#define  PIN_DEL_ROUGE  13
#define  PIN_DEL_BLEU   33
#define  PIN_DEL_VERT   11

// =============================================================================
// Capteur IR de l'assiette (Christopher)
// =============================================================================
#define PIN_CAPTEUR_ASSIETTE  0      // ROBUS_ReadIR(0) = A0
#define SEUIL_ASSIETTE        500    // au-dessus : burger sur l'assiette
#define PERIODE_ASSIETTE      10UL   // ms entre deux lectures

// =============================================================================
// Reglages des stubs
// =============================================================================
#define STUB_DUREE_SEGMENT   1500UL
#define STUB_LARGEUR_STATION 300UL

#ifndef CHEF_DEMO
#define CHEF_DEMO            2        // stub de commande : Patrick (2 boulettes, 2 tomates)
#endif
#ifndef DELAI_COMMANDE_DEMO
#define DELAI_COMMANDE_DEMO  2000UL   // ms d'attente avant que le stub envoie la commande
#endif

#define DUREE_STUB_ASSIETTE  3000UL   // ms : le stub fait semblant que le client prend le burger
#ifndef DUREE_STUB_SPATULE
#define DUREE_STUB_SPATULE   3000UL   // ms : le stub fait semblant de ramasser
#endif

#ifndef LOG_ACTIF
#define LOG_ACTIF 1
#endif

// Logs detailles (env complet_debug) : capteurs, moteurs et decisions, 5 fois/s.
#ifndef LOG_DEBUG
#define LOG_DEBUG 0
#endif
#define PERIODE_LOG_DEBUG  200UL
#define BAUD_DEBUG         115200  // 9600 est trop lent : les logs ralentiraient le robot

#if LOG_ACTIF

#define LOG(x) Serial.println(x)

#define LOG_VAL(nom, val)    \
    do {                     \
        Serial.print(nom);   \
        Serial.print(" = "); \
        Serial.println(val); \
    } while (0)
#else
#define LOG(x) \
    do {       \
    } while (0)
#define LOG_VAL(nom, val) \
    do {                  \
    } while (0)
#endif
