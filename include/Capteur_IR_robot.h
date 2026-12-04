// Capteur_IR_Robot.h - Christopher Plantevin

// les includes (headers et librairies)

#pragma once

// Configurations pour le capteur

#define SEUIL_CAPTEUR_IR 500

#define PIN_OUTPUT_CAPTEUR 3

// Variables globale

extern bool CommandePrise; // vrai si le robot a un burger

// (Définir) Les Fonctions

void CapteurIR_init();
void VerifCapteurIR(); // verifie le capteur pour le burger