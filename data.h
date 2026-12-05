/*liste des macros */
#define Max_taille 256

/*liste des structures du projet*/
typedef struct{
    char Category[Max_taille];
    char Name[Max_taille];
    float Price;
    int Quantity;/*-1 → stock illimité
                    0 → produit indisponible
                    >0 → quantité disponible*/
}Produit;

/*liste des variables globales du projet */
extern Produit *stock;