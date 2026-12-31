/*********************************************
Liste des bibliothèques standard du language C
**********************************************/
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdbool.h>

/*********************************************
Liste des bibliothèques application
**********************************************/
#include "stock.h"
#include "menu.h"
#include "client.h"


int main() {
    
    /* Variable locales */
    unsigned char choix = 0;
    bool continuer = true;
    // unsigned int choice;
    char choice[100];
    while(1)
    {
        if (scanf("%99s", choice) == 1) {
                unsigned int indice_categorie;
                char Nom_Categorie[100];

                /* Point d'entrée */
                if (sscanf(choice,"%d%c",&indice_categorie,&Nom_Categorie) ==1) {
                    printf("nombre %d\n",indice_categorie);
                }
                else {
                    printf("texte %s\n",choice);
                }
            }
    }

    /* Point d'entrée */
    // Permet de définir l'encodage de la console en UTF-8 pour afficher correctement les caractères spéciaux telle que les accents.
    if (!SetConsoleOutputCP(CP_UTF8)) {
        fprintf(stderr, "Impossible de configurer la console en UTF-8 (erreur %lu).\n",
                (unsigned long)GetLastError());
        return 0;
    }
    /*Charger le stock*/
    if (Charger_Stock() == false) {
        fprintf(stderr, "Erreur lors du chargement du stock.\n");
        continuer = false;
    }
    // Affichage du menu principal
    while(continuer){
        system("cls");
        printf(MENU_ACCUEIL_0);
        printf(MENU_ACCUEIL_1);
        printf(MENU_ACCUEIL_2);
        printf(MENU_ACCUEIL_3);
        printf(MENU_ACCUEIL_4);
        choix = getch();
        switch(choix){
            case '1':
                // affichage_menu_client();
                // if(Afficher_Categories() == false){
                //     fprintf(stderr, "Erreur lors de l'affichage des catégories.\n");
                // }
                // printf("entrer le numéro de la catégorie en question : ");
                // scanf("%99s", &choice);

                {
                unsigned int indice_categorie;
                char Nom_Categorie[100];

                /* Point d'entrée */
                if (sscanf(choice,"%d%c",&indice_categorie,&Nom_Categorie) ==1) {
                    printf("nombre\n");
                }
                else {
                    printf("texte\n");
                }
            }
                                
                // if(Afficher_Produits_Categorie(choice) == false){
                //     fprintf(stderr, "Erreur lors de l'affichage des produits de la catégorie.\n");
                // };
                break;
            case '2':
                printf("\nPas fini mais voici le mode administrateur. \n");
                break;
            case '3':
            if(Sauvegarder_Stock() == false){
                fprintf(stderr, "Erreur lors de la sauvegarde du stock.\n");
            }
                printf("\nFin de la simulation. \n");
                continuer = false;
                break;
            default:
                break;
        }

    }

    /* Point de sortie */
    return 0;
}
