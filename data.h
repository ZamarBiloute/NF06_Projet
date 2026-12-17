/*liste des macros */
#define MAX_TAILLE 256
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
/*liste des structures du projet*/
typedef struct{
    char Categorie[MAX_TAILLE];
    char Nom[MAX_TAILLE];
    float Prix;
    int Quantite;/*-1 → stock illimité
                    0 → produit indisponible
                    >0 → quantité disponible*/
}Produit;

/*liste des variables globales du projet */
extern Produit *stock;