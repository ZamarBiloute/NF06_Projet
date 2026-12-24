/*********************************************
Liste des bibliothèques standard du language C
**********************************************/
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>


/*********************************************
Liste des bibliothèques application
**********************************************/
#include "stock.h"
#include "const.h"
#include "data.h"

/*********************************************
Liste des variables
**********************************************/
unsigned int * Liste_Categorie = NULL; 
Produit * stock = NULL;
unsigned int nb_produits = 0;
unsigned int nb_categories = 0;

/*********************************************
Liste des fonctions locales au fichier
**********************************************/
bool Charge_Liste_Categories(void);

/*
    
 * Fonction : Charger_Stock
 * ------------------------
 * Charge les produits depuis le fichier de stock et retourne une valeur booléene.
 * Ouvre le fichier stock, le lit ligne par ligne pour extraire les informations sur chaque produit, et * les stocke dans un tableau dynamique de structures Produit.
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

                    if (fscanf(fichier,"%256[^;];%256[^;];%f;%d%*[\r\n]", stock[cptligne].Categorie, stock[cptligne].Nom, &stock[cptligne].Prix, &stock[cptligne].Quantite)== 4){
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
    if (succes == true)
    {
        // Le chargement du stock est ok ==> on charge la liste des catégories
        succes = Charge_Liste_Categories();
    }
    /* Point de sortie */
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

            if (fprintf(fichier,"%s;%s;%.2f;%d\n", stock[cptligne].Categorie, stock[cptligne].Nom, stock[cptligne].Prix, stock[cptligne].Quantite) < 0){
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

/*
 * Fonction : Charge_Liste_Categories
 * ------------------------
 * Charge en mémoire (tableau) les catégories du stock.
 *
 * Paramètre : Aucun paramètre.
 * 
 * Retourne :
 *   - Vrai si la liste des catégories a réussi.
 *   - Faux si une erreur se produit.
 */

bool Charge_Liste_Categories(void){
    /* Variable locales */
    unsigned int CptCategorie = 0;
    bool DejaAjouter = false;
    bool succes = true;
    unsigned int i, j;

    /* Point d'entrée */

    // Comptage du nombre de catégories distinctes
    for(i = 0 ; i< nb_produits ; i++){
        DejaAjouter = false;
        for(j=0 ; j<i ; j++){
            if(strcmp(stock[i].Categorie, stock[j].Categorie) == 0){
                DejaAjouter = true;
                break;
            }
        }
        if(DejaAjouter == false){
            CptCategorie++;
        }
    }
    printf("Nombre de catégories distinctes : %d\n", CptCategorie);

    //Allocation de mémoire pour la liste des catégories
    Liste_Categorie = (unsigned int*)malloc(CptCategorie * sizeof(unsigned int));
    if(Liste_Categorie == NULL){
        printf("Erreur lors de l'allocation de mémoire pour la liste des catégories.\n");
        succes = false;
    }
    else{
        CptCategorie = 0;
        //Remplissage de la liste des indices de catégories distinctes
        for(i=0 ; i<nb_produits ; i++){
            DejaAjouter = false;
            for(j=0 ; j<i ; j++){
                if(strcmp(stock[i].Categorie, stock[j].Categorie) == 0){
                    DejaAjouter = true;
                    break;
                }
            }
            if(DejaAjouter == false){
                Liste_Categorie[CptCategorie] = i;
                CptCategorie++;
            }
        }
    }

    /* Point de sortie */
    return succes;
}

/*
 * Fonction : Afficher_Categories
 * ------------------------
 * Afficher les catégories de produits disponibles dans le stock.
 *
 * Paramètre : Aucun paramètre.
 * 
 * Retourne : Aucun
 */

void Afficher_Categories(void){
    /* Variable locales */
    unsigned int CptCategorie = 0;
    unsigned int i;

    /* Point d'entrée */
    if (Liste_Categorie != NULL)
    {
        CptCategorie = sizeof(Liste_Categorie);
        printf("Nombre de catégories distinctes : %d\n", CptCategorie);

        //Affichage des catégories distinctes si la liste a été correctement remplie
        printf("Catégories disponibles :\n");
        // printf("[Cpt]\t[Indice dans le stock]\t[Nom catégorie]\n");
        // for(i=0 ; i<CptCategorie ; i++){
        //     printf("%d\t%d\t%s\n", i+1, Liste_Categorie[i],stock[Liste_Categorie[i]].Categorie);
        // }
        printf("[Numéro catégoriet]\t[Nom catégorie]\n");
        for(i=0 ; i<CptCategorie ; i++){
            printf("%d\t%s\n", i+1,stock[Liste_Categorie[i]].Categorie);
        }
    }

    /* Point de sortie */
}

/*
 * Fonction : Afficher_Produits_Categorie
 * ------------------------
 * Afficher les produits d'une catégorie disponibles dans le stock.
 *
 * Paramètre : Indice de la catégorie dans le stock.
 * Exemple: pour la catégorie Jouets, cette indice vaut 21 alors quand dans l'affichage elle est à la 17ème position
 * 
 * Retourne :
 *   - Vrai si la liste des produits de la catégories sont bien affichés.
 *   - Faux si une erreur se produit.
 */

bool Afficher_Produits_Categorie(unsigned int indice_categorie){
    /* Variable locales */
    unsigned int CptProduits = 0;
    bool succes = true;
    unsigned int *Liste_Produits_Categorie = NULL;
    unsigned int i;
    unsigned int indice_tableau = 0 ;

    /* Point d'entrée */
    if ( indice_categorie <= sizeof(Liste_Categorie) )
    {
        indice_tableau = Liste_Categorie[indice_categorie-1];
        // Comptage du nombre de catégories distinctes
        for(i = 0 ; i< nb_produits ; i++){
            if(strcmp(stock[i].Categorie, stock[indice_tableau].Categorie) == 0){
                CptProduits++;
            }
        }
        if (CptProduits<=0){
            printf("il n'y a pas de produits dans cette catégorie. ");
            succes=false;
        }
        else{
            printf("Nombre de produits de la catégorie de manière distinctes : %d\n", CptProduits);
        
            //Allocation de mémoire pour la liste des catégories
            Liste_Produits_Categorie = (unsigned int*)malloc(CptProduits * sizeof(unsigned int));
            if(Liste_Produits_Categorie == NULL){
                printf("Erreur lors de l'allocation de mémoire pour la liste des catégories.\n");
                succes = false;
            }
            else{
                CptProduits = 0;
                //Remplissage de la liste des indices de catégories distinctes
                for(i=0 ; i<nb_produits ; i++){
                    if(strcmp(stock[i].Categorie, stock[indice_tableau].Categorie) == 0){
                        Liste_Produits_Categorie[CptProduits] = i;
                        CptProduits++;
                    }
                }
            }
        }

        //Affichage des catégories distinctes si la liste a été correctement remplie
        if(succes == true){
            printf("Produits de la catégorie %s :\n", stock[indice_tableau].Categorie);
            printf("[Cpt]\t[Nom du produit]\t[Prix]\t[Quantité]\n");
            for(i=0 ; i<CptProduits ; i++){
                printf("%d\t%s\t%f\t%d\n"
                    , i+1
                    , stock[Liste_Produits_Categorie[i]].Nom
                    , stock[Liste_Produits_Categorie[i]].Prix
                    , stock[Liste_Produits_Categorie[i]].Quantite);
            }
        }
    }
    else
    {
        succes = false
    }


    /* Point de sortie */
    return succes;
}

