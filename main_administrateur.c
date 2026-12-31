#include "data.h"
Commande *commande = NULL;

/*debut du test*/
// Fonction utilitaire pour créer facilement un Produit
Produit creerProduit(const char* cat, const char* nom, float prix, int qte) {
    Produit p;
    strcpy(p.Categorie, cat);
    strcpy(p.Nom, nom);
    p.Prix = prix;
    p.Quantite = qte;
    return p;
}

// Fonction pour créer un nouveau maillon (Commande) avec ses produits
Commande* creerCommande(int id, const char* adresse, int priorite, Produit* listeProduits, int nbProduits) {
    Commande* nouvelle = (Commande*)malloc(sizeof(Commande));
    if (nouvelle == NULL) {
        perror("Erreur d'allocation memoire");
        exit(EXIT_FAILURE);
    }
    nouvelle->id = id;
    strcpy(nouvelle->adresse, adresse);
    nouvelle->priorite = priorite;
 /*   nouvelle->nb_produits = nbProduits;*/
    nouvelle->total = 0.0;
    nouvelle->next = NULL;

    // Allocation et copie des produits dans la commande
    if (nbProduits > 0 && listeProduits != NULL) {
        nouvelle->contenue = (Produit*)malloc(nbProduits * sizeof(Produit));
        if (nouvelle->contenue == NULL) {
            perror("Erreur d'allocation memoire pour les produits");
            exit(EXIT_FAILURE);
        }
        for (int i = 0; i < nbProduits; i++) {
            nouvelle->contenue[i] = listeProduits[i];
            // On calcule le total automatiquement en fonction du prix et de la quantité
            nouvelle->total += listeProduits[i].Prix * listeProduits[i].Quantite;
        }
    } else {
        nouvelle->contenue = NULL;
    }

    return nouvelle;
}

// Fonction pour ajouter une commande à la fin de la liste
void ajouterCommande(Commande** tete, int id, const char* adresse, int priorite, Produit* listeProduits, int nbProduits) {
    Commande* nouvelle = creerCommande(id, adresse, priorite, listeProduits, nbProduits);

    if (*tete == NULL) {
        *tete = nouvelle;
        return;
    }

    Commande* courant = *tete;
    while (courant->next != NULL) {
        courant = courant->next;
    }
    courant->next = nouvelle;
}

// Fonction pour libérer toute la mémoire (produits + commandes)
void libererListe(Commande* tete) {
    Commande* courant = tete;
    while (courant != NULL) {
        Commande* temp = courant;
        courant = courant->next;

        // IMPORTANT : libérer le tableau de produits avant de libérer la commande !
        if (temp->contenue != NULL) {
            free(temp->contenue);
        }
        free(temp);
    }
}
/*fin du test */



// Fonction pour créer un nouveau maillon (Commande) avec ses produits
void enqueue(Commande** tete, const char* adresse, int priorite, Produit *contenue, int id, float total) {
    Commande* nouvelle = (Commande*)malloc(sizeof(Commande));
    if (nouvelle == NULL) {
        printf("Erreur d'allocation memoire");
        exit(1);
    }
    nouvelle->id = id;
    strcpy(nouvelle->adresse, adresse);
    nouvelle->priorite = priorite;
    nouvelle->total = total;
    nouvelle->next = NULL;
    nouvelle->contenue = contenue;

    if (*tete == NULL) {
        *tete = nouvelle;
        return;
    }

    Commande* courant = *tete;
    while (courant->next != NULL) {
        courant = courant->next;
    }
    courant->next = nouvelle;
}


void dequeue(Commande *a_supprimer){
    Commande **courant = &commande;

    while (*courant != NULL && *courant != a_supprimer){
        courant = &((*courant)->next);
    }

    if (*courant != NULL){
        *courant = a_supprimer->next;
        free(a_supprimer);
    }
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

    printf("\nL'ecriture dans le document a reussi.\n");
}

void afficherListe(Commande* tete) {
    Commande* courant = tete;
        printf("\n==================================================\n");
        printf("ID: %d | Adresse: %s | Priorite: %d | Total: %.2f EUR\n",
               courant->id, courant->adresse, courant->priorite, courant->total);

        for (size_t i = 0; courant->contenue[i].Nom[0] != '\0'; i++) {
            printf("  - [%s] %s : %.2f EUR | Quantite: %d\n",
                courant->contenue[i].Categorie,
                courant->contenue[i].Nom,
                    courant->contenue[i].Prix,
                       courant->contenue[i].Quantite);
        }
    printf("\n==================================================\n");
}

