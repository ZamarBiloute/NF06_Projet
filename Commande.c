
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "data.h"


Commande *commande = NULL;

// Fonction pour créer un nouveau maillon (Commande) avec ses produits
Commande* creerCommande(int id,const char* adresse, int priorite, Produit* listeProduits, int nbProduits) {
    Commande* nouvelle = (Commande*)malloc(sizeof(Commande));
    if (nouvelle == NULL) {
        printf("Erreur d'allocation memoire");
        exit(1);
    }
    nouvelle->id = id;
    strcpy(nouvelle->adresse, adresse);
    nouvelle->priorite = priorite;
    nouvelle->total = 0.0;
    nouvelle->next = NULL;

    // Allocation et copie des produits dans la commande
    if (nbProduits > 0 && listeProduits != NULL) {
        nouvelle->contenue = (Produit*)malloc(nbProduits * sizeof(Produit));
        if (nouvelle->contenue == NULL) {
            printf("Erreur d'allocation memoire pour les produits");
            exit(1);
        }
        for (int i = 0; i < nbProduits; i++) {
            nouvelle->contenue[i] = listeProduits[i];
            // On calcule le total automatiquement en fonction du prix et de la quantité
            nouvelle->total += listeProduits[i].Prix;
        }
    } else {
        nouvelle->contenue = NULL;
    }

    return nouvelle;
}

// Fonction pour ajouter une commande à la fin de la liste
void ajouter_Commande(Commande** tete,const char* adresse, int priorite, Produit* listeProduits, int nbProduits) {
    Commande* courant = *tete;
    int id=0;
    if (*tete!=NULL){
        while (courant->next != NULL) {
            courant = courant->next;
        }
        id=(courant->id)+1;
    }
    Commande* nouvelle = creerCommande(id,adresse, priorite, listeProduits, nbProduits);

    if (*tete == NULL) {
        *tete = nouvelle;
        return;
    }
    courant->next = nouvelle;
}
