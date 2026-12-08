#include "couleur.h"

#if STUB_COULEUR
// =============================================================================
// Fausse version (stub) : simule le parcours de config.h, en boucle
//
//   [JAUNE] --(SEGMENT)-- [station 0] -- ... -- [station 7] --(SEGMENT)-- [JAUNE]
//
// La position "x" du robot est mesuree en ms de roulage. Elle n'avance que
// pendant que couleur_lire() est appelee sans pause (le robot roule), dans le
// sens donne par couleur_stub_sens().
// =============================================================================
static const unsigned long PAUSE_MAX = 50;  // ms : au-dela, le robot etait arrete
static const long TOUR = (long)(NB_STATIONS + 1) * STUB_DUREE_SEGMENT;

static long x = 0;
static Sens sens_stub = SENS_AVANT;
static unsigned long t_dernier = 0;

static long centre_station(int8_t pos) {
    return (long)(pos + 1) * STUB_DUREE_SEGMENT;
}

static bool sur(long position, long centre) {
    long d = labs(position - centre);
    return min(d, TOUR - d) <= (long)STUB_LARGEUR_STATION / 2;
}

static Couleur couleur_en(long position) {
    if (sur(position, centre_station(POSITION_DEPART))) return COULEUR_DEPART;
    for (int8_t pos = 0; pos < NB_STATIONS; pos++) {
        if (sur(position, centre_station(pos))) return COULEUR_STATION(pos);
    }
    return COULEUR_AUCUNE;
}

void couleur_init() {
    x = centre_station(POSITION_DEPART);  // sur le jaune
    sens_stub = SENS_AVANT;
    t_dernier = millis();
}

void couleur_stub_sens(Sens sens) {
    sens_stub = sens;
}

Couleur couleur_lire() {
    unsigned long maintenant = millis();
    long dt = maintenant - t_dernier;
    t_dernier = maintenant;
    if (dt < (long)PAUSE_MAX) x += (sens_stub == SENS_AVANT) ? dt : -dt;
    x = (x % TOUR + TOUR) % TOUR;
    return couleur_en(x);
}

bool couleur_mesurer(MesureCouleur& m) {
    return false;
}

#else
// =============================================================================
// 0. Au demarrage, mesure la surface sous le robot (le plancher) : reference.
// 1. Lecture brute R, G, B, divisee par la reference (plancher = 1.0).
// 2. Rapport rouge / bleu : ROUGE si le rouge depasse le bleu de RAPPORT_MIN,
//    BLEU si c'est l'inverse. Le plancher donne 1.0 : AUCUNE.
// 3. Anti-rebond : LECTURES_ANTIREBOND lectures identiques avant de changer.
// =============================================================================

static const uint8_t NB_ESSAIS_DEMARRAGE = 5;        // le capteur repond parfois en retard
static const unsigned long PAUSE_ESSAI = 50;          // ms entre deux essais
static const uint8_t NB_LECTURES_JETEES = 3;          // lectures incompletes apres le demarrage

static Adafruit_TCS34725 capteur(COULEUR_INTEGRATION, COULEUR_GAIN);

static float ref_r = 1, ref_g = 1, ref_b = 1;  // plancher, mesure par couleur_init()

static Couleur candidate = COULEUR_AUCUNE;  // derniere couleur classee
static uint8_t nb_pareilles = 0;           // lectures identiques de suite
static Couleur stable = COULEUR_AUCUNE;     // couleur retournee

static Couleur classer(const MesureCouleur& m) {
    if (max(m.rouge, max(m.vert, m.bleu)) < LUMINOSITE_MIN) return COULEUR_AUCUNE;
    if (m.rouge >= RAPPORT_MIN * m.bleu) {
        return (m.vert >= VERT_SUR_BLEU_JAUNE * m.bleu) ? COULEUR_JAUNE : COULEUR_ROUGE;  // le jaune a aussi du vert
    }
    if (m.bleu >= RAPPORT_MIN * m.rouge) return COULEUR_BLEU;
    return COULEUR_AUCUNE;  // blanc, gris, ou couleur pas assez franche
}

// Anti-rebond : une couleur doit etre vue plusieurs fois de suite.
static Couleur filtrer(Couleur c) {
    if (c == candidate) {
        if (nb_pareilles < LECTURES_ANTIREBOND) nb_pareilles++;
    } else {
        candidate = c;
        nb_pareilles = 1;
    }
    if (nb_pareilles >= LECTURES_ANTIREBOND) stable = candidate;
    return stable;
}

static void mesurer_reference() {
    for (uint8_t i = 0; i < NB_LECTURES_JETEES; i++) {
        uint16_t mr, mg, mb, mc;
        capteur.getRawData(&mr, &mg, &mb, &mc);
    }
    float r = 0, g = 0, b = 0;
    for (uint8_t i = 0; i < NB_MESURES_REFERENCE; i++) {
        uint16_t mr, mg, mb, mc;
        capteur.getRawData(&mr, &mg, &mb, &mc);
        r += mr;
        g += mg;
        b += mb;
    }
    ref_r = max(r / NB_MESURES_REFERENCE, 1.0f);
    ref_g = max(g / NB_MESURES_REFERENCE, 1.0f);
    ref_b = max(b / NB_MESURES_REFERENCE, 1.0f);
    LOG(String("Reference plancher RGB ") + (int)ref_r + " " + (int)ref_g + " " + (int)ref_b);
}

void couleur_init() {
    bool trouve = false;
    for (uint8_t essai = 0; essai < NB_ESSAIS_DEMARRAGE && !trouve; essai++) {
        trouve = capteur.begin();
        if (!trouve) delay(PAUSE_ESSAI);  // permis : au demarrage seulement
    }
    if (trouve) {
        mesurer_reference();
    } else {
        LOG("ERREUR : capteur de couleur introuvable (I2C) : verifier SDA 20, SCL 21, 3.3V/5V, GND");
    }
    candidate = COULEUR_AUCUNE;
    nb_pareilles = 0;
    stable = COULEUR_AUCUNE;
}

bool couleur_mesurer(MesureCouleur& m) {
    uint16_t c;
    capteur.getRawData(&m.r, &m.g, &m.b, &c);
    m.rouge = m.r / ref_r;
    m.vert = m.g / ref_g;
    m.bleu = m.b / ref_b;
    return c > 0;
}

#if LOG_DEBUG
static void log_debug(const MesureCouleur& m, Couleur lue) {
    static unsigned long t = 0;
    static Couleur stable_avant = COULEUR_AUCUNE;
    if (stable == stable_avant && millis() - t < PERIODE_LOG_DEBUG) return;
    t = millis();
    stable_avant = stable;
    Serial.print("[couleur] RGB ");
    Serial.print(m.r);
    Serial.print(" ");
    Serial.print(m.g);
    Serial.print(" ");
    Serial.print(m.b);
    Serial.print("  r/b ");
    Serial.print(m.rouge / m.bleu);
    Serial.print("  lue ");
    Serial.print(nom_couleur(lue));
    Serial.print("  stable ");
    Serial.println(nom_couleur(stable));
}
#endif

Couleur couleur_lire() {
    MesureCouleur m;
    Couleur c = couleur_mesurer(m) ? classer(m) : COULEUR_AUCUNE;
    filtrer(c);
#if LOG_DEBUG
    log_debug(m, c);
#endif
    return stable;
}
#endif
