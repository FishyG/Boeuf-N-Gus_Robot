#pragma once 

//configuration de la led RGB
#define  PIN_DEL_ROUGE  13
#define  PIN_DEL_BLEU   33
#define  PIN_DEL_VERT   11

enum EtatDel : uint8_t
{
    DEL_ATTENTE,
    DEL_EN_ROUTE,
    DEL_PRISE,
    DEL_PRET,
    DEL_ERREUR
  
};

//int etape;
//variable globale pour la fonction de la led RGB
 // int etape;

//prototype de la fonction delrgb
void del_afficher(EtatDel etape);



//void test_ledrgb();