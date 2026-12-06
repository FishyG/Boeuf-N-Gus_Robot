#pragma once
#include "types.h"

// Recettes des chefs, ecrites du HAUT vers le BAS du burger, comme on les lit.
// ING_AUCUN complete les recettes plus courtes.
// commande_recette() les retourne : on prend le pain du dessous en premier.
// Le numero du chef (carte RFID) est la ligne + 1 : 1 = Bob ... 6 = Plankton.
// Inclus seulement par commande.cpp.

static const char* const NOMS_CHEFS[] = {"Bob", "Patrick", "Carlos", "Crab", "Sandy", "Plankton"};

static const Ingredient RECETTES[][MAX_INGREDIENTS] = {
    // 1. Bob
    {ING_PAIN_DESSUS, ING_FROMAGE, ING_VIANDE, ING_TOMATE, ING_OIGNON, ING_CORNICHON, ING_SALADE, ING_PAIN_SOUS},
    // 2. Patrick
    {ING_PAIN_DESSUS, ING_FROMAGE, ING_VIANDE, ING_TOMATE, ING_VIANDE, ING_TOMATE, ING_PAIN_SOUS, ING_AUCUN},
    // 3. Carlos
    {ING_PAIN_DESSUS, ING_FROMAGE, ING_OIGNON, ING_TOMATE, ING_TOMATE, ING_OIGNON, ING_SALADE, ING_PAIN_SOUS},
    // 4. Crab
    {ING_PAIN_DESSUS, ING_VIANDE, ING_OIGNON, ING_SALADE, ING_TOMATE, ING_CORNICHON, ING_SALADE, ING_PAIN_SOUS},
    // 5. Sandy
    {ING_PAIN_DESSUS, ING_FROMAGE, ING_VIANDE, ING_FROMAGE, ING_VIANDE, ING_FROMAGE, ING_VIANDE, ING_PAIN_SOUS},
    // 6. Plankton
    {ING_PAIN_DESSUS, ING_CORNICHON, ING_VIANDE, ING_SALADE, ING_CORNICHON, ING_TOMATE, ING_CORNICHON, ING_PAIN_SOUS},
};

static const int NB_CHEFS = sizeof(RECETTES) / sizeof(RECETTES[0]);
