// test_arret.cpp - Programme de test du module arret_robot
// N'utilise que l'interface publique (arret_robot.h), sans capteur ni moteur.
//
// 1. Rejoue la recette de Patrick (2 boulettes, 2 tomates) : le robot passe
//    par chaque station, en avancant ou en reculant, et compte sa position.
// 2. Simule une station manquee : la position doit etre corrigee.
// 3. Simule un arret un peu apres le ruban, puis une marche arriere : le robot
//    repasse sur le meme ruban, qui ne doit pas compter.
// 4. Part du JAUNE, fait la boucle jusqu'au JAUNE pour livrer, puis repart.

#include <LibRobus.h>
#include "arret_robot.h"


// Recette de Patrick, ordre de prise (du bas vers le haut)
static const Ingredient RECETTE[] = {ING_PAIN_SOUS, ING_TOMATE, ING_VIANDE, ING_TOMATE,
                                     ING_VIANDE,    ING_FROMAGE, ING_PAIN_DESSUS};
static const uint8_t NB = sizeof(RECETTE) / sizeof(RECETTE[0]);

// Le robot quitte sa station (ligne) puis voit la couleur de la station suivante.
static bool passer_une_station(Sens sens) {
    int8_t suivante = arret_position() + (sens == SENS_AVANT ? 1 : -1);
    Couleur c = (suivante >= NB_STATIONS) ? COULEUR_DEPART : COULEUR_STATION(suivante);  // la boucle
    arret_nouvelle_station(COULEUR_AUCUNE, sens);
    return arret_nouvelle_station(c, sens);
}

// Roule station par station tant que arret_decider() dit d'avancer ou de reculer.
static ActionStation rouler(Ingredient ing) {
    ActionStation a = arret_decider(ing);
    while (a == ACTION_AVANCER || a == ACTION_RECULER) {
        passer_une_station(a == ACTION_AVANCER ? SENS_AVANT : SENS_ARRIERE);
        a = arret_decider(ing);
    }
    return a;
}

static void tester_recette() {
    LOG("== Recette de Patrick ==");
    arret_init();
    for (uint8_t i = 0; i <= NB; i++) {
        Ingredient ing = (i < NB) ? RECETTE[i] : ING_AUCUN;
        LOG_VAL("depuis la position", arret_position());
        LOG_VAL("  decision", arret_nom_action(arret_decider(ing)));
        ActionStation a = rouler(ing);
        LOG_VAL("  arrive a", arret_position());
        LOG_VAL("  action", arret_nom_action(a));
    }
    // Attendu : positions 0, 4, 1, 4, 1, 2, 7 (PRENDRE), puis -1 (LIVRER au jaune, en avancant)
}

static void tester_station_manquee() {
    LOG("== Station manquee ==");
    arret_init();
    passer_une_station(SENS_AVANT);  // position 0
    // Le capteur rate la station 1 et voit la 2 (meme couleur que la 0) :
    arret_nouvelle_station(COULEUR_AUCUNE, SENS_AVANT);
    arret_nouvelle_station(COULEUR_STATION(2), SENS_AVANT);
    LOG_VAL("position (attendu 2)", arret_position());
}

static void reculer_depuis_4(const Couleur* lu, uint8_t nb, const char* cas) {
    arret_init();
    for (uint8_t i = 0; i < 5; i++) passer_une_station(SENS_AVANT);
    for (uint8_t i = 0; i < nb; i++) arret_nouvelle_station(lu[i], SENS_ARRIERE);
    LOG_VAL(cas, arret_position());
}

static void tester_depassement() {
    LOG("== Arret sur ou apres le ruban, puis recul ==");
    const Couleur C4 = COULEUR_STATION(4);
    const Couleur C3 = COULEUR_STATION(3);
    const Couleur apres[] = {C4, COULEUR_AUCUNE, C4, COULEUR_AUCUNE, C3};
    reculer_depuis_4(apres, 5, "apres le ruban (attendu 3)");
    const Couleur dessus[] = {C4, COULEUR_AUCUNE, C3};
    reculer_depuis_4(dessus, 3, "sur le ruban (attendu 3)");
}

static void tester_jaune() {
    LOG("== Depart et retour au jaune ==");
    arret_init();
    arret_nouvelle_station(COULEUR_AUCUNE, SENS_AVANT);  // anti-rebond du capteur au demarrage
    arret_nouvelle_station(COULEUR_DEPART, SENS_AVANT);  // passe sur le jaune : ne compte pas
    LOG_VAL("sur le jaune (attendu -1)", arret_position());
    passer_une_station(SENS_AVANT);
    LOG_VAL("pain sous (attendu 0)", arret_position());
    rouler(ING_TOMATE);
    LOG_VAL("  livrer", arret_nom_action(rouler(ING_AUCUN)));
    LOG_VAL("  au jaune (attendu -1)", arret_position());
    arret_nouvelle_station(COULEUR_DEPART, SENS_AVANT);  // repart, toujours sur le jaune
    passer_une_station(SENS_AVANT);
    LOG_VAL("2e commande, pain sous (attendu 0)", arret_position());
}

void setup() {
    BoardInit();
}

void loop() {
    tester_recette();
    tester_station_manquee();
    tester_depassement();
    tester_jaune();
    LOG("-----");
    delay(10000);
}
