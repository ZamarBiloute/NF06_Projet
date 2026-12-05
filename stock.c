#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "stock.h"
#include "const.h"
#include "data.h"


Produit * stock = NULL;
unsigned int nb_produits = 0;

/*
    
 * Fonction : Charger_Stock
 * ------------------------
 * Charge les produits depuis le fichier de stock et retourne une valeur booléene.
 * Ouvre le fichier stock, le lit ligen par ligne pour extraire les informations sur chaque produit, et * les stocke dans un tableau dynamique de structures Produit.
 *
 * Paramètre : Aucun paramètre.
 * 
 * Retourne :
 *   - Vrai si le chargement du stock a réussi.
 *   - Faux si une erreur se produit lors de l'ouverture du fichier ou de l'allocation mémoire.
 *

*/
bool Charger_Stock(void){
    /* Variable locales */
    FILE *fichier = NULL;
    bool succes = true;
    char temp[MAX_TAILLE];
    unsigned int cptligne = 0;

    /* Point d'entrée */
    fichier = fopen(FICHIER_STOCK, "r");
    if (fichier == NULL){
        printf("Erreur lors de l'ouverture du fichier. ");
        succes = false;
    }
    else{
        while(feof(fichier)==0){
            if (fgets(temp, MAX_TAILLE, fichier) != NULL){
                cptligne++;
            }
        }
        printf("Le fichier contient %d lignes.\n", cptligne);
        if (cptligne == 0){
            printf("Le fichier est vide. ");
            fclose(fichier);
            succes = false;
        }
        else{
            stock = (Produit*)malloc(cptligne*sizeof(Produit));
            if (stock==NULL){
                printf("Erreur dans l'allocation de mémoire. ");
                fclose(fichier);
                succes = false;
            }
            else{
                
                nb_produits = cptligne;
                rewind(fichier);
                cptligne = 0;
                
                while( (feof(fichier)==0) && (succes==true) ){

                    if (fscanf(fichier,"%256[^;];%256[^;];%f;%d", stock[cptligne].Categorie, stock[cptligne].Nom, &stock[cptligne].Prix, &stock[cptligne].Quantite)== 4){
                        cptligne++;
                    }
                    else{
                        printf("Erreur lors de la mise en mémoire du produit à la ligne %d. ", cptligne+1);
                        fclose(fichier);
                        succes = false;
                    }
                }
            }
        }
    }
    // if (succes==true){
    //     for (unsigned int i = 0; i < cptligne; i++){
    //         printf("Produit %d : %s, %s, %.2f, %d\n", i+1, stock[i].Categorie, stock[i].Nom, stock[i].Prix, stock[i].Quantite);
    //     }
    // }
    // /* Point de sortie */
    fclose(fichier);
    return succes;
} 

/*
    
 * Fonction : Sauvegarder_Stock
 * ------------------------
 * Sauvegarder les produits dans le fichier de stock et retourne une valeur booléene.
 * Ouvrir le fichier en mode écriture et écrire les informations sur chaque produit depuis le tableau dynamique de structures Produit.
 *
 * Paramètre : Aucun paramètre.
 * 
 * Retourne :
 *   - Vrai si la sauvegarde du stock a réussi.
 *   - Faux si une erreur se produit lors de l'ouverture du fichier.
 *
*/

bool Sauvegarder_Stock(void){
    /* Variable locales */
    FILE *fichier = NULL;
    bool succes = true;
    unsigned int cptligne = 0;

    /* Point d'entrée */
    fichier = fopen(FICHIER_STOCK, "w");
    if (fichier == NULL){
        printf("Erreur lors de l'ouverture du fichier. ");
        succes = false;
    }
    else{
        while((succes==true) && (cptligne < nb_produits)){

            if (fprintf(fichier,"%s;%s;%.2f;%d", stock[cptligne].Categorie, stock[cptligne].Nom, stock[cptligne].Prix, stock[cptligne].Quantite) < 0){
                printf("Erreur lors de l'écriture du produit %s. ", stock[cptligne].Nom);
                fclose(fichier);
                succes = false;
            }
            else{
                cptligne++;
            }
        }
    }

    /* Point de sortie */
    fclose(fichier);
    return succes;
}