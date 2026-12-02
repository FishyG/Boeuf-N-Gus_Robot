// Commandes_Robot.cpp - Christopher Plantevin

// les includes (headers et librairies)

#include "Capteur_IR_Robot.h"
#include <Arduino.h>
#include "LibRobus.h"

// Variables internes

bool Detection_IR; // vrai si un obstacle est détecté sinon faux

// Fonctions

    // Section | Commandes du capteur

    void Initialisation_Capteur_IR(){
        Detection_IR = false;
        
        pinMode(PIN_INPUT_CAPTEUR, INPUT);

    }

    int Lecture_Capteur_IR(){
        delay(10);
        return analogRead(PIN_INPUT_CAPTEUR);
    }


// Section | Verification du capteur IR du robot

    void Verif_Capteur_IR(){

        if ((Lecture_Capteur_IR() > SEUIL_CAPTEUR_IR) && !Detection_IR) {
            Detection_IR = true;

            Serial.println("Détection !");
            Serial.println(Lecture_Capteur_IR());
            Serial.println(Detection_IR);

        } else if (Lecture_Capteur_IR() < SEUIL_CAPTEUR_IR - 200) {
            Detection_IR = false;
        }
    }
