// CapteurIR_Assiette_Robot.cpp - Christopher Plantevin

// les includes (headers et librairies)

#include "capteurIR_assiette.h"
#include <LibRobus.h>
#include "config.h"

// Variables internes

    bool Detection_Burger; // vrai si le burger est detecte
    bool Pris; // si le burger a été pris par le client (true) ou par le robot (false)
    bool Reset; // pour reinitialiser le capteur IR du robot
    int delai; // delai pour le capteur 
    int temps; // temps pris par captage
    int valeur; // valeur du capteur IR

    static const uint8_t Pin_Capteur = PIN_INPUT_CAPTEUR; // Pin du capteur IR

// Fonctions

    // Section | Commandes du capteur

    void ASSiette_init(){
        Detection_Burger = false;
        Reset = false;
        Pris = false;
        delai = 0;
        temps = millis();
    }

    void reset_assiette(){
        if (!Reset){
            Detection_Burger = false;
            Pris = false;
            delai = 0;
            temps = millis();
            Reset = true;
        }
    }

    uint16_t Lecture_Capteur_IR(uint8_t pin){

        if (delai == 10){ // delai pour stabiliser la lecture du capteur
            temps = millis();
            delai = 0;
            valeur = ROBUS_ReadIR(pin); // lecture du capteur IR
            return ROBUS_ReadIR(pin);
        } else {
            if (millis() - temps != 10){
                delai = delai + 1;
            }
        }
    }

// Section | Verification du capteur IR du robot pour le burger

    bool verif_ASSiette(){
        
        if (((Lecture_Capteur_IR(Pin_Capteur) > SEUIL_CAPTEUR_IR) && (SEUIL_CAPTEUR_IR > 50)) && !Detection_Burger && !Pris) {
            Detection_Burger = true;

            LOG("Burger Pris par le Robot !");
            LOG("Temps : ");
            LOG(millis());
            
            return false;
        
        } else if (Lecture_Capteur_IR(Pin_Capteur) < SEUIL_CAPTEUR_IR && Detection_Burger && !Pris) {
            Pris = true;
            Reset = false;

            LOG("Commande Recue - Burger Ramasse par le Client !");
            LOG("Temps : ");
            LOG(millis());

            return true;
        }
        return false;
    }

    bool fausse_assiette(){
        if (delai < 7000 && delai > 4000 ){
            delai = delai + 1;
            return true;
        } else if (delai < 4000){
            delai = delai + 1;
            return false;
        }
    }

    void faux_reset_assiette(){
        delai = 0;
    }
