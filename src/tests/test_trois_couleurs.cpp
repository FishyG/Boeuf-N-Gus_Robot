// test_trois_couleurs.cpp - Le robot roule et reconnait ROUGE, BLEU et JAUNE
//   Bumper AVANT   : demarrer / arreter (suit la ligne, lentement).
//   Bumper ARRIERE : arreter.
// A la fin de chaque ruban, une ligne resume ce qui a ete lu :
//   Ruban JAUNE  12 lectures | rouge/bleu 1.15 a 1.19 | vert/bleu 1.09 a 1.13 | brut 3904 3767 2795
// "brut" = moyenne des valeurs brutes : sur le plancher, c'est REF_PLANCHER.
// But : le vert/bleu du JAUNE reste au-dessus de VERT_SUR_BLEU_JAUNE (config.h)
// et celui du ROUGE en dessous, partout sur la piste.

#include <LibRobus.h>
#include "couleur.h"
#include "suiveur_ligne.h"

static const float VITESSE_TEST = 0.15f;

enum Lue : uint8_t { LUE_AUCUNE, LUE_ROUGE, LUE_BLEU, LUE_JAUNE };
static const char* const NOMS[] = {"AUCUNE", "ROUGE", "BLEU", "JAUNE"};

// Regle proposee : le jaune a beaucoup de rouge (comme le ROUGE), mais
// aussi beaucoup de vert.
static Lue classer(const MesureCouleur& m) {
    if (max(m.rouge, max(m.vert, m.bleu)) < LUMINOSITE_MIN) return LUE_AUCUNE;
    if (m.rouge >= RAPPORT_MIN * m.bleu) {
        return (m.vert >= VERT_SUR_BLEU_JAUNE * m.bleu) ? LUE_JAUNE : LUE_ROUGE;
    }
    if (m.bleu >= RAPPORT_MIN * m.rouge) return LUE_BLEU;
    return LUE_AUCUNE;
}

// Resume du ruban en cours.
static Lue ruban = LUE_AUCUNE;
static uint16_t nb = 0;
static float rb_min, rb_max, vb_min, vb_max;
static float somme_r, somme_g, somme_b;

static void commencer(Lue c, float rb, float vb) {
    ruban = c;
    nb = 0;
    rb_min = rb_max = rb;
    vb_min = vb_max = vb;
    somme_r = somme_g = somme_b = 0;
}

static void ajouter(const MesureCouleur& m, float rb, float vb) {
    if (nb == 0) {  // 1re lecture du ruban
        rb_min = rb_max = rb;
        vb_min = vb_max = vb;
    }
    nb++;
    somme_r += m.r;
    somme_g += m.g;
    somme_b += m.b;
    rb_min = min(rb_min, rb);
    rb_max = max(rb_max, rb);
    vb_min = min(vb_min, vb);
    vb_max = max(vb_max, vb);
}

static void afficher() {
    if (nb == 0) return;
    Serial.print(ruban == LUE_AUCUNE ? "Plancher " : "Ruban ");
    Serial.print(NOMS[ruban]);
    Serial.print("  ");
    Serial.print(nb);
    Serial.print(" lectures | rouge/bleu ");
    Serial.print(rb_min);
    Serial.print(" a ");
    Serial.print(rb_max);
    Serial.print(" | vert/bleu ");
    Serial.print(vb_min);
    Serial.print(" a ");
    Serial.print(vb_max);
    Serial.print(" | brut ");
    Serial.print((int)(somme_r / nb));
    Serial.print(" ");
    Serial.print((int)(somme_g / nb));
    Serial.print(" ");
    Serial.println((int)(somme_b / nb));
}

static bool appui(uint8_t bumper) {
    static bool avant[4] = {false, false, false, false};
    bool enfonce = ROBUS_IsBumper(bumper);
    bool nouveau = enfonce && !avant[bumper];
    avant[bumper] = enfonce;
    return nouveau;
}

void setup() {
    BoardInit();
    couleur_init();
    suiveur_init();
    LOG("test_trois_couleurs : bumper AVANT pour rouler");
}

void loop() {
    static bool roule = false;

    if (appui(FRONT)) {
        roule = !roule;
        LOG(roule ? "En route" : "Arret");
    }
    if (appui(REAR)) roule = false;
    if (!roule || suiveur_ligne_perdue()) {
        if (roule) LOG("Ligne perdue : arret");
        roule = false;
        suiveur_arreter();
        return;
    }
    suiveur_suivre(SENS_AVANT, VITESSE_TEST);

    MesureCouleur m;
    if (!couleur_mesurer(m)) {
        LOG("Capteur muet : verifier le branchement I2C");
        return;
    }
    float rb = m.rouge / m.bleu;
    float vb = m.vert / m.bleu;
    Lue c = classer(m);
    if (c != ruban) {
        afficher();
        commencer(c, rb, vb);
    }
    ajouter(m, rb, vb);
}
