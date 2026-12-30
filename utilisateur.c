#include "data.h"

void listecategories(Produit* stock);
void listeproduit(Produit* stock);
void listcaracteristique(Produit* stock);
void menuprincipalclient(Produit* stock,int tp,Produit* panier);
void ajouteraupanier(Produit* stock,int* tp,Produit** panier);
void validerpanier(Produit* stock,int* tp,Produit** panier);
Commande* creerCommande(int id,const char* adresse, int priorite, Produit* listeProduits, int nbProduits);
void ajouterCommande(Commande** tete, const char* adresse, int priorite, Produit* listeProduits, int nbProduits);
void retireraupanier(Produit* stock,int* tp,Produit** panier);
void afficherpanier(int tp,Produit* panier);
//Juste pour tester je mes un main mais je l'enlèverai.
unsigned int t = 4;
Commande *commande = NULL;
int main(){
    Produit stock[]={{"fruit","Cerise",1.34,70},{"fruit","Pomme",1.78,50},{"legume","Courge",3,10},{"legume","Courgette",2,-1}};
    int tp=0;
    Produit* panier=(Produit*)malloc(0);
    menuprincipalclient(stock,tp,panier);
    free(panier);
    return 0;
}

void listecategories(Produit* stock){
    printf("\n\n");
    int numero=1;   //variable comptant le nombre de catégorie
    for(int i=0;i<t;i++){   //parcour la liste
        bool present=0;
        for(int j=0;j<i;j++){   //regarde si la catégorie n'a pas déjà été dite
            if (strncmp((stock+i)->Categorie,(stock+j)->Categorie,30)==0){  //regarde si les catégories sont identiques
                present=1;
                break;
            }
        }
        if (present==0){
            printf("categorie numero %d : %s\n",numero,(stock+i)->Categorie);
            numero++;
        }
    }
    printf("\n\n");
    }

void listeproduit(Produit* stock){
    bool continuer=1;
    while(continuer){
        char categorie[50];
        continuer=0;//le produit n'est pas encore trouve
        printf("\nentrer la categorie dont vous souhaitez voire les article   ");
        fgets(categorie,50,stdin);
        categorie[strcspn(categorie, "\n")] = '\0';
        printf("\n\n");
        for(int i=0;i<t;i++){
            if (strncmp((stock+i)->Categorie,categorie,50)==0){
                printf("%s\n",(stock+i)->Nom);
                continuer=1;//on indique que le produit est trouve
            }
        }
        if(continuer==1){
            printf("\n\n");
            return;
        }
        char decision;
        bool continuerbis=1;
        printf("categorie non trouvee, voulez vous reessayer?(o/n)");
        while (continuerbis){
            scanf(" %c",&decision);
            while(getchar()!='\n');
            switch (decision){
                case 'n':
                    printf("\naction abandonnee\n\n");
                    continuerbis=0;
                    break;
                case 'o':
                    continuer=1;
                    continuerbis=0;
                     break;
                default :
                    printf("veuillez repondre par 'o' ou 'n'");
            }
            
        }
    }
}