void traiter(int *total_livraison, float *chiffre_d_affaire, int *nb_de_1){ // pouvoir enlever les head et les transformer selon le data.h
    int choix = 0;
    bool continu = true;

    Commande *ptr = commande;

    Commande *List1 = NULL;
    Commande *List2 = NULL;
    Commande *Courant = NULL;

    int priorite_necessaire;

    while (ptr != NULL){
        if (ptr->priorite == 1){
            enqueue(&List1, ptr->adresse, ptr->priorite, ptr->contenue, ptr->id, ptr->total);
        }
        else if (ptr->priorite == 2){
            enqueue(&List2, ptr->adresse, ptr->priorite, ptr->contenue, ptr->id, ptr->total);
        }
        ptr = ptr->next;
    }

    if (*nb_de_1 < 2) {
        priorite_necessaire = 1;
    }
    else {
        priorite_necessaire = 2;
        nb_de_1 = 0;
    }

    if (priorite_necessaire == 1){
        if (List1 != NULL){
            Courant = List1;
        }
        else if (List1 == NULL){
            Courant = List2;
            priorite_necessaire = 2;
        }
    }
    else {
        if (List2 != NULL){
            Courant = List2;
        }
        else if (List2 == NULL){
            Courant = List1;
            priorite_necessaire = 1;
        }
    }

    if (Courant == NULL){
        printf("\nil n'y a aucune commande a traiter.\n");
        exit (1);
    }

    printf("\nLa commande a preparer est la commande numero %d, elle est de priorite %d\n", Courant->id, Courant->priorite);

    while (continu == true){
        printf("\n1: Afficher le contenu de la commande \n");
        printf("2: La commande a fini d'etre traitee \n");
        printf("3: La commande ne sera pas traitee tout de suite \n");
        printf("4: Quel est votre choix ? ");
        scanf("%d", &choix);


        if (choix == 1){
            afficherListe(Courant);
        }
        else if (choix == 2){
            (*total_livraison) += 1;
            (*chiffre_d_affaire) += Courant->total;

            if (Courant->priorite == 1) {
                (*nb_de_1)++;
            }
            else {
                *nb_de_1 = 0;
            }

            printf("\nLa commande a ete effectuee. \n");
            printf("Le chiffre d'affaire est : %.2f euros.\n", *chiffre_d_affaire);
            printf("Le nombre total de commandes est : %d \n", *total_livraison);

            ecriture_fichier(Courant);

            dequeue(Courant);
            continu = false;
        }
        else if (choix == 3){
            printf("\nLa commande n'a pas ete traitee. \n");
            continu = false;
        }
        else{
            printf("\n Votre choix n'existe pas \n");
        }
    }
}

int main(){

    int nb_de_1 = 0;
    char choix;
    int total_livraison = 0;
    float chiffre_d_affaire = 0;
    bool continuer = true;

    // --- Préparation des produits pour la commande 1 ---
    Produit prodCmd1[2];
    prodCmd1[0] = creerProduit("Alimentation", "Pizza Reine", 12.50, 2);
    prodCmd1[1] = creerProduit("Boisson", "Coca-Cola 1.5L", 3.00, 1);
    ajouterCommande(&commande, 1, "10 rue de Paris", 1, prodCmd1, 2);

    // --- Préparation des produits pour la commande 2 ---
    Produit prodCmd2[3];
    prodCmd2[0] = creerProduit("Informatique", "Souris sans fil", 25.00, 1);
    prodCmd2[1] = creerProduit("Informatique", "Clavier mecanique", 80.00, 1);
    prodCmd2[2] = creerProduit("Accessoire", "Tapis de souris", 15.00, 1);
    ajouterCommande(&commande, 2, "22 avenue Victor Hugo", 1, prodCmd2, 3);

    // --- Préparation des produits pour la commande 3 ---
    Produit prodCmd3[1];
    prodCmd3[0] = creerProduit("Livre", "Le Petit Prince", 19.90, 1);
    ajouterCommande(&commande, 3, "5 rue des Lilas", 2, prodCmd3, 1);

    // Vérification de l'affichage
    printf("--- Liste des commandes de test ---\n");
    afficherListe(commande);

    while (continuer == true){
        printf("\n========== MENU ADMINISTRATEUR ==========\n");
        printf("1: Traiter une commande \n");
        printf("2: Nombre total de livraisons effectuees \n");
        printf("3: Chiffre d'affaire total genere \n");
        printf("4: revenir au menu d'acceuil\n");
        printf("q : fermer le programme\n");


        printf("Quel est votre choix d'action : ");
        scanf("%c", &choix);

        if (choix == '1'){
            if (commande == NULL){
                printf("\nIl n'y a pas de commande a traiter\n");
            }
            else{
                traiter(&total_livraison, &chiffre_d_affaire, &nb_de_1);
            }
        }
        else if (choix == '2'){
            printf("\nLe nombre total de livraisons est: %d.\n", total_livraison);
        }
        else if (choix == '3'){
            printf("\nLe chiffre d'affaire genere est: %.2f euros. \n", chiffre_d_affaire);
        }
        else if (choix == '4'){
            return true;
        }
        else if (choix == 'q'){
            return false;
        }
        else{
            printf("\nVotre choix n'existe pas\n");
        }
    }
    return (0);
}
