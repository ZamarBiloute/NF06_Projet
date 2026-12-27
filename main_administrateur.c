#include "data.h"


/*
Commande* enfiler(int id, char adresse[100], float total, int priorite){
    Commande *pNew;
    pNew = (Commande*)malloc(sizeof(Commande));

    if (pNew == NULL){
        printf("L'alocation dynamique de m�moire a �chou�");
        exit(1);
    }
    pNew->id = id;
    pNew->adresse = adresse;
    pNew->total = total;
    pNew->priorite = priorite;
    return (pNew);
}
*/
void defiler_de_base(){
    Commande *ptr = Liste_Categorie;
    Liste_Categorie = Liste_Categorie->next;
    free(ptr);
}

void defiler(Commande *a_supprimer){
    Commande **courant = &Liste_Categorie;

    while (*courant != NULL && *courant != a_supprimer){
        courant = &((*courant)->next);
    }

    if (*courant != NULL){
        *courant = a_supprimer->next;
        free(a_supprimer);
    }
}


/*
Commande* choix_de_la_commande(int *nb_de_1){     //attention � l'utilisation des poitneurs
    // Où est implémenter le nb_de_1 ??????
    int nb_prio = Liste_Categorie->priorite;

    if (nb_de_1<2){
        if (nb_prio == 1){
            nb_de_1 +=1;
            return (Liste_Categorie);
        }
        else{       // !!!!! si il n'y a que des priorit� 1 il va y avoir une erreur
            return (choix_de_la_commande(Liste_Categorie->next, nb_de_1));     // pas sur que la recursive marche (La faire à la main)
        }
    }
    if (nb_de_1 == 2){
        if (nb_prio == 2){
            nb_de_1 = 0;
            return (Liste_Categorie);
        }
        else{       // !!!!! si il n'y a que des priorit� 2
            return (choix_de_la_commande(Liste_Categorie->next, nb_de_1));
        }
    }       // !!!!!!!!!!manque un return , v�rif tout les cas et faire un cas de s�curit�
}
*/
Commande* choix_de_la_commande(int *nb_de_1){     //attention � l'utilisation des poitneurs
    Commande *courant = Liste_Categorie;

    int priorite_necessaire;
    int nb_prio = Liste_Categorie->priorite;

    if (*nb_de_1 < 2) {
        priorite_necessaire = 1;
    }
    else {
        priorite_necessaire = 2;
    }

    while (courant != NULL) {

        if (courant->priorite == priorite_necessaire) {
            return courant;
        }

        courant = courant->next;
    }

    courant = Liste_Categorie;
    return (courant);
}


void ecriture_fichier(Commande *List){
    time_t maintenant = time(NULL);     //recupère information utile
    struct tm *date = localtime(&maintenant);    //transforme en structure

    if (date == NULL) {
        printf("Impossible de recuperer la date.\n");
        exit (1);
    }

    char nom_fichier[20];

    sprintf(nom_fichier, "%02d-%02d-%04d.txt", date->tm_mday, date->tm_mon + 1, date->tm_year + 1900);
    //mois +1 car entre 0 et 11
    // année +1900 car commence a cette date

    FILE *file = fopen(nom_fichier, "a");
    if (file == NULL){
        printf("Le fichier du jour n'a pas pu être ouvert. \n");
        exit(1);
    }

    fprintf(file, "La commande est la numéro %d, l'addresse de livraison est %s et le prix de la commande est %.2f euros. \n", List->id, List->adresse, List->total);
    fclose(file);

    printf("L'écriture dans le document a réussi.");
}

void traiter(int *total_livraison, float *chiffre_d_affaire, int *nb_de_1){ // pouvoir enlever les head et les transformer selon le data.h
    int choix = 0;
    bool continu = true;

    Commande *List = choix_de_la_commande(nb_de_1);

    if (List == NULL){
        printf("Il n'y a aucune commande à traiter.\n");
        exit (1);
    }

    printf("La commande a pr�parer est la commande n�%d, elle est de priorit� %d", List->id, List->priorite);

    while (continu == true){
        printf("La commande a fini d'�tre trait� (1) \n");
        printf("La commande ne sera pas traiter tout de suite (2) \n");
        printf("Quelle est votre choix ? ");
        scanf("%d", &choix);

        if (choix == 1){
            (*total_livraison) += 1;          /*attention a l'utilisation des pointeur*/
            (*chiffre_d_affaire) += List->total;          /*attention a l'utilisation des pointeur*/

            if (List->priorite == 1) {
                (*nb_de_1)++;
            }
            else {
                *nb_de_1 = 0;
            }

            printf("La commande a �t� effectu�. \n");
            printf("Le chiffre d'affaire est : %.2f euros.\n", *chiffre_d_affaire);
            printf("Le nombre total de commande est : %d_n", *total_livraison);

            ecriture_fichier(List);

            defiler(List);
            continu = false;
        }
        else if (choix == 2){
            printf("La commande n'a pas �tait trait�. \n");
            continu = false;
        }
        else{
            printf("Votre choix n'existe pas \n");
        }
    }
}

int main(){
    int nb_de_1 = 0;
    int choix;
    int total_livraison = 0;
    float chiffre_d_affaire = 0;
    bool continuer = true;

    while (continuer == true){
        printf("Traiter une commande (1)\n");
        printf("Nombre total de livraison effectu�es (2)\n");
        printf("Chiffre d'affaire total g�n�r� (3)\n");
        printf("Quitter (4)\n");

        printf("Quelle est votre choix d'action : ");
        scanf("%d", &choix);

        if (choix == 1){
            traiter(&total_livraison, &chiffre_d_affaire, &nb_de_1);
        }
        else if (choix == 2){
            printf("Le nombre total de livraison est: %d.\n", total_livraison);
        }
        else if (choix == 3){
            printf("Le chiffre d'affaire g�n�r� est: %.2f euros. \n", chiffre_d_affaire);
        }
        else if (choix == 4){
            continuer = false;
        }
        else{
            printf("votre choix n'existe pas\n");
        }
    }
    return (0);
}