void ajouteraupanier(Produit* stock,int* tp,Produit** panier){
    char produit[50];
    int quantite,indices,indicep=-1,quantitedsp=0;
    bool continuer=1;
    while(continuer){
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
        for(int i=0;i<t;i++){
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
        if (continuer==0){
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
        else {
            char decision;
            bool continuerbis=1;
            printf("produit non trouvee, voulez vous reessayer?(o/n)");
            while (continuerbis){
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
void retireraupanier(Produit* stock,int* tp,Produit** panier){
    if (*tp==0){
        printf("\nIl est impossible d'enlever des articles a un panier vide\n\n");
        return;
    }
    printf("Voici les articles actuellement présent dans le panier\n\n");
    afficherpanier(*tp,*panier);
    char produit[50];
    int quantite,indices;
    bool continuer=1;
    while(continuer){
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
        if (continuer==0){
            if (quantite==(*panier)[indices].Quantite){//si le produit est a enlever completement du panier
                (*panier)[indices] = (*panier)[*tp - 1];
                *tp-=1;
                if (*tp == 0) {
                    free(*panier);
                    *panier = NULL;
                }
                else {
                    Produit* temp = realloc(*panier, *tp * sizeof(Produit));
                
                if (temp != NULL) {
                    *panier = temp;
                }
                else{
                    printf("le retrait a echoue");
                }}
            }
            else {
                (*panier+indices)->Quantite-=quantite;
            }
            printf("article(s) enleve avec succes\n\n");
        }
        else {
            char decision;
            bool continuerbis=1;
            printf("produit non trouvee, voulez vous reessayer?(o/n)");
            while (continuerbis){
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

void listcaracteristique(Produit* stock){
    int indice;
    char produit[50];
    printf("entrer le produit dont vous souhaitez voire les caracteristiques   ");
    scanf("%s",produit);
    for(int i=0;i<t;i++){
        if (strncmp((stock+i)->Nom,produit,50)==0){
            indice=i;
            break;
        }
    }
    printf("\n\n");
    printf("nom : %s\ncategorie : %s\nprix : %.2f euros\nquantite disponible : %d", stock[indice].Nom,stock[indice].Categorie,stock[indice].Prix,stock[indice].Quantite);
    printf("\n\n");
}
void validerpanier(Produit* stock,int* tp,Produit** panier){
    if (*tp==0){
        printf("\nimpossible de valider une commande avec un panier vide\n\n");
        return;
    }
    int priorite;
    char adresse[100];
    bool continuer=1;
    printf("saisir le niveau de priorite pour la commande ( 1 = eleve, 2 = normal )    ");
    while (continuer){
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
    while(continuerbis){// Est ce que on doit ameliorer la saisie de l'adresse avec par exemple plusieur caté ville rue numéro code postal...?
        fgets(adresse,100,stdin);
        adresse[strcspn(adresse,"\n")]='\0';
        if (strlen(adresse) == 0) {
            printf("L'adresse ne peut pas etre vide.\n");
        }
        else{
            continuerbis=0;
        }
    }
    for(int i=0;i<*tp;i++){
        for(int j=0;j<t;j++){
            if(strncmp((stock+j)->Nom,((*panier)+i)->Nom,50)==0){
                if ((stock+j)->Quantite!=-1){
                    (stock+j)->Quantite=(stock+j)->Quantite-((*panier)+i)->Quantite;
                }
            }
        }  
    }
    Produit* temp = realloc(*panier, sizeof(Produit)*(*tp+1));//agrandit le panier afin de mettre une fin permettant de signaler la fin du panier 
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
    ajouterCommande(&commande, adresse, priorite, *panier , (*tp));//faire le id
    free(*panier);
    *panier=NULL;
    *tp=0;
}
// Fonction pour créer un nouveau maillon (Commande) avec ses produits
Commande* creerCommande(int id,const char* adresse, int priorite, Produit* listeProduits, int nbProduits) {
    Commande* nouvelle = (Commande*)malloc(sizeof(Commande));
    if (nouvelle == NULL) {
        printf("Erreur d'allocation memoire");//perror?
        exit(1);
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
            printf("Erreur d'allocation memoire pour les produits");
            exit(1);
        }
        for (int i = 0; i < nbProduits; i++) {
            nouvelle->contenue[i] = listeProduits[i];
            // On calcule le total automatiquement en fonction du prix et de la quantité
            nouvelle->total += listeProduits[i].Quantite;
        }
    } else {
        nouvelle->contenue = NULL;
    }

    return nouvelle;
}

// Fonction pour ajouter une commande à la fin de la liste
void ajouterCommande(Commande** tete,const char* adresse, int priorite, Produit* listeProduits, int nbProduits) {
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
void menuprincipalclient(Produit* stock,int tp,Produit* panier){
    char decision;
    bool continuer=true;
    printf("\n========== MENU CLIENT ==========\n");
    while(continuer){

        printf("voici les differentes actions que vous pouvez realiser:\n1 : afficher la liste des categories\n2 : afficher la liste des produits d'une certaine categorie\n3 : afficher les details d'un produit\n4 : afficher les details du panier\n5 : saisir un article a ajouter au panier\n6 : valider la commande\n7 : retirer un article du panier\n8 : revenir au menu d'acceuil ( votre panier sera perdu )\nq : fermer le programme ( votre panier sera perdu )\n");
        printf("taper le chiffre associee a l'action que vous souhaitez realiser    ");
        scanf(" %c",&decision);
        while(getchar()!='\n');
        switch (decision){
            case '1':
                listecategories(stock);
                break;
            case '2':
                listeproduit(stock);
                break;
            case '3':
                listcaracteristique(stock);
                break;
            case '4':
                afficherpanier(tp,panier);
                break;
            case '5':
                ajouteraupanier(stock,&tp,&panier);
                break;
            case '6':
                validerpanier(stock,&tp,&panier);
                break;
            case '7':
                retireraupanier(stock,&tp,&panier);
                break;
            case '8':
                continuer=false;
                break;//retourner true
            case 'q':
            ///enregistrement des donnée à gérer 
                exit(0);//retourner false
            default:
                printf("\naction non proposee\n\n");
        }
    }
}
