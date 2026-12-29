#ifndef STOCK_H
#define STOCK_H

bool Charger_Stock(void);
bool Sauvegarder_Stock(void);
bool Afficher_Categories(void);
// bool Afficher_Produits_Categorie(unsigned int indice_categorie);
bool Afficher_Produits_Categorie(char *categorie_choisie);

#endif