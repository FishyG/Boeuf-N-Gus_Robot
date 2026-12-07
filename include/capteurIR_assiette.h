// Capteur_IR_Robot.h - Christopher Plantevin

// les includes (headers et librairies)

#pragma once

#include <types.h>

// Variables globales

extern int valeur; // valeur du capteur IR // pour les tests seulement

// (Définir) Les Fonctions

void ASSiette_init();
bool verif_ASSiette(); // verifie le capteur pour le burger
void reset_assiette(); // reinitialise le capteur IR du robot
bool fausse_assette(); // fausse fonction pour simuler le fonctionnement du capteur
void faux_reset_assiette();
