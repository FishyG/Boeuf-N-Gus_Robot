// test_ecran.cpp - Test complet de l'ecran LCD 16x4
//   1. Lignes  (4 s) : "Ligne 1" a "Ligne 4" + numero de colonne. Rien : contraste
//                       ou RS/EN. Lettres melangees : un fil D4 a D7.
//   2. Regle   (4 s) : 0123456789ABCDEF sur les 4 lignes. Un trou : colonne morte.
//   3. Plein   (4 s) : tous les pixels allumes. Pale ou noir : ajuster le contraste.
//   4. Yeux           : yeux ouverts, ils clignent seulement sur commande.
//   Clic AVANT   : un clignement (ecran_dormir puis ecran_animer les rouvre).
//                  Pendant les phases 1 a 3 : saute directement aux yeux.
//   Clic ARRIERE : imprime l'etat (phase, broches, temps) + scan I2C.
//   L'ecran en mode parallele (4 bits) n'a PAS d'adresse : seul un module I2C
//   soude derriere l'ecran (0x27 ou 0x3F) en a une.

#include <LibRobus.h>
#include "ecran.h"
#include <Wire.h>

#define DUREE_PHASE       4000UL
#define DUREE_CLIGNEMENT  250UL

enum Phase { PHASE_LIGNES, PHASE_REGLE, PHASE_PLEIN, PHASE_YEUX };

static LiquidCrystal lcd(PIN_LCD_RS, PIN_LCD_EN, PIN_LCD_D4, PIN_LCD_D5, PIN_LCD_D6, PIN_LCD_D7);
static Phase phase = PHASE_LIGNES;
static unsigned long t_phase = 0;

static void dessiner_lignes() {
    lcd.clear();
    for (uint8_t ligne = 0; ligne < LCD_LIGNES; ligne++) {
        lcd.setCursor(0, ligne);
        lcd.print("Ligne ");
        lcd.print(ligne + 1);
        lcd.setCursor(LCD_COLONNES - 3, ligne);
        lcd.print("c16");
    }
    LOG("1. Lignes : Ligne 1 a 4, 'c16' colle a droite");
}

static void dessiner_regle() {
    for (uint8_t ligne = 0; ligne < LCD_LIGNES; ligne++) {
        lcd.setCursor(0, ligne);
        lcd.print("0123456789ABCDEF");
    }
    LOG("2. Regle : 0 a F sur chaque ligne, aucun trou");
}

static void dessiner_plein() {
    for (uint8_t ligne = 0; ligne < LCD_LIGNES; ligne++) {
        lcd.setCursor(0, ligne);
        for (uint8_t col = 0; col < LCD_COLONNES; col++) lcd.write((uint8_t)0xFF);
    }
    LOG("3. Plein : tous les blocs noirs, contraste uniforme");
}

static void commencer(Phase p) {
    phase = p;
    t_phase = millis();
    if (p == PHASE_LIGNES) dessiner_lignes();
    else if (p == PHASE_REGLE) dessiner_regle();
    else if (p == PHASE_PLEIN) dessiner_plein();
    else {
        lcd.clear();
        ecran_init();
        LOG("4. Yeux : clic AVANT pour cligner");
    }
}

static void scanner_i2c() {
    uint8_t trouves = 0;
    Wire.begin();
    LOG("Scan I2C...");
    for (uint8_t adr = 1; adr < 127; adr++) {
        Wire.beginTransmission(adr);
        if (Wire.endTransmission() != 0) continue;
        trouves++;
        Serial.print("  0x");
        if (adr < 16) Serial.print('0');
        Serial.print(adr, HEX);
        if (adr == 0x27 || adr == 0x3F) Serial.println("  <- module I2C d'ecran LCD");
        else if (adr == 0x29) Serial.println("  <- capteur de couleur TCS34725");
        else if (adr == 0x40) Serial.println("  <- INA219 (courant/batterie de la carte), pas l'ecran");
        else Serial.println();
    }
    if (trouves == 0) LOG("  Aucun appareil I2C");
    LOG("Ecran en parallele (RS 48, EN 49, D4-D7 40/42/44/46) : pas d'adresse");
}

// Vrai une seule fois par appui.
static bool appui(uint8_t bumper, bool& avant) {
    bool maintenant = ROBUS_IsBumper(bumper);
    bool front = maintenant && !avant;
    avant = maintenant;
    return front;
}

static const char* const NOM_PHASE[] = {"Lignes", "Regle", "Plein", "Yeux"};

static void imprimer_etat() {
    LOG("---------- ARRIERE : etat ----------");
    LOG_VAL("Phase", NOM_PHASE[phase]);
    LOG_VAL("Temps (ms)", millis());
    LOG_VAL("Ecran colonnes", LCD_COLONNES);
    LOG_VAL("Ecran lignes", LCD_LIGNES);
    LOG_VAL("PIN_LCD_RS", PIN_LCD_RS);
    LOG_VAL("PIN_LCD_EN", PIN_LCD_EN);
    LOG_VAL("PIN_LCD_D4", PIN_LCD_D4);
    LOG_VAL("PIN_LCD_D5", PIN_LCD_D5);
    LOG_VAL("PIN_LCD_D6", PIN_LCD_D6);
    LOG_VAL("PIN_LCD_D7", PIN_LCD_D7);
    scanner_i2c();
}

// Yeux fermes DUREE_CLIGNEMENT ms, puis ecran_animer() les rouvre.
static void gerer_yeux(bool cligner) {
    static bool ferme = false;
    static unsigned long t_ferme = 0;
    static uint16_t nb_clignements = 0;

    if (cligner && !ferme) {
        ecran_dormir();
        ferme = true;
        t_ferme = millis();
        nb_clignements++;
        LOG_VAL("Clignement", nb_clignements);
    }
    if (ferme && millis() - t_ferme >= DUREE_CLIGNEMENT) {
        ecran_animer();
        ferme = false;
    }
}

void setup() {
    BoardInit();
    LOG("test_ecran : clic AVANT = cligner, clic ARRIERE = imprimer l'etat");
    scanner_i2c();
    lcd.begin(LCD_COLONNES, LCD_LIGNES);
    commencer(PHASE_LIGNES);
}

void loop() {
    static bool avant_front = false;
    static bool avant_rear = false;
    bool cligner = appui(FRONT, avant_front);

    if (appui(REAR, avant_rear)) imprimer_etat();

    if (phase == PHASE_YEUX) {
        gerer_yeux(cligner);
        return;
    }
    if (cligner) {
        LOG("AVANT : on saute aux yeux");
        commencer(PHASE_YEUX);
        return;
    }
    if (millis() - t_phase >= DUREE_PHASE) commencer((Phase)(phase + 1));
}
