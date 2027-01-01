#ifndef COMMANDE_H
#define COMMANDE_H

#include "data.h"

Commande* creerCommande(int id,const char* adresse, int priorite, Produit* listeProduits, int nbProduits);
void ajouter_Commande(Commande** tete,const char* adresse, int priorite, Produit* listeProduits, int nbProduits);

#endif