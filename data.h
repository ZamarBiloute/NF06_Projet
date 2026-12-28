/*liste des macros */
#define MAX_TAILLE 256

/*liste des structures du projet*/
typedef struct{
    char Categorie[MAX_TAILLE];
    char Nom[MAX_TAILLE];
    float Prix;
    int Quantite;/*-1 → stock illimité
                    0 → produit indisponible
                    >0 → quantité disponible*/
}Produit;

typedef struct Commande {               /*pas de contenu de la commande*/
    int id;
    char adresse[100];
    float total;
    int priorite; // 1 = �lev�e, 2 = normale
    struct Commande* next;
} Commande;

/*liste des variables globales du projet */
extern Produit *stock;
extern unsigned int*Liste_Categorie;
extern unsigned int t;

extern Commande *commande;
/*liste des bibliotheques*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>