#include "ecran.h"

#include <Arduino.h>

#if STUB_ECRAN
void ecran_init() {}
void ecran_animer() {}
void ecran_dormir() {}

#else
#include <LiquidCrystal.h>

static LiquidCrystal lcd(PIN_LCD_RS, PIN_LCD_EN, PIN_LCD_D4, PIN_LCD_D5, PIN_LCD_D6, PIN_LCD_D7);

// Une ligne = 16 caracteres : chaque image efface la precedente, sans clear().
static const char* const OUVERT[LCD_LIGNES] = {
    "    .------.    ",
    "   !   &&   !   ",
    "   !   &&   !   ",
    "    '------'    ",
};
static const char* const MI_OUVERT[LCD_LIGNES] = {
    "     .---.      ",
    "    !  && !     ",
    "    !  && !     ",
    "     '---'      ",
};
static const char* const FERME[LCD_LIGNES] = {
    "       ||       ",
    "       ||       ",
    "       ||       ",
    "       ||       ",
};

// Un clignement : chaque image reste affichee "duree" ms, puis la suivante.
struct Image {
    const char* const* dessin;
    unsigned long duree;
};
static const Image CLIGNEMENT[] = {{OUVERT, 3000}, {MI_OUVERT, 200}, {FERME, 500}, {MI_OUVERT, 200}};
static const uint8_t NB_IMAGES = sizeof(CLIGNEMENT) / sizeof(CLIGNEMENT[0]);

static uint8_t image = 0;
static unsigned long t_image = 0;
static bool dort = false;

static void dessiner(const char* const* dessin) {
    for (uint8_t ligne = 0; ligne < LCD_LIGNES; ligne++) {
        lcd.setCursor(0, ligne);
        lcd.print(dessin[ligne]);
    }
}

static void ouvrir() {
    dort = false;
    image = 0;
    t_image = millis();
    dessiner(OUVERT);
}

void ecran_init() {
    lcd.begin(LCD_COLONNES, LCD_LIGNES);
    ouvrir();
}

void ecran_animer() {
    if (dort) {
        ouvrir();
        return;
    }
    if (millis() - t_image < CLIGNEMENT[image].duree) return;
    image = (image + 1) % NB_IMAGES;
    t_image = millis();
    dessiner(CLIGNEMENT[image].dessin);
}

void ecran_dormir() {
    if (dort) return;
    dort = true;
    dessiner(FERME);
}
#endif
