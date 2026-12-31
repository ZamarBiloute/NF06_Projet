#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#include "data.h"
#include "stock.h"

Commande *commande = NULL;

void listcaracteristique();
void ajouteraupanier(int* tp,Produit** panier);
void validerpanier(int* tp,Produit** panier);
Commande* creerCommande(int id,const char* adresse, int priorite, Produit* listeProduits, int nbProduits);
void ajouter_Commande(Commande** tete, const char* adresse, int priorite, Produit* listeProduits, int nbProduits);
void retireraupanier(int* tp,Produit** panier);
void afficherpanier(int tp,Produit* panier);

void ajouteraupanier(int* tp,Produit** panier){
    char produit[50];
    int quantite,indices,indicep=-1,quantitedsp=0;
    bool continuer=1;
    while(continuer){//boucle permettant de gerer les saisies invalides de l'utilisateur
        printf("entrer l'article que vous souhaitez ajouter au panier   ");
        fgets(produit,50,stdin);
        produit[strcspn(produit,"\n")]='\0';
        for(int i=0;i<*tp;i++){//regarde si le produit est déjà dans le panier
            if (strncmp((*panier+i)->Nom,produit,50)==0){
                indicep=i;//sauvegarde l'indice du produit dans le panier
                quantitedsp=(*panier+i)->Quantite;//sauvegarde la quantite deja dans le panier
                break;
            }
        }
        for( unsigned int i=0;i<nb_produits;i++){
            if (strncmp((stock+i)->Nom,produit,50)==0){//cherche le produit dans la liste des produits
                if (stock[i].Quantite-quantitedsp==0){//Si le produit n'est plus disponible, l'action est abandonnée et le client revient au menu client
                    printf("Le produit n'est plus disponible\n\n");
                    return;
                }
                bool continuerbisbis=1;
                printf("En combien d'exemplaire le voulez vous?   ");
                while(continuerbisbis){//permet de gerer les erreurs de saisie de l'utilisateur (!si un nombre a virgule est rentree, il est pour le moment tronque)
                    continuerbisbis=!(scanf("%d",&quantite));
                    while(getchar()!='\n');
                    if (continuerbisbis==1 || quantite<=0){
                        printf("la saisie est invalide, veuillez rentrer un nombre    ");
                        continuerbisbis=1;                    }
                }
                if (quantite>stock[i].Quantite-quantitedsp && stock[i].Quantite!=-1){//regarde si la quantite demandee est superieur a celle disponible
                    bool continuer3=1;
                    char decision;
                    printf("la quantite maximal qu'il est possible d'ajouter est de %d. Souhaiter-vous ajouter cette quantitee maximal (taper 1) ou abandoner l'ajout ( taper 2)",stock[i].Quantite-quantitedsp);
                    while(continuer3){
                        scanf("%c",&decision);
                        while(getchar()!='\n');
                        if (decision=='1'){
                            quantite=stock[i].Quantite-quantitedsp;//met la quantite demande a la quantite maximal disponible
                            continuer3=0;
                        }
                        else if (decision=='2') {
                            printf("ajout abandonne\n\n");
                            return;
                        }
                        else {
                            printf("taper 1 pour continuer ou 2 pour abandonner    ");

                        }
                    }
                }
                indices=i;//sauvegarde l'indice du produit dans stock
                continuer=0;
                break;
            }
        }
        if (continuer==0){//si le produit a ete trouve dans le stock
            if (indicep==-1){//si le produit n'était pas dans le panier
                Produit* temp = realloc(*panier, sizeof(Produit)*(*tp+1));//agrandit le panier
                if (temp != NULL){//initialise le produit dans le panier a zero si l'aggrandissement a fonctionne
                    *panier = temp;
                    *tp=*tp+1;
                    indicep=*tp-1;
                    strcpy((*panier)[indicep].Nom, stock[indices].Nom);
                    strcpy((*panier)[indicep].Categorie, stock[indices].Categorie);
                    (*panier)[indicep].Prix = 0;
                    (*panier)[indicep].Quantite = 0;
                }
                else{//renvoie un message d'erreur si l'agrandissement a echoue
                    printf("impossible d'ajouter l'article\n");
                    return;
                }
            }
            (*panier)[indicep].Prix += quantite * stock[indices].Prix;//augmente la quantite et le prix dans le panier en fonction de la demande par l'utilisateur
            (*panier)[indicep].Quantite += quantite;
            printf("article ajouter avec succes\n\n");
        }
        else {//sinon, si le produit n'a pas ete trouve dans le stock
            char decision;
            bool continuerbis=1;
            printf("produit non trouvee, voulez vous reessayer?(o/n)");
            while (continuerbis){//boucle prermettant de gerer les erreurs de saisie de l'utilisateur
                scanf(" %c",&decision);
                while(getchar()!='\n');
                switch (decision){
                    case 'n':
                        printf("\naction abandonnee\n\n");
                        continuerbis=0;
                        continuer=0;
                        break;
                    case 'o':
                        continuerbis=0;
                        break;
                    default :
                        printf("veuillez repondre par 'o' ou 'n'");
                }
            
            }
        }
    }
}
void retireraupanier(int* tp,Produit** panier){
    if (*tp==0){
        printf("\nIl est impossible d'enlever des articles a un panier vide\n\n");
        return;
    }
    printf("Voici les articles actuellement présent dans le panier\n\n");
    afficherpanier(*tp,*panier);
    char produit[50];
    int quantite,indices;
    bool continuer=1;
    while(continuer){//boucle permettant de gerer les erreurs de saisie de l'utilisateur
        printf("entrer l'article que vous souhaitez retirer du panier   ");
        fgets(produit,50,stdin);
        produit[strcspn(produit,"\n")]='\0';
        for(int i=0;i<*tp;i++){
            if (strncmp((*panier+i)->Nom,produit,50)==0){//cherche le produit dans le panier
                bool continuerbisbis=1;
                printf("En combien d'exemplaire voulez vous le retirer?   ");
                while(continuerbisbis){//permet de gerer les erreurs de saisie de l'utilisateur (!si un nombre a virgule est rentree, il est pour le moment tronque)
                    continuerbisbis=!(scanf("%d",&quantite));
                    while(getchar()!='\n');
                    if (continuerbisbis==1 || quantite<=0){
                        printf("la saisie est invalide, veuillez rentrer un nombre    ");
                        continuerbisbis=1;                    }
                }
                if (quantite>(*panier)[i].Quantite){//regarde si la quantite a supprimer est superieur a celle presente dans le panier
                    bool continuer3=1;
                    char decision;
                    printf("la quantite dans le panier est de %d. Souhaiter-vous retirer cette quantitee (taper 1) ou abandoner le retrait ( taper 2)",(*panier)[i].Quantite);
                    while(continuer3){
                        scanf("%c",&decision);
                        while(getchar()!='\n');
                        if (decision=='1'){
                            quantite=(*panier)[i].Quantite;//met la quantite demande a la quantite maximal disponible
                            continuer3=0;
                        }
                        else if (decision=='2') {
                            printf("retrait abandonne\n\n");
                            return;
                        }
                        else {
                            printf("taper 1 pour continuer ou 2 pour abandonner    ");

                        }
                    }
                }
                indices=i;//sauvegarde l'indice du produit dans panier
                continuer=0;
                break;
            }
        }
        if (continuer==0){//si le produit a ete trouve dans le panier
            if (quantite==(*panier)[indices].Quantite){//si le produit est a enlever completement du panier
                (*panier)[indices] = (*panier)[*tp - 1];
                *tp-=1;
                if (*tp == 0) {//si le panier ne comportait qu'un seul element
                    free(*panier);
                    *panier = NULL;
                }
                else {
                    Produit* temp = realloc(*panier, *tp * sizeof(Produit));//modifie la taille du panier
                
                if (temp != NULL) {
                    *panier = temp;
                }
                else{
                    printf("le retrait a echoue");
                }}
            }
            else {//sinon, si le produit n'est que enleve partiellement du panier
                (*panier+indices)->Quantite-=quantite;
            }
            printf("article(s) enleve avec succes\n\n");
        }
        else {//sinon, si le produit n'a pas ete trouve dans le panier
            char decision;
            bool continuerbis=1;
            printf("produit non trouvee, voulez vous reessayer?(o/n)");
            while (continuerbis){//boucle permettant de gerer les erreurs de saisie de l'utilisateur
                scanf(" %c",&decision);
                while(getchar()!='\n');
                switch (decision){
                    case 'n':
                        printf("\naction abandonnee\n\n");
                        continuerbis=0;
                        continuer=0;
                        break;
                    case 'o':
                        continuerbis=0;
                        break;
                    default :
                        printf("veuillez repondre par 'o' ou 'n'");
                }
            
            }
        }
    }
}

