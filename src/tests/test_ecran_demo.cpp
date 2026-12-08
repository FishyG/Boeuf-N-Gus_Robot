// test_ecran_demo.cpp - Demo automatique de l'ecran, sans bumper
//   1. Plein  (3 s)   : tous les pixels allumes.
//   2. Lignes (3 s)   : "Ligne 1" a "Ligne 4".
//   3. Yeux   (4,5 s) : ecran_animer(), un clignement complet.
//   4. Bip    (2 s)   : un seul bip (BIP_PRISE_FREQ, BIP_PRISE_DUREE).
//   Puis recommence.

#include <LibRobus.h>
#include "ecran.h"

enum Etape { ETAPE_PLEIN, ETAPE_LIGNES, ETAPE_YEUX, ETAPE_BIP, NB_ETAPES };

static const unsigned long DUREE_ETAPE[NB_ETAPES] = {3000, 3000, 4500, 2000};

static LiquidCrystal lcd(PIN_LCD_RS, PIN_LCD_EN, PIN_LCD_D4, PIN_LCD_D5, PIN_LCD_D6, PIN_LCD_D7);
static Etape etape = ETAPE_PLEIN;
static unsigned long t_etape = 0;

static void dessiner_plein() {
    for (uint8_t ligne = 0; ligne < LCD_LIGNES; ligne++) {
        lcd.setCursor(0, ligne);
        for (uint8_t col = 0; col < LCD_COLONNES; col++) lcd.write((uint8_t)0xFF);
    }
}

static void dessiner_lignes() {
    lcd.clear();
    for (uint8_t ligne = 0; ligne < LCD_LIGNES; ligne++) {
        lcd.setCursor(0, ligne);
        lcd.print("Ligne ");
        lcd.print(ligne + 1);
    }
}

static void commencer(Etape e) {
    etape = e;
    t_etape = millis();
    switch (e) {
        case ETAPE_PLEIN:
            dessiner_plein();
            LOG("1. Plein");
            break;
        case ETAPE_LIGNES:
            dessiner_lignes();
            LOG("2. Lignes");
            break;
        case ETAPE_YEUX:
            lcd.clear();
            ecran_init();
            LOG("3. Yeux : un clignement");
            break;
        default:
            AX_BuzzerON(BIP_PRISE_FREQ, BIP_PRISE_DUREE);
            LOG("4. Bip");
            break;
    }
}

void setup() {
    BoardInit();
    LOG("test_ecran_demo : plein, lignes, yeux, bip, en boucle");
    lcd.begin(LCD_COLONNES, LCD_LIGNES);
    commencer(ETAPE_PLEIN);
}

void loop() {
    if (etape == ETAPE_YEUX) ecran_animer();
    if (millis() - t_etape < DUREE_ETAPE[etape]) return;
    commencer((Etape)((etape + 1) % NB_ETAPES));
}
