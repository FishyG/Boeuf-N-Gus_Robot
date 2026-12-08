#include "commande.h"

const char* commande_nom_chef(int chef) {
    return (chef >= 1 && chef <= NB_CHEFS) ? NOMS_CHEFS[chef - 1] : "?";
}

bool commande_recette(int chef, Commande& c) {
    if (chef < 1 || chef > NB_CHEFS) return false;
    const Ingredient* recette = RECETTES[chef - 1];
    uint8_t n = 0;
    while (n < MAX_INGREDIENTS && recette[n] != ING_AUCUN) n++;
    for (uint8_t i = 0; i < n; i++) c.liste[i] = recette[n - 1 - i];  // du bas vers le haut
    c.nb = n;
    return true;
}

static void afficher(int chef, const Commande& c) {
    LOG(String("Commande : ") + commande_nom_chef(chef) + " (" + c.nb + " ingredients)");
    for (uint8_t i = 0; i < c.nb; i++) LOG(String("  ") + (i + 1) + ". " + nom_ingredient(c.liste[i]));
}

#if STUB_COMMANDE
// =============================================================================
// Fausse version : la recette de CHEF_DEMO arrive apres DELAI_COMMANDE_DEMO ms
// d'attente, en boucle. Pas besoin de manette.
// etats appelle commande_lire_ir() seulement en ATTENTE_COMMANDE, a chaque
// tour : si les appels se sont arretes (le robot faisait la commande), le
// chrono repart a zero.
// =============================================================================
static const unsigned long PAUSE_APPELS = 200;  // ms sans appel : le robot n'attendait pas
static unsigned long t_attente = 0;
static unsigned long t_appel = 0;

void commande_init() {
    t_attente = t_appel = millis();
}

int commande_lire_ir() {
    unsigned long maintenant = millis();
    if (maintenant - t_appel > PAUSE_APPELS) t_attente = maintenant;
    t_appel = maintenant;
    if (maintenant - t_attente < DELAI_COMMANDE_DEMO) return -1;
    t_attente = maintenant;
    LOG("[stub] commande envoyee");
    return CHEF_DEMO;
}

#else
// =============================================================================
// Vraie version : message NEC de 32 bits recu par LibRobUS (REMOTE_read).
//   adresse | ~adresse | commande | ~commande
// =============================================================================
void commande_init() {}  // le recepteur IR est demarre par BoardInit()

int commande_lire_ir() {
    uint32_t message = REMOTE_read();
    if (message == 0 || message == 0xFFFFFFFF) return -1;  // rien, ou touche maintenue

    uint8_t adresse = (message >> 24) & 0xFF;
    uint8_t adresse_inv = (message >> 16) & 0xFF;
    uint8_t numero = (message >> 8) & 0xFF;
    uint8_t numero_inv = message & 0xFF;

    if (adresse != (uint8_t)~adresse_inv || numero != (uint8_t)~numero_inv) {
        LOG("IR : message abime");
        return -1;
    }
    if (adresse != ADRESSE_MANETTE) {
        LOG("IR : mauvaise adresse");
        return -1;
    }
    return numero;
}
#endif

bool commande_recue(Commande& c) {
    int chef = commande_lire_ir();
    if (chef < 0) return false;
    if (!commande_recette(chef, c)) {
        LOG(String("IR : chef inconnu ") + chef);
        return false;
    }
    afficher(chef, c);
    return true;
}
