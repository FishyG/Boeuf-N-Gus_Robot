#pragma once 

//configuration de la led RGB
#define  PIN_DEL_ROUGE  13
#define  PIN_DEL_BLEU   33
#define  PIN_DEL_VERT   11


//int etape;
//variable globale pour la fonction de la led RGB
 // int etape;

//prototype de la fonction delrgb
void del_afficher(EtatDel etape);
void init_led();



//void test_ledrgb();