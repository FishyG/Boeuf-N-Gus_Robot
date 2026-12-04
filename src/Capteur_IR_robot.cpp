// Commandes_Robot.cpp - Christopher Plantevin

// les includes (headers et librairies)

#include "Capteur_IR_Robot.h"
#include <Arduino.h>
#include "LibRobus.h"

// Variables internes

bool Robot_Avec_Burger; // vrai si le robot a un burger
bool CommandePrise; // vrai si le robot a un burger

static const uint8_t Pin_Capteur = PIN_OUTPUT_CAPTEUR; // Pin du capteur IR

// Fonctions

    // Section | Commandes du capteur

    void CapteurIR_init(){
        Robot_Avec_Burger = true;
        CommandePrise = false;
    }

    uint16_t Lecture_Capteur_IR(uint8_t pin){
        delay(10);
        return ROBUS_ReadIR(pin);
    }

// Section | Verification du capteur IR du robot pour le burger

    void VerifCapteurIR(){

        if ((Lecture_Capteur_IR(Pin_Capteur) > SEUIL_CAPTEUR_IR) && !Robot_Avec_Burger) {
            Robot_Avec_Burger = true;

            Serial.println("Détection Burger !");
            Serial.println(Lecture_Capteur_IR(Pin_Capteur));
            Serial.println(Robot_Avec_Burger);
        
        } else if (Lecture_Capteur_IR(Pin_Capteur) < SEUIL_CAPTEUR_IR && Robot_Avec_Burger) {
            Robot_Avec_Burger = false;
            CommandePrise = true;

            Serial.println("Commande Recue - Burger Ramasse par le Client !");
            Serial.println(Lecture_Capteur_IR(Pin_Capteur));
            Serial.println(Robot_Avec_Burger);
        }
    }