void afficherpanier(int tp,Produit* panier){
    if (tp==0){
        printf("\nle panier est vide\n\n");
        return;
    }
    printf("\n\n");
    float total=0;
    for(int i=0;i<tp;i++){
        printf("nom : %s\ncategorie : %s\nprix a payer : %.2f euros\nquantite demandee : %d\n\n", panier[i].Nom,panier[i].Categorie,panier[i].Prix,panier[i].Quantite);
        total+=panier[i].Prix;
    }
    printf("total a payer : %.2f",total);
    printf("\n\n");
}

void listcaracteristique(){
    int indice;
    char produit[50];
    bool continuer=true;
    while(continuer){//boucle permettant de gerer les erreurs de saisie de l'utilisateur
        printf("entrer le produit dont vous souhaitez voire les caracteristiques   ");
        scanf("%s",produit);
        for(unsigned int i=0;i<nb_produits;i++){//on parcourt les stock
            if (strncmp((stock+i)->Nom,produit,50)==0){//si le produit est trouve dans les stockc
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
void validerpanier(int* tp,Produit** panier){
    if (*tp==0){
        printf("\nimpossible de valider une commande avec un panier vide\n\n");
        return;
    }
    int priorite;
    char adresse[100];
    bool continuer=1;
    printf("saisir le niveau de priorite pour la commande ( 1 = eleve, 2 = normal )    ");
    while (continuer){//boucle permettant de gerer les erreurs de saisie de l'utilisateur
        scanf("%d",&priorite);
        while(getchar()!='\n');
        if (priorite==1 || priorite==2){
            continuer=0;
        }
        else{
            printf("veuillez saisir 1 ou 2");
        }
    }
    printf("saisir l'adresse   ");
    bool continuerbis=1;
    while(continuerbis){//boucle permettant de gerer les erreurs de saisie de l'utilisateur
        fgets(adresse,100,stdin);
        adresse[strcspn(adresse,"\n")]='\0';
        if (strlen(adresse) == 0) {
            printf("L'adresse ne peut pas etre vide.\n");
        }
        else{
            continuerbis=0;
        }
    }
    for(int i=0;i<*tp;i++){//mise a jour des stocks
        for(unsigned int j=0;j<nb_produits;j++){
            if(strncmp((stock+j)->Nom,((*panier)+i)->Nom,50)==0){
                if ((stock+j)->Quantite!=-1){
                    (stock+j)->Quantite=(stock+j)->Quantite-((*panier)+i)->Quantite;
                }
            }
        }  
    }
    Produit* temp = realloc(*panier, sizeof(Produit)*(*tp+1));//agrandit le panier afin de mettre un dernier porduit de nom '\0' permettant de signaler la fin du panier 
    if (temp != NULL){
        *panier = temp;
        *tp=*tp+1;
        char fin[1]={'\0'};
        strcpy((*panier)[*tp-1].Nom,fin);
    }
    else{
        printf("la validation du panier a echoue");
        return;
    }
    ajouter_Commande(&commande, adresse, priorite, *panier , (*tp));//ajoute la commande au bout de la liste chainee
    free(*panier);//remet le panier et ces caracteristique a zero
    *panier=NULL;
    *tp=0;
}
// Fonction pour créer un nouveau maillon (Commande) avec ses produits
Commande* creerCommande(int id,const char* adresse, int priorite, Produit* listeProduits, int nbProduits) {
    Commande* nouvelle = (Commande*)malloc(sizeof(Commande));
    if (nouvelle == NULL) {
        printf("Erreur d'allocation memoire");
        exit(1);
    }
    nouvelle->id = id;
    strcpy(nouvelle->adresse, adresse);
    nouvelle->priorite = priorite;
    nouvelle->total = 0.0;
    nouvelle->next = NULL;

    // Allocation et copie des produits dans la commande
    if (nbProduits > 0 && listeProduits != NULL) {
        nouvelle->contenue = (Produit*)malloc(nbProduits * sizeof(Produit));
        if (nouvelle->contenue == NULL) {
            printf("Erreur d'allocation memoire pour les produits");
            exit(1);
        }
        for (int i = 0; i < nbProduits; i++) {
            nouvelle->contenue[i] = listeProduits[i];
            // On calcule le total automatiquement en fonction du prix et de la quantité
            nouvelle->total += listeProduits[i].Prix;
        }
    } else {
        nouvelle->contenue = NULL;
    }

    return nouvelle;
}

// Fonction pour ajouter une commande à la fin de la liste
void ajouter_Commande(Commande** tete,const char* adresse, int priorite, Produit* listeProduits, int nbProduits) {
    Commande* courant = *tete;
    int id=0;
    if (*tete!=NULL){
        while (courant->next != NULL) {
            courant = courant->next;
        }
        id=(courant->id)+1;
    }
    Commande* nouvelle = creerCommande(id,adresse, priorite, listeProduits, nbProduits);

    if (*tete == NULL) {
        *tete = nouvelle;
        return;
    }
    courant->next = nouvelle;
}
bool affichage_menu_client(int tp,Produit* panier){
    char decision;
    bool continuer=true;
    bool succes = true;
    char categorie[MAX_TAILLE];

    system("cls");
    printf("\n========== MENU CLIENT ==========\n");
    while(continuer){

        printf("voici les differentes actions que vous pouvez realiser:\n1 : afficher la liste des categories\n2 : afficher la liste des produits d'une certaine categorie\n3 : afficher les details d'un produit\n4 : afficher les details du panier\n5 : saisir un article a ajouter au panier\n6 : valider la commande\n7 : retirer un article du panier\n8 : revenir au menu d'acceuil ( votre panier sera perdu )\nq : Sauvegarder le stock et fermer le programme ( votre panier sera perdu )\n");
        printf("taper le chiffre associee a l'action que vous souhaitez realiser    ");
        scanf(" %c",&decision);
        while(getchar()!='\n');
        switch (decision){
            case '1':
                if(Afficher_Categories() == false){
                    printf("Impossible d'afficher les catégories. Une erreur a été rencontré.");
                }
                break;
            case '2':
                printf("\nSaisir le numero ou le nom de la catégorie que vous souhaiter consulter : ");
                if(fgets(categorie,MAX_TAILLE,stdin)){
                    if(Afficher_Produits_Categorie(categorie) == false){
                        fprintf(stderr, "Erreur lors de l'affichage des produits de la catégorie.\n");
                    };
                }
                break;
            case '3':
                listcaracteristique();
                break;
            case '4':
                afficherpanier(tp,panier);
                break;
            case '5':
                ajouteraupanier(&tp,&panier);
                break;
            case '6':
                validerpanier(&tp,&panier);
                break;
            case '7':
                retireraupanier(&tp,&panier);
                break;
            case '8':
                continuer = false;
                succes = true;
                break;
            case 'q':
                continuer = false;
                succes = false;
                break;
            default:
                printf("\naction non proposee\n\n");
                break;
        }
    }
    return succes;
}
