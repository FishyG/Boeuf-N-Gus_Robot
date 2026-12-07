#include "etats.h"

#include <Arduino.h>
#include <LibRobus.h>

#include "arret_robot.h"
#include "bouton.h"
#include "commande.h"
#include "config.h"
#include "couleur.h"
#include "ecran.h"
#include "suiveur_ligne.h"
#include "del_rgb.h"
#include "capteurIR_assiette.h"

// L'enum Etat reste ici : aucun autre module n'en a besoin.
enum Etat : uint8_t {
    ATTENTE_COMMANDE,
    DECISION,
    DEPLACEMENT,
    ARRET_STATION,
    PRISE_INGREDIENT,
    COMMANDE_PRETE,
    ERREUR
};
static const char* NOMS_ETATS[] = {"ATTENTE_COMMANDE", "DECISION",       "DEPLACEMENT", "ARRET_STATION",
                                   "PRISE_INGREDIENT", "COMMANDE_PRETE", "ERREUR"};

static Etat etat = ATTENTE_COMMANDE;
static unsigned long t_entree = 0;
static Sens sens = SENS_AVANT;
static Commande commande = {};
static uint8_t nb_pris = 0;
static bool en_pause = false;


static void changer_etat(Etat nouvel) {
    LOG(String("-> ") + NOMS_ETATS[nouvel]);
    etat = nouvel;
    t_entree = millis();
}

#if LOG_DEBUG
static void log_decision(Ingredient ing, ActionStation action) {
    Serial.print("[decision] position ");
    Serial.print(arret_position());
    Serial.print("  pris ");
    Serial.print(nb_pris);
    Serial.print("/");
    Serial.print(commande.nb);
    Serial.print("  prochain ");
    Serial.print(nom_ingredient(ing));
    Serial.print("  -> ");
    Serial.println(arret_nom_action(action));
}
#endif

static Ingredient prochain_ingredient() {
    return nb_pris < commande.nb ? commande.liste[nb_pris] : ING_AUCUN;
}

void etats_init() {
#if LOG_DEBUG
    Serial.begin(BAUD_DEBUG);
#endif
    // Chaque module s'initialise lui-meme, dans son propre fichier.
    couleur_init();
    arret_init();
    suiveur_init();
    commande_init();
    ecran_init();
    bouton_init();
    del_init();
    ASSiette_init();
    changer_etat(ATTENTE_COMMANDE);
}

static bool gerer_pause() {
    if (bouton_appuye()) {
        en_pause = !en_pause;
        LOG(en_pause ? "PAUSE" : "REPRISE");
        if (en_pause) {
            suiveur_arreter();
            ecran_dormir();
        } else {
            t_entree = millis();
        }
    }
    return en_pause;
}

void etats_executer() {
    if (gerer_pause()) return;
    ecran_animer();

    switch (etat) {
        case ATTENTE_COMMANDE:
            del_afficher(DEL_ATTENTE);
            if (commande_recue(commande)) {
                nb_pris = 0;
                changer_etat(DECISION);
            }
            break;

        case DECISION: {
            ActionStation action = arret_decider(prochain_ingredient());
#if LOG_DEBUG
            log_decision(prochain_ingredient(), action);
#endif
            switch (action) {
                case ACTION_PRENDRE:
                    LOG(String("*** BONNE STATION : prendre ") + nom_ingredient(prochain_ingredient()));
                    AX_BuzzerON(BIP_PRISE_FREQ, BIP_PRISE_DUREE);  // TEMPORAIRE (Christian)
                    changer_etat(PRISE_INGREDIENT);
                    break;
                case ACTION_LIVRER:
                    LOG("*** CLIENT : burger livre");
                    AX_BuzzerON(BIP_LIVRE_FREQ, BIP_LIVRE_DUREE);  // TEMPORAIRE (Christian)
                    changer_etat(COMMANDE_PRETE);
                    break;
                case ACTION_AVANCER:
                    sens = SENS_AVANT;
                    changer_etat(DEPLACEMENT);
                    break;
                case ACTION_RECULER:
                    sens = SENS_ARRIERE;
                    LOG("Marche arriere");
                    changer_etat(DEPLACEMENT);
                    break;
                case ACTION_ERREUR:  changer_etat(ERREUR); break;
            }
            break;
        }

        case DEPLACEMENT: {
            del_afficher(DEL_EN_ROUTE);
            suiveur_suivre(sens, sens == SENS_AVANT ? VITESSE_BASE : VITESSE_RECUL);
            if (suiveur_ligne_perdue()) {
                LOG("Ligne perdue");
                changer_etat(ERREUR);
                break;
            }
#if STUB_COULEUR
            couleur_stub_sens(sens);  // le faux capteur "roule" dans le meme sens
#endif
            Couleur couleur = couleur_lire();
            if (arret_nouvelle_station(couleur, sens)) {
                suiveur_arreter();
                LOG(String(">>> ARRET sur ") + nom_couleur(couleur) + ", position " + (int)arret_position());
                arret_demarrer();
                changer_etat(ARRET_STATION);
            }
            break;
        }

        case ARRET_STATION:
            if (arret_termine()) changer_etat(DECISION);
            break;

        case PRISE_INGREDIENT:
            del_afficher(DEL_PRISE);
            // TODO(Lyevan)    : if (!ingredients_prendre(prochain_ingredient())) { changer_etat(ERREUR); break; }
            if (millis() - t_entree < DUREE_PRISE_DEMO) break;  // TEMPORAIRE : pour bien voir
            nb_pris++;
            changer_etat(DECISION);  // le suivant est peut-etre a la meme station
            break;

        case COMMANDE_PRETE:
            del_afficher(DEL_PRET);

            #if STUB_ASSIETTE
                if(fausse_assiette()){
                    changer_etat(ATTENTE_COMMANDE);
                    faux_reset_assiette();
                }
            #endif
            if(verif_ASSiette()) { // si le burger a ete pris par le client
                changer_etat(ATTENTE_COMMANDE);
                reset_assiette();
            } 

            if (millis() - t_entree >= DUREE_AFFICHAGE_PRET) changer_etat(ATTENTE_COMMANDE);
            break;

        case ERREUR:
            suiveur_arreter();
            del_afficher(DEL_ERREUR);
            // A DECIDER : comment sortir d'une erreur.
            break;
    }
}
