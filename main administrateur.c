// point h ??

typedef struct {
    char nom[50];
    char categorie[30];
    float prix;
    int stock;
} Produit;      //pas utile ??

typedef struct Commande {               /*pas de contenu de la commande*/
    int id;
    char adresse[100];
    float total;
    int priorite; // 1 = élevée, 2 = normale
    struct Commande* next;
} Commande;


Commande* enfiler(int id, char adresse[100], float total, int priorite){
    Commande *pNew;
    pNew = (Commande*)malloc(sizeof(Commande));
    if (pNew == NULL){
        printf("L'alocation dynamique de mémoire a échoué");
        exit(1);
    }
    pNew->id = id;
    pNew->adresse = adresse;
    pNew->total = total;
    pNew->priorite = priorite;
    return pNew;
}

/*pas un void*/
void defiler(Commande *head){
    Commande *ptr = head;
    head = head->next;
    free(ptr);
    return head
}


Command* choix_de_la_commande(Command *head, int *nb_de_1){     //attention à l'utilisation des poitneurs
    int nb_prio = head->priorite;

    if (nb_1<2){
        if (nb_prio == 1){
            nb_de_1 +=1;
            return (head);
        }
        else{       // !!!!! si il n'y a que des priorité 1 il va y avoir une erreur
            return (choix_de_la_commande(head->next, nb_de_1));
        }
    }
    if (nb_1 == 2){
        if (nb_prio == 2){
            nb_de_1 = 0;
            return (head);
        }
        else{       // !!!!! si il n'y a que des priorité 2
            return (choix_de_la_commande(head->next, nb_de_1));
        }
    }       // !!!!!!!!!!manque un return , vérif tout les cas et faire un cas de sécurité
}


Command* traiter(Command *head, int *total_livraison, int *chiffre_d_affaire){
    choix = 0;

    List = choix_de_la_commande(head);

    printf("La commande a préparer est la commande n°%d, elle est de priorité %d", &List->id, &List->priorite);



    while (continu == True){
        printf("La commande a fini d'être traité (1) \n");
        printf("La commande ne sera pas traiter tout de suite (2) \n");
        printf("Quelle est votre choix ? ");
        scanf(%d, &choix)

        if (choix == 1){
            &total_livraison += 1;          /*attention a l'utilisation des pointeur*/
            &chiffre_d_affaire += List->total;          /*attention a l'utilisation des pointeur*/

            pritntf("La commande a été effectué. \n")
            printf("Le chiffre d'affaire est : %d", &chiffre_d_affaire);
            rintf("Le nombre total de commande est : %d", &total_livraison);
            defiler();///////////////////// c'est pas défiler (recoder) car si ce n'est pas le head il va y avoir un problème (algorithme de tri dans le choix ou défiler correctement)
            continu = False;
        }
        else if (choix == 2){
            printf("La commande n'a pas était traité. \n")
            continu = False;
        }
        else{
            printf("Votre choix n'existe pas \n")
        }
    }

    return (List);
}       /// ecrire dans un document qui est créer par la date du jour, avec l'addresse....


int main(){
    int choix;
    int total_livraison = 0;
    int chiffre_d_affaire = 0;
    continuer = True;
    int nb_de_priorite_1_passer = 0;

    Commande* head; ////////donner par les code précédent
    /*
    Commande* head1 = NULL;
    Commande* head2 = NULL;*/



    while (continuer == True){
        printf("Traiter une commande (1)\n");
        printf("Nombre total de livraison effectuées (2)\n");
        printf("Chiffre d'affaire total généré (3)\n");
        printf("Quitter (4)\n");
        printf("Quelle est votre choix d'action : ");
        scanf(%d, &choix);

        if (choix == 1){
            /* créer une liste qui repond à l'orde de priorité*/    // deja gérer par les choix
            traiter(head, &total_livraison, &chiffre_d_affaire);            /*pas de retour au debut du main */     // bon ?
            //gerer la gestion du remplissage de document
        }
        if (choix == 2){
            printf("Le nombre total de livraison est: %d", &total_livraison);
        }
        if (choix == 3){
            printf("Le chiffre d'affaire généré est: %d", &chiffre_d_affaire);
        }
        if (choix == 4){
            continuer = False;
        }
        else{
            printf("votre choix n'existe pas\n")
        }
    }
}
