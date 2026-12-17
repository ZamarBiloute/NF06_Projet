#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>
#include <stdbool.h>
#include "data.h"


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
    return pNew;
}

/*pas un void*/
void defiler(Commande *head){
    Commande *ptr = head;
    head = head->next;
    free(ptr);
    return head
}


Commande* choix_de_la_commande(Commande *head, int *nb_de_1){     //attention � l'utilisation des poitneurs
    int nb_prio = head->priorite;

    if (nb_1<2){
        if (nb_prio == 1){
            nb_de_1 +=1;
            return (head);
        }
        else{       // !!!!! si il n'y a que des priorit� 1 il va y avoir une erreur
            return (choix_de_la_commande(head->next, nb_de_1));
        }
    }
    if (nb_1 == 2){
        if (nb_prio == 2){
            nb_de_1 = 0;
            return (head);
        }
        else{       // !!!!! si il n'y a que des priorit� 2
            return (choix_de_la_commande(head->next, nb_de_1));
        }
    }       // !!!!!!!!!!manque un return , v�rif tout les cas et faire un cas de s�curit�
}


Commande* traiter(Commande *head, int *total_livraison, int *chiffre_d_affaire){
    int choix = 0;
    bool continu = true;

    Commande *List = choix_de_la_commande(head);

    printf("La commande a pr�parer est la commande n�%d, elle est de priorit� %d", &List->id, &List->priorite);



    while (continu == true){
        printf("La commande a fini d'�tre trait� (1) \n");
        printf("La commande ne sera pas traiter tout de suite (2) \n");
        printf("Quelle est votre choix ? ");
        scanf("%d", &choix);

        if (choix == 1){
            &total_livraison += 1;          /*attention a l'utilisation des pointeur*/
            &chiffre_d_affaire += List->total;          /*attention a l'utilisation des pointeur*/

            pritntf("La commande a �t� effectu�. \n");
            printf("Le chiffre d'affaire est : %d", &chiffre_d_affaire);
            rintf("Le nombre total de commande est : %d", &total_livraison);
            defiler();///////////////////// c'est pas d�filer (recoder) car si ce n'est pas le head il va y avoir un probl�me (algorithme de tri dans le choix ou d�filer correctement)
            continu = false;
        }
        else if (choix == 2){
            printf("La commande n'a pas �tait trait�. \n");
            continu = false;
        }
        else{
            printf("Votre choix n'existe pas \n")
        }
    }

    return (List);
}       /// ecrire dans un document qui est cr�er par la date du jour, avec l'addresse....


int main(){
    int choix;
    int total_livraison = 0;
    int chiffre_d_affaire = 0;
    bool continuer = true;
    int nb_de_priorite_1_passer = 0;

    Commande* head; ////////donner par les code pr�c�dent
    /*
    Commande* head1 = NULL;
    Commande* head2 = NULL;*/



    while (continuer == true){
        printf("Traiter une commande (1)\n");
        printf("Nombre total de livraison effectu�es (2)\n");
        printf("Chiffre d'affaire total g�n�r� (3)\n");
        printf("Quitter (4)\n");
        printf("Quelle est votre choix d'action : ");
        scanf("%d", &choix);

        if (choix == 1){
            /* cr�er une liste qui repond � l'orde de priorit�*/    // deja g�rer par les choix
            traiter(head, &total_livraison, &chiffre_d_affaire);            /*pas de retour au debut du main */     // bon ?
            //gerer la gestion du remplissage de document
        }
        if (choix == 2){
            printf("Le nombre total de livraison est: %d", &total_livraison);
        }
        if (choix == 3){
            printf("Le chiffre d'affaire g�n�r� est: %d", &chiffre_d_affaire);
        }
        if (choix == 4){
            continuer = false;
        }
        else{
            printf("votre choix n'existe pas\n");
        }
    }
}
