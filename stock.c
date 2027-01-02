#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "stock.h"
#include "const.h"
#include "data.h"
#include "utils.h"

unsigned int * Liste_Categorie = NULL; 
Produit * stock = NULL;
unsigned int nb_produits = 0;
unsigned int nb_categories = 0;

bool Creer_Liste_Categorie();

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
    if (succes == true){
        succes = Creer_Liste_Categorie();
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
    if(succes == true){
        printf("\nLa sauvegarde du stock réalisé avec succès! \n");
    }
    /* Point de sortie */
    fclose(fichier);
    return succes;
}

/*
 * Fonction : Creer_Liste_Categorie
 * ------------------------
 * Creer la liste de catégorie.
 *
 * Paramètre : Aucun paramètre.
 * 
 * Retourne :
 *   - Vrai si la liste des catégories a réussi.
 *   - Faux si une erreur se produit.
 */
bool Creer_Liste_Categorie(){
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
        nb_categories = CptCategorie;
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
 * Retourne :
 *   - Vrai si la liste des catégories a réussi.
 *   - Faux si une erreur se produit.
 */

bool Afficher_Categories(void){
    /* Variable locales */
    bool succes = true;
    unsigned int i;

    /* Point d'entrée */

    //Affichage des catégories distinctes si la liste a été correctement remplie
    if( nb_categories > 0){
        printf("\nCatégories disponibles :\n\n");
        printf("[Cpt]\t[Nom catégorie]\n");
        for(i=0 ; i<nb_categories ; i++){
            printf("%d\t%s\n", i+1 ,stock[Liste_Categorie[i]].Categorie);
        }
        succes = true;
    }
    else{
        succes = false;
    }
    /* Point de sortie */
    return succes;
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
bool Afficher_Produits_Categorie(char * categorie_choisie){
    
    /* Variable locales */
    bool succes = true;
    bool existe = false;
    char categorie_cours[MAX_TAILLE];
    char categorie_chercher[MAX_TAILLE];
    unsigned int i,j;
    char * nom_categorie = NULL;
    unsigned long indice_stock_categorie = strtoul(categorie_choisie,&nom_categorie,10);
    
    /* Point d'entrée */

    if(indice_stock_categorie > 0 && indice_stock_categorie <= nb_produits){
            
            indice_stock_categorie -= 1;
            indice_stock_categorie = Liste_Categorie[indice_stock_categorie];

            system("cls");
            // Affichage des produits de la catégorie à l'aide du numéro de la catégorie
            printf("Produits de la catégorie :%s\n", stock[indice_stock_categorie].Categorie);
            printf("%-8s %-25s %10s %12s\n", "[Cpt]", "[Nom du produit]", "[Prix]", "[Quantité]");
            for (i=0 , j=1 ; i < nb_produits;i++){
                if(strcmp(stock[i].Categorie, stock[indice_stock_categorie].Categorie) == 0){      
                    switch(stock[i].Quantite){
                        case -1:
                            printf("%-8d %-25s %10.2f %12s\n", j++, stock[i].Nom, stock[i].Prix, "Illimité");
                            break;
                        case 0:
                            printf("%-8d %-25s %10.2f %12s\n", j++, stock[i].Nom, stock[i].Prix, "Indisponible");
                            break;
                        default:
                            printf("%-8d %-25s %10.2f %12d\n", j++, stock[i].Nom, stock[i].Prix, stock[i].Quantite);
                            break;
                    } 
                }
            }
            succes = true;
    }
    else if(nom_categorie!=NULL){
            nom_categorie[strcspn(nom_categorie,"\n")] = '\0';
            strcpy(categorie_chercher, nom_categorie);

            // On vérifie d'abord si la catégorie saisie existe
            for ( i = 0, existe = false ; i < nb_categories && existe == false ; i++)
            {
                strcpy(categorie_cours, stock[Liste_Categorie[i]].Categorie);
               if (strcmp(to_lower(categorie_cours),to_lower(categorie_chercher)) == 0)
                {
                    existe = true;
                }

            }
            
            system("cls");
            if (existe)
            {
                // Affichage des produits de la catégorie à l'aide du nom de la catégorie
                printf("Produits de la catégorie :%s\n", stock[indice_stock_categorie].Categorie);
                printf("%-8s %-25s %10s %12s\n", "[Cpt]", "[Nom du produit]", "[Prix]", "[Quantité]");

                for( i = 0, j = 1; i < nb_produits ; i++ ){
                    strcpy(categorie_cours, stock[i].Categorie);
                    if(strcmp(to_lower(categorie_cours), to_lower(categorie_chercher)) == 0){
                        switch(stock[i].Quantite){
                            case -1:
                                printf("%-8d %-25s %10.2f %12s\n", j++, stock[i].Nom, stock[i].Prix, "Illimité");
                                break;
                            case 0:
                                printf("%-8d %-25s %10.2f %12s\n", j++, stock[i].Nom, stock[i].Prix, "Indisponible");
                                break;
                            default:
                                printf("%-8d %-25s %10.2f %12d\n", j++, stock[i].Nom, stock[i].Prix, stock[i].Quantite);
                                break;
                        }
                    }
                }
            } 
            else{
                printf("\nLa catégorie %s n'existe pas dans le stock !\n", nom_categorie);
                succes = false;
            }
            
    }
    else{
            succes = false;
    }

    /* Point de sortie */
    return succes;
}

/*
 * Fonction : listcaracteristique
 * ------------------------
 * Afficher les caracteristiques d'un produit dont le nom aura été saisie par l'utilisateur.
 *
 * Paramètre : Aucun.
 * 
 * Retourne : Aucun
 */
void listcaracteristique(){
    int indice;
    char produit[MAX_TAILLE];
    char produit_stock[MAX_TAILLE];

    bool continuer=true;
    while(continuer){//boucle permettant de gerer les erreurs de saisie de l'utilisateur
        printf("entrer le produit dont vous souhaitez voire les caracteristiques :");
        scanf("%s",produit);
        to_lower(produit);
        for(unsigned int i=0;i<nb_produits;i++){//on parcourt les stock
            strcpy(produit_stock, (stock+i)->Nom);
            to_lower(produit_stock);
            if (strncmp(produit_stock, produit, MAX_TAILLE)==0){//si le produit est trouve dans les stockc
                indice=i;
                continuer=false;
                break;
            }
        }
        if(continuer==true){
        char decision;
        bool continuerbis=1;
        printf("categorie non trouvee, voulez vous reessayer?(o/n)");
        while (continuerbis){//boucle permettant de gerer les erreurs de saisie de l'utilisateur
                scanf(" %c",&decision);
                while(getchar()!='\n');
                switch (decision){
                    case 'n':
                        printf("\naction abandonnee\n\n");
                        return;
                    case 'o':
                        continuer=true;
                        continuerbis=0;
                         break;
                    default :
                        printf("veuillez repondre par 'o' ou 'n'");
                }

            }
        }
    }
    printf("\n\n");
    printf("nom : %s\ncategorie : %s\nprix : %.2f euros\nquantite disponible : %d", stock[indice].Nom,stock[indice].Categorie,stock[indice].Prix,stock[indice].Quantite);
    printf("\n\n");
}
