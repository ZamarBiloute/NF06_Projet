#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <stdbool.h>

#include "stock.h"
#include "menu.h"
#include "const.h"
#include "data.h"
#include "client.h"
#include "admin.h"

int main() {
    
    /* Variable locales */
    unsigned char choix = 0;
    bool continuer = true;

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
                if (affichage_menu_client() == false){
                    if(Sauvegarder_Stock() == false){
                        fprintf(stderr, "Erreur lors de la sauvegarde du stock.\n");
                    }
                    printf("\nFin de la simulation. \n");
                    continuer = false;
                }
                break;
            case '2':
                if (affichage_menu_admin() == false){
                    if(Sauvegarder_Stock() == false){
                        fprintf(stderr, "Erreur lors de la sauvegarde du stock.\n");
                    }
                    printf("\nFin de la simulation. \n");
                    continuer = false;
                }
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
