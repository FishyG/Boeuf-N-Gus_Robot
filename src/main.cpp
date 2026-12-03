#include <LibRobus.h>

#include "etats.h"

#define PWM_XD 3
#define DIR_XD 2

void setup() {
    BoardInit();
    etats_init();
}

void loop() {
    while (1)
    {
        spatule_yoink();
        delay(2000);
    }
    
    etats_executer();
}
