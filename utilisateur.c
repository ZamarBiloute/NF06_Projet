#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
typedef struct {
char nom[50];
char categorie[30];
float prix;
int stock;
} Produit;
void listecategories(Produit* stock,int t);
void listeproduit(Produit* stock,int t);
void listcaracteristique(Produit* stock,int t);
void menuprincipalclient(Produit* stock,int t,int tp,Produit* panier);
void ajouteraupanier(Produit* stock,int t,int* tp,Produit** panier);
//Juste pour tester je mes un main mais je l'enlèverai.
int main(){
    int t=3;
    Produit stock[]={{"Cerise","fruit",1.34,70},{"Pomme","fruit",1.78,50},{"Courge","legume",3,10}};
    int tp=0;
    Produit* panier=(Produit*)malloc(0);
    menuprincipalclient(stock,t,tp,panier);
    free(panier);
    return 0;
}

void listecategories(Produit* stock,int t){
    printf("\n\n");
    int numero=1;   //variable comptant le nombre de catégorie
    for(int i=0;i<t;i++){   //parcour la liste
        bool present=0;
        for(int j=0;j<i;j++){   //regarde si la catégorie n'a pas déjà été dite
            if (strncmp((stock+i)->categorie,(stock+j)->categorie,30)==0){  //regarde si les catégories sont identiques
                present=1;
                break;
            }
        }
        if (present==0){
            printf("categorie numero %d : %s\n",numero,(stock+i)->categorie);
            numero++;
        }
    }
    printf("\n\n");
    }

void listeproduit(Produit* stock,int t){
    bool dedans=0;
    while(true){
        char categorie[50];
        printf("\nentrer la categorie dont vous souhaitez voire les article   ");
        fgets(categorie,50,stdin);
        categorie[strcspn(categorie, "\n")] = '\0';
        printf("\n\n");
        for(int i=0;i<t;i++){
            if (strncmp((stock+i)->categorie,categorie,50)==0){
                printf("%s\n",(stock+i)->nom);
                dedans=1;
            }
        }
        if(dedans==1){
            printf("\n\n");
            return;
        }
        char decision;
        printf("article non trouvee, voulez vous reessayer?(o/n)");
        while (true){
            scanf(" %c",&decision);
            while(getchar()!='\n');
            if(decision=='n'){
                printf("\naction abandonnee\n\n");
                return;
            }
            if (decision=='o'){
                break;
            }
            printf("veuillez repondre par 'o' ou 'n'");
        }
    }
}

void ajouteraupanier(Produit* stock,int t,int* tp,Produit** panier){
    char produit[50];
    int quantite,indices,indicep;
    printf("entrer l'article que vous souhaitez ajouter au panier   ");
    fgets(produit,50,stdin);
    produit[strcspn(produit,"\n")]='\0';
    printf("En combien d'exemplaire le voulez vous?   ");
    scanf("%d",&quantite);
    for(int i=0;i<t;i++){
        if (strncmp((stock+i)->nom,produit,50)==0){
            if (quantite>stock[i].stock){
                int decision;
                printf("la quantite maximal qu'il est possible d'ajouter est de %d. Souhaiter-vous ajouter cette quantitee maximal (taper 1) ou abandoner l'ajout ( taper 2)",stock[i].stock);
                scanf("%d",&decision);
                if (decision==1){
                    quantite=stock[i].stock;
                }
                else{
                    printf("ajout abandonne\n");
                    return;
                }
            }
            indices=i;
            break;
        }
    
    }
    bool dedans=0;
    for(int i=0;i<*tp;i++){
        if (strncmp((*panier+i)->nom,produit,50)==0){
            indicep=i;
            dedans=1;
            break;
        }
    }
    if (dedans==0){
        Produit* temp = realloc(*panier, sizeof(Produit)*(*tp+1));
        if (temp != NULL){
            *panier = temp;
            *tp=*tp+1;
            indicep=*tp-1;
            strcpy((*panier)[indicep].nom, stock[indices].nom);
            strcpy((*panier)[indicep].categorie, stock[indices].categorie);
            (*panier)[indicep].prix = 0;
            (*panier)[indicep].stock = 0;
        }
        else{
            printf("impossible d'ajouter l'article\n");
            return;
        }
    }
    (*panier)[indicep].prix += quantite * stock[indices].prix;
    (*panier)[indicep].stock += quantite;
    stock[indices].stock=stock[indices].stock-quantite;
    printf("article ajouter avec succes\n\n");
}

void afficherpanier(int tp,Produit* panier){
    if (tp==0){
        printf("\nle panier est vide\n\n");
        return;
    }
    printf("\n\n");
    float total=0;
    for(int i=0;i<tp;i++){
        printf("nom : %s\ncategorie : %s\nprix a payer : %.2f euros\nquantite demandee : %d\n\n", panier[i].nom,panier[i].categorie,panier[i].prix,panier[i].stock);
        total+=panier[i].prix;
    }
    printf("total a payer : %.2f",total);
    printf("\n\n");
}

void listcaracteristique(Produit* stock,int t){
    int indice;
    char produit[50];
    printf("entrer le produit dont vous souhaitez voire les caracteristiques   ");
    scanf("%s",produit);
    for(int i=0;i<t;i++){
        if (strncmp((stock+i)->nom,produit,50)==0){
            indice=i;
            break;
        }
    }
    printf("\n\n");
    printf("nom : %s\ncategorie : %s\nprix : %.2f euros\nquantite disponible : %d", stock[indice].nom,stock[indice].categorie,stock[indice].prix,stock[indice].stock);
    printf("\n\n");
}

void menuprincipalclient(Produit* stock,int t,int tp,Produit* panier){
    char decision;
    while(1){

        printf("voici les differentes actions que vous pouvez realiser:\n1 : afficher la liste des categories\n2 : afficher la liste des produits d'une certaine categorie\n3 : afficher les details d'un produit\n4 : afficher les details du panier\n5 : saisir un article a ajouter au panier\n6 : revenir au menu d'acceuil\n7 : fermer le programme\n");
        printf("taper le chiffre associee a l'action que vous souhaitez realiser    ");
        scanf(" %c",&decision);
        while(getchar()!='\n');
        if (decision=='1'){
            listecategories(stock,t);
            continue;
        }
        else if (decision=='2'){
            listeproduit(stock,t);
            continue;
        }
        else if (decision=='3'){
            listcaracteristique(stock,t);
            continue;
        }
        else if (decision=='4'){
            afficherpanier(tp,panier);
            continue;
        }
        else if (decision=='5'){
            ajouteraupanier(stock,t,&tp,&panier);
            continue;
        }
        else if (decision=='6'){
            break;
        }
        printf("\naction non proposee\n\n");
    }
}
