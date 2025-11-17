#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "../struct.h"

//menu des historiques des livraisons (pour le manager)
void menu_produits()
{
    int choix;
    FILE* delivery_list;
    char user[20];
    char name[20];
    char region[20];
    printf("1. Afficher toutes les livraisons\n");
    printf("2. Rechercher toutes les livraisons par utilisateur\n");
    printf("3. Rechercher toutes les livraisons par nom de produit\n");
    printf("4. Rechercher toutes les livraisons par region\n");
    printf("5. Rechercher des livraisons specifiques\n");
    printf("6. Retour au menu principal\n");

    printf("Entrez votre choix: ");
    scanf("%d", &choix);

    switch (choix)
    {
        case 1:
            all_delivery(delivery_list);
            break;
        case 2:
            printf("Entrez le nom d'utilisateur: ");
            scanf("%s", user);
            search_delivery_by_user(delivery_list, user);
            break;
        case 3:
            printf("Entrez le nom du produit: ");
            scanf("%s", name);
            search_delivery_by_name(delivery_list, name);
            break;
        case 4:
            printf("Entrez la region: ");
            scanf("%s", region);
            search_delivery_by_region(delivery_list, region);
            break;
        case 5:
            //retour au menu principal
            break;
        default:
            printf("Choix invalide\n");
            break;
    }
}

//afficher toutes les livraisons
void all_delivery(FILE* delivery_list)
{
    char buffer[1024];

    delivery_list=fopen("/chemin/vers/fichier" , "r");
    while (feof (delivery_list)!= 1)
    {
        fgets(buffer, 1024, delivery_list);
        printf("%s", buffer);
    }
    fclose(delivery_list);
}

//rechercher une livraison par utilisateur
void search_delivery_by_user(FILE* delivery_list, char user[20])
{
    char buffer[1024];

    delivery_list=fopen("/chemin/vers/fichier" , "r");
    while (feof (delivery_list)!= 1)
    {
        fgets(buffer, 1024, delivery_list);
        if (strstr(buffer, user) != NULL)
        {
            printf("%s", buffer);
        }
    }
    fclose(delivery_list);
}

//rechercher une livraison par nom de produit
void search_delivery_by_name(FILE* delivery_list, char name[20])
{
    char buffer[1024];

    delivery_list=fopen("/chemin/vers/fichier" , "r");
    while (feof (delivery_list)!= 1)
    {
        fgets(buffer, 1024, delivery_list);
        if (strstr(buffer, name) != NULL)
        {
            printf("%s", buffer);
        }
        fclose(delivery_list);
    }
}

//rechercher une livraison par region
void search_delivery_by_region(FILE* delivery_list , char region[20])
{
    char buffer[1024];

    delivery_list=fopen("/chemin/vers/fichier" , "r");

    while (feof (delivery_list)!= 1)
    {
        fgets(buffer, 1024, delivery_list);
        if (strstr(buffer, region) != NULL)
        {
            printf("%s", buffer);
        }
    }
    fclose(delivery_list);
}

//Rechercher des livraisons specifiques
void search_specific_delivery(FILE *delivery_list, char user[20], char produit[20], char regionDepart[20], char regionArrivee[20])
{
    char buffer[1024];

    delivery_list = fopen("/chemin/vers/fichier", "r");
    if (delivery_list == NULL)
    {
        printf("Erreur : impossible d'ouvrir le fichier des livraisons.\n");
        return;
    }

    int found = 0;

    while (fgets(buffer, sizeof(buffer), delivery_list) != NULL)
    {
        if (strstr(buffer, user) != NULL && strstr(buffer, produit) != NULL && strstr(buffer, regionDepart) != NULL && strstr(buffer, regionArrivee) != NULL)
        {
            printf("\nLivraison trouvée :\n%s\n", buffer);
            found = 1;
        }
    }

    if (!found)
        printf("\nAucune livraison correspondant à ces critères n'a été trouvée.\n");

    fclose(delivery_list);
}
