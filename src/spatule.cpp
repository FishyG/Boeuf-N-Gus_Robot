#include "spatule.h"


void spatule_init() {
    pinMode(SPATULA_PWM, OUTPUT);
    pinMode(SPATULA_DIR, OUTPUT);
    analogWrite(SPATULA_PWM, LOW);
    analogWrite(SPATULA_DIR, LOW);
}

void spatule_yoink(){
    digitalWrite(SPATULA_DIR, HIGH); // We be going forward, ye dawg

    analogWrite(SPATULA_PWM, 150);
    delay(200);

    // En gros tu run la reguine tant que ta pas clique le bouton
    while (!ROBUS_IsBumper(LEFT))
    {
        analogWrite(SPATULA_PWM, 150);
    }
    analogWrite(SPATULA_PWM, 0);
    delay(1000);
}