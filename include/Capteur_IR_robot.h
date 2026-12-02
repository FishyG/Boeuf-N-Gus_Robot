// Capteur_IR_Robot.h - Christopher Plantevin

// les includes (headers et librairies)

#pragma once

// Configurations Primaire (NE PAS MODIFIER) 

#define SEUIL_CAPTEUR_IR 500

#define PIN_INPUT_CAPTEUR A7

// Variables globale

extern bool Detection_IR; // vrai si un obstacle est détecté sinon faux

// (Définir) Les Fonctions

void Initialisation_Capteur_IR();
int Lecture_Capteur_IR();
void Verif_Capteur_IR(); // verifie si une commande (primaire) est appelee