#pragma once
#include "config.h"

// Bouton poussoir marche / pause. Non bloquant, avec anti-rebond.

void bouton_init();

// true une seule fois par appui (au moment ou on appuie).
bool bouton_appuye();
