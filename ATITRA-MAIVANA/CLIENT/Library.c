#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
#include<time.h>
#include<unistd.h> 
#include "../Library.h"

#define MAX_ATTEMPT 5

int verify_region(char* nom, REGION *Madagascar)
{
    int found = 0;
    for (int i = 0; i < 23; i++)
    {
        if (strcmp(nom, Madagascar[i].name) == 0)
        {
            found = 1;
            break;
        }
    }

    return found;
}

void get_regions(char* region_start, char* region_end, PRODUIT *product, REGION *Madagascar)
{
    for (int i = 0; i < 23; i++)
        {
            if (strcmp(region_start, Madagascar[i].name) == 0)
            {
                product->start = Madagascar[i];
            }
            if (strcmp(region_end, Madagascar[i].name) == 0)
            {
                product->end = Madagascar[i];
            }
        }
}

float delivery_price(REGION r1, REGION r2, PRODUIT *items, int nb)
{
    float distance, total_price = 0;
    float base_price;
    float total_weight = 0;
    float global_coeff;
    
    for(int i = 0; i < nb; i++) 
    {
        total_weight += items[i].weight * items[i].number;
    }
    
    if(total_weight <= 10) 
    {
        global_coeff = 1.0;
    }
    else if(total_weight > 10 && total_weight <= 50) 
    {
        global_coeff = 1.5;
    }
    else if(total_weight > 50 && total_weight <= 100) 
    {
        global_coeff = 2.5;
    }
    else if(total_weight > 100 && total_weight <= 200) 
    {
        global_coeff = 4.0;
    }
    else if(total_weight > 200 && total_weight <= 500)
    {
        global_coeff = 12.5;
    }
    else if(total_weight > 500 && total_weight <= 800)
    {
        global_coeff = 20.0;
    }
    else if (total_weight > 800 && total_weight <= 1000)
    {
        global_coeff = 30.0;
    }
    else
    {
        global_coeff = 50.0;
    }
    
    distance = sqrt(pow((r2.x - r1.x), 2) + pow((r2.y - r1.y), 2));

    if (distance <= 200) 
    {
        base_price = 10000;
    }
    else if (distance > 200 && distance <= 500) 
    {
        base_price = 20000;
    }
    else if (distance > 500 && distance <= 1000) 
    {
        base_price = 30000;
    }
    else 
    {
        base_price = 50000;
    }

    for(int i = 0; i < nb; i++) 
    {
        items[i].coeff = global_coeff;
        items[i].price = base_price * global_coeff * items[i].number;
        total_price += items[i].price;
    }
    
    return total_price;
}

void cashing(PRODUIT *item, float total_price)
{
    char choice;
    float amount;
    int count = 0;

    while (count < MAX_ATTEMPT && choice != 'N' && choice != 'n' && choice != 'O' && choice != 'o')
    {
        printf("Le prix total de la livraison est de : %.0f Ar\n", total_price);
        printf("Voulez-vous proceder au paiement ? (O/N) : ");
        scanf("%c", &choice);
        if (choice == 'O' || choice == 'o')
        {
            count = 0;
            while (count < MAX_ATTEMPT)
            {
                printf("Entrer le montant en Ariary : ");
                if (scanf("%f", &amount) != 1) 
                {
                    count++;
                    if (count >= MAX_ATTEMPT) 
                    {
                        printf("Nombre maximum de tentatives atteint. Au revoir.\n");
                        exit(0);
                    }
                    printf("Veuillez entrer un montant valide. Il vous reste %d tentative(s).\n", MAX_ATTEMPT - count);
                } 
                else 
                {
                    if (amount < total_price) 
                    {
                        printf("Montant insuffisant. Il vous manque %.0f Ar. Payer en integralité en une seule fois\n", total_price - amount);
                        printf("Il vous reste %d tentative(s).\n", MAX_ATTEMPT - count - 1);
                        count++;
                    } 
                    else 
                    {
                        printf("Paiement de %.0f Ar effectué avec succès. Merci pour votre confiance !\n", amount);
                        if (amount > total_price) 
                        {
                            printf("Votre monnaie : %.0f Ar (à recuperer avec le colis)\n", amount - total_price);
                        }
                        return; 
                    }
                }
            }
            printf("Nombre maximum de tentatives atteint. Au revoir.\n");
            exit(0);
        } 
        else if (choice == 'N' || choice == 'n') 
        {
            printf("Paiement annulé. Merci d'avoir utilisé ATITRA-MAIVANA SERVICE.\n");
            return; 
        } 
        else 
        {
            count++;
            if (count >= MAX_ATTEMPT) 
            {
                printf("Nombre maximum de tentatives atteint. Au revoir.\n");
                exit(0);
            }
            printf("Choix invalide. Veuillez répondre par O (Oui) ou N (Non). Il vous reste %d tentative(s).\n", MAX_ATTEMPT - count);
        }
    }
}

float time_taken(REGION r1 , REGION r2)
{
    float distance;
    float vit_moyenne = 40;
    float time_taken;

    distance = sqrt(pow((r2.x - r1.x), 2) + pow((r2.y - r1.y), 2));
    time_taken = distance / vit_moyenne;

    return time_taken;
}

TIME time_decomposition(float time)
{
    float partie_decimale,min;
    int partie_entiere;
    TIME result;

    partie_entiere = floor(time);
    partie_decimale = time - partie_entiere;

    min = partie_decimale * 60;

    result.minutes = partie_decimale * 60;
    result.hour = partie_entiere;
    result.second = (min - floor(min)) * 60;
    result.jours = result.hour / 24;
    result.hour = result.hour % 24;

    return result;
}

TIME arrival_time(TIME delivery_time)
{
    TIME final_time, debut_time;
    time_t temps;
    struct tm *time_now;

    time(&temps);
    time_now = localtime(&temps);
    if (!time_now) 
    {
        final_time.hour = final_time.minutes = final_time.second = 0;
        return final_time;
    }

    debut_time.jours = time_now->tm_mday;
    debut_time.hour = time_now->tm_hour;
    debut_time.minutes = time_now->tm_min;
    debut_time.second = time_now->tm_sec;

    final_time.jours = debut_time.jours + delivery_time.jours;
    final_time.hour = debut_time.hour + delivery_time.hour;
    final_time.minutes = debut_time.minutes + delivery_time.minutes;
    final_time.second = debut_time.second + delivery_time.second;

    if (final_time.second >= 60) 
    {
        final_time.minutes += final_time.second / 60;
        final_time.second = final_time.second % 60;
    }
    if (final_time.minutes >= 60) 
    {
        final_time.hour += final_time.minutes / 60;
        final_time.minutes = final_time.minutes % 60;
    }
    if (final_time.hour >= 24)
    {
        final_time.jours += final_time.jours / 24;
        final_time.hour = final_time.hour % 24;
    }
    
    return final_time;
}