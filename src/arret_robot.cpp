#include "arret_robot.h"

static const int8_t HORS_PARCOURS = -2;

static Couleur derniere_couleur = COULEUR_AUCUNE;
static int8_t position = POSITION_DEPART;
static unsigned long t_arret = 0;
static Sens dernier_sens = SENS_AVANT;
static bool ignorer_ruban_quitte = false;
static bool vu_aucune = false;
static bool vu_ruban = false;

static int8_t position_de(Ingredient ing) {
    switch (ing) {
        case ING_PAIN_SOUS:    return POS_PAIN_SOUS;
        case ING_PAIN_DESSUS:  return POS_PAIN_DESSUS;
        case ING_VIANDE:       return POS_VIANDE;
        case ING_FROMAGE:      return POS_FROMAGE;
        case ING_SALADE:       return POS_SALADE;
        case ING_TOMATE:       return POS_TOMATE;
        case ING_OIGNON:       return POS_OIGNON;
        case ING_CORNICHON:    return POS_CORNICHON;
        default:               return HORS_PARCOURS;
    }
}

static ActionStation aller_vers(int8_t cible, ActionStation si_arrive) {
    if (cible == HORS_PARCOURS) return ACTION_ERREUR;
    if (cible == position) return si_arrive;
    return cible > position ? ACTION_AVANCER : ACTION_RECULER;
}

void arret_init() {
    derniere_couleur = COULEUR_AUCUNE;
    position = POSITION_DEPART;
    t_arret = 0;
    dernier_sens = SENS_AVANT;
    ignorer_ruban_quitte = false;
    vu_aucune = false;
    vu_ruban = false;
}

// true : la lecture concerne le ruban quitte, elle ne compte pas.
static bool ruban_quitte(Couleur c) {
    if (!ignorer_ruban_quitte || position < 0) return false;
    if (c == COULEUR_AUCUNE) {
        if (vu_ruban) ignorer_ruban_quitte = false;  // traverse au complet
        vu_aucune = true;
        return false;
    }
    if (c == COULEUR_STATION(position)) {
        if (vu_aucune && !vu_ruban) LOG("Ruban de la station quittee : ignore");
        if (vu_aucune) vu_ruban = true;
        return true;
    }
    ignorer_ruban_quitte = false;  // autre couleur : la station suivante
    return false;
}

bool arret_nouvelle_station(Couleur c, Sens sens) {
    if (sens != dernier_sens) {
        dernier_sens = sens;
        ignorer_ruban_quitte = true;
        vu_aucune = false;
        vu_ruban = false;
    }
    if (c == COULEUR_DEPART) {  // le ruban jaune : ne compte pas en partant
        bool arrive = position != POSITION_DEPART && c != derniere_couleur;
        derniere_couleur = c;
        if (arrive) position = POSITION_DEPART;
        return arrive;
    }
    bool ignore = ruban_quitte(c);
    if (c == COULEUR_AUCUNE) {
        derniere_couleur = COULEUR_AUCUNE;
        return false;
    }
    if (ignore) {
        derniere_couleur = c;
        return false;
    }
    if (c == derniere_couleur) return false;
    derniere_couleur = c;

    int8_t pas = (sens == SENS_AVANT) ? 1 : -1;
    position += pas;
    if (c != COULEUR_STATION(position)) {
        position += pas;
        LOG("Station manquee : position corrigee");
    }
    position = constrain(position, 0, NB_STATIONS - 1);
    return true;
}

void arret_demarrer() {
    t_arret = millis();
}

bool arret_termine() {
    return millis() - t_arret >= DUREE_ARRET;
}

ActionStation arret_decider(Ingredient prochain) {
    if (prochain == ING_AUCUN) {  // la boucle ramene au jaune
        return position == POS_CLIENT ? ACTION_LIVRER : ACTION_AVANCER;
    }
    return aller_vers(position_de(prochain), ACTION_PRENDRE);
}

int8_t arret_position() {
    return position;
}

const char* arret_nom_action(ActionStation a) {
    static const char* const NOMS[] = {"PRENDRE", "LIVRER", "AVANCER", "RECULER", "ERREUR"};
    return a <= ACTION_ERREUR ? NOMS[a] : "?";
}
