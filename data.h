/*liste des macros */
#define MAX_TAILLE 256

/*liste des structures du projet*/
typedef struct{
    char Categorie[MAX_TAILLE];
    char Nom[MAX_TAILLE];
    float Prix;
    int Quantite;/*-1 → stock illimité
                    0 → produit indisponible
                    >0 → quantité disponible*/
}Produit;

/*liste des variables globales du projet */
extern Produit *stock;
extern unsigned int*Liste_Categorie;
extern unsigned int nb_produits;