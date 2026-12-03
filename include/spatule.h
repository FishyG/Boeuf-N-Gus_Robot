#pragma once
#include "config.h"
#include "types.h"
#include <LibRobus.h>
#include "recettes.h"

#define SPATULA_PWM 3
#define SPATULA_DIR 2

// Une mesure du capteur, pour le diagnostic (test_couleur).
void spatule_init();

// Ramasse les ingredients avec la spatule
void spatule_yoink();
