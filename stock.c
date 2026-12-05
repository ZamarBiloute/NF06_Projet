#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "stock.h"
#include "const.h"
#include "data.h"


Produit * stock = NULL;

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
    char temp[Max_taille];
    unsigned int cptligne = 0;
    // int capa = 3;
    // int nbprod = 0;
    // char category[Max_taille];
    // char name[Max_taille];
    // float price;
    // int quantity;
    // Produit *temp = NULL;

    /* Point d'entrée */
    fichier = fopen(FICHIER_STOCK, "r");
    if (fichier == NULL){
        printf("Erreur lors de l'ouverture du fichier. ");
        succes = false;
    }
    else{
        while(feof(fichier)==0){
            if (fgets(temp, Max_taille, fichier) != NULL){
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
                rewind(fichier);
                cptligne = 0;
                while((feof(fichier)==0)&&(succes==true)){
                    if (fscanf(fichier, "%s %s %f %d", stock[cptligne].Category, stock[cptligne].Name, &stock[cptligne].Price, &stock[cptligne].Quantity)== 4){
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
    // while(fscanf(file, "%s %s %f %d", category, name, &price, &quantity)== 4){
    //     if (nbprod >= capa){
    //         capa*=2;
    //         temp = realloc(stock, capa*sizeof(Produit));
    //         if(temp == NULL){
    //             printf("Erreur d'allocation. ");
    //             free(stock);
    //             fclose(file);
    //             return NULL;
    //         }
    //         stock = temp;
    //     }
    //     strcpy(stock[nbprod].Category, category);
    //     strcpy(stock[nbprod].Name, name);
    //     stock[nbprod].Price = price;
    //     stock[nbprod].Quantity = quantity;
    //     nbprod++;
    // }

    // /* Point de sortie */
    fclose(fichier);
    return succes;
} 