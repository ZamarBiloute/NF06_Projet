/*********************************************
Liste des bibliothèques standard du language C
**********************************************/
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <conio.h>


/*********************************************
Liste des bibliothèques application
**********************************************/
#include "stock.h"
#include "menu.h"

// void listcaracteristique(Produit* stock,int t);
// void ajouteraupanier(Produit* stock,int t,int* tp,Produit** panier);

// void ajouteraupanier(Produit* stock,int t,int* tp,Produit** panier){
//     char produit[50];
//     int quantite,indices,indicep;
//     printf("entrer l'article que vous souhaitez ajouter au panier   ");
//     fgets(produit,50,stdin);
//     produit[strcspn(produit,"\n")]='\0';
//     printf("En combien d'exemplaire le voulez vous?   ");//voire probleme ici ca fonctionne pas
//     scanf("%d",&quantite);
//     for(int i=0;i<t;i++){
//         if (strncmp((stock+i)->Nom,produit,50)==0){
//             if (quantite>stock[i].Quantite){
//                 int decision;
//                 printf("la quantite maximal qu'il est possible d'ajouter est de %d. Souhaiter-vous ajouter cette quantitee maximal (taper 1) ou abandoner l'ajout ( taper 2)",stock[i].Quantite);
//                 scanf("%d",&decision);
//                 if (decision==1){
//                     quantite=stock[i].Quantite;
//                 }
//                 else{
//                     printf("ajout abandonne\n");
//                     return;
//                 }
//             }
//             indices=i;
//             break;
//         }
    
//     }
//     bool dedans=0;
//     for(int i=0;i<*tp;i++){
//         if (strncmp((*panier+i)->Nom,produit,50)==0){
//             indicep=i;
//             dedans=1;
//             break;
//         }
//     }
//     if (dedans==0){
//         Produit* temp = realloc(*panier, sizeof(Produit)*(*tp+1));
//         if (temp != NULL){
//             *panier = temp;
//             *tp=*tp+1;
//             indicep=*tp-1;
//             strcpy((*panier)[indicep].Nom, stock[indices].Nom);
//             strcpy((*panier)[indicep].Categorie, stock[indices].Categorie);
//             (*panier)[indicep].Prix = 0;
//             (*panier)[indicep].Quantite = 0;
//         }
//         else{
//             printf("impossible d'ajouter l'article\n");
//             return;
//         }
//     }
//     (*panier)[indicep].Prix += quantite * stock[indices].Prix;
//     (*panier)[indicep].Quantite += quantite;
//     stock[indices].Quantite=stock[indices].Quantite-quantite;
//     printf("article ajouter avec succes\n\n");
// }

// void afficherpanier(int tp,Produit* panier){
//     if (tp==0){
//         printf("\nle panier est vide\n\n");
//         return;
//     }
//     printf("\n\n");
//     float total=0;
//     for(int i=0;i<tp;i++){
//         printf("nom : %s\ncategorie : %s\nprix a payer : %.2f euros\nquantite demandee : %d\n\n", panier[i].Nom,panier[i].Categorie,panier[i].Prix,panier[i].Quantite);
//         total+=panier[i].Prix;
//     }
//     printf("total a payer : %.2f",total);
//     printf("\n\n");
// }

// void listcaracteristique(Produit* stock,int t){
//     int indice;
//     char produit[50];
//     printf("entrer le produit dont vous souhaitez voire les caracteristiques   ");
//     scanf("%s",produit);
//     for(int i=0;i<t;i++){
//         if (strncmp((stock+i)->Nom,produit,50)==0){
//             indice=i;
//             break;
//         }
//     }
//     printf("\n\n");
//     printf("nom : %s\ncategorie : %s\nprix : %.2f euros\nquantite disponible : %d", stock[indice].Nom,stock[indice].Categorie,stock[indice].Prix,stock[indice].Quantite);
//     printf("\n\n");
// }

void affichage_menu_client( void ){
    char decision;
    bool continuer=true;
    unsigned int numero_categorie = 0;

    while(continuer){
        system("cls");
        printf(MENU_CLIENT_0);
        printf(MENU_CLIENT_1);
        printf(MENU_CLIENT_2);
        printf(MENU_CLIENT_3);
        printf(MENU_CLIENT_4);
        printf(MENU_CLIENT_5);
        printf(MENU_CLIENT_6);
        printf(MENU_CLIENT_7);
        printf(MENU_CLIENT_8);

        decision = getch();
        switch (decision)
        {
          case '1':
          {
            Afficher_Categories();
            printf(TXT_LISTE_CATEGORIE_0);
            getchar();
          } break;

          case '2':
          {
            printf("\n" TXT_LISTE_PRODUIT_0);

            if (scanf("%d", &numero_categorie) == 1) {
              while (getchar() != '\n'); // Vide le '\n' restant
              Afficher_Produits_Categorie(numero_categorie);
              printf(TXT_LISTE_PRODUIT_1);
              getchar();
            } else {
              while (getchar() != '\n'); // Vide les lettres invalides
              printf(TXT_LISTE_PRODUIT_2);
            }

          } break;

          case '3':
          {
            // listcaracteristique(stock,t);
          } break;

          case '4':
          {
            // afficherpanier(tp,panier);
          } break;

          case '5':
          {
            // ajouteraupanier(stock,t,&tp,&panier);
          } break;

          case '6':
          {
            continuer=false;
          } break;
        }
    }
}
