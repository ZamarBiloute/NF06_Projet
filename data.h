/*liste des macros */
#ifndef _DATA_H
#define _DATA_H

#define MAX_TAILLE 256

#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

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
    Produit *contenue;
    struct Commande* next;
} Commande;

/*liste des variables globales du projet */
extern Produit *stock;
extern unsigned int *Liste_Categorie;
extern unsigned int nbproduits;
extern Commande *commande;

#endif
