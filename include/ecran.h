#pragma once
#include "config.h"
#if !STUB_ECRAN
#include <LiquidCrystal.h>
#endif

// Ecran LCD 16x4 : les yeux du robot. Non bloquant.

void ecran_init();

// A appeler a chaque tour : les yeux clignent tout seuls.
void ecran_animer();

// Yeux fermes (pause). Le prochain ecran_animer() les rouvre.
void ecran_dormir();
