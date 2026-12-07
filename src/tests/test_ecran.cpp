// test_ecran.cpp - Test de l'ecran LCD seul
//   Au demarrage, 3 s : "Ligne 1" a "Ligne 4". Rien : contraste ou RS/EN.
//   Lettres melangees : un fil D4 a D7.
//   Ensuite, les yeux clignent toutes les 3 s.
//   Tenir le bumper AVANT : yeux fermes.

#include <LibRobus.h>
#include <LiquidCrystal.h>
#include "config.h"
#include "ecran.h"

static void afficher_lignes() {
    LiquidCrystal lcd(PIN_LCD_RS, PIN_LCD_EN, PIN_LCD_D4, PIN_LCD_D5, PIN_LCD_D6, PIN_LCD_D7);
    lcd.begin(LCD_COLONNES, LCD_LIGNES);
    for (uint8_t ligne = 0; ligne < LCD_LIGNES; ligne++) {
        lcd.setCursor(0, ligne);
        lcd.print("Ligne ");
        lcd.print(ligne + 1);
    }
}

void setup() {
    BoardInit();
    LOG("test_ecran : Ligne 1 a 4 pendant 3 s");
    afficher_lignes();
    delay(3000);
    ecran_init();
    LOG("Les yeux. Tenir AVANT : yeux fermes");
}

void loop() {
    static bool avant_dort = false;
    bool dort = ROBUS_IsBumper(FRONT);

    if (dort) {
        ecran_dormir();
    } else {
        ecran_animer();
    }
    if (dort != avant_dort) {
        LOG(dort ? "Yeux fermes" : "Yeux ouverts");
        avant_dort = dort;
    }
}
