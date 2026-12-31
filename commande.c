/*********************************************
Liste des bibliothèques standard du language C
**********************************************/
#include <stdio.h>
#include <stdbool.h>



/*********************************************
Liste des bibliothèques application
**********************************************/
#include "data.h"

// void ajouteraupanier(Produit* stock,int t,int* tp,Produit** panier);

// void ajouteraupanier(int* tp,Produit** panier){
//     char produit[50];
//     int quantite,indices,indicep;
//     printf("entrer l'article que vous souhaitez ajouter au panier   ");
//     fgets(produit,50,stdin);
//     produit[strcspn(produit,"\n")]='\0';
//     printf("En combien d'exemplaire le voulez vous?   ");//voire probleme ici ca fonctionne pas
//     scanf("%d",&quantite);
//     for(int i=0;i<nb_produits;i++){
//         if (strncmp((stock[i].Nom,produit,50)==0){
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