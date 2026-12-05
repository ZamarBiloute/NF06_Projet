#include <stdio.h>
#include <conio.h>
#include <windows.h>
// #include "stock.h"

int main() {
    
    unsigned char choix = 0;

    // Permet de définir l'encodage de la console en UTF-8 pour afficher correctement les caractères spéciaux telle que les accents.
    if (!SetConsoleOutputCP(CP_UTF8)) {
        fprintf(stderr, "Impossible de configurer la console en UTF-8 (erreur %lu).\n",
                (unsigned long)GetLastError());
        return 0;
    }
    system("cls");

    printf("========= Bienvenue dans la simulation du e-commerce ==========\n");
    printf("1. Mode Client \n");
    printf("2. Mode Administrateur \n");
    printf("3. Quitter \n\n");
    printf("Appuyer sur le chiffre correspondant au mode souhaité : ");
    choix = getch();
    switch(choix){
        case '1':
            printf("\nPas fini mais voici le mode client. \n");
            break;
        case '2':
            printf("\nPas fini mais voici le mode administrateur. \n");
            break;
        case '3':
            printf("\nFin de la simulation. \n");
            return 0;
            break;
        default:
            break;
    }
}
