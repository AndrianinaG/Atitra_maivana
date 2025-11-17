#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "../Library.h"

void header(USER olona)
{
	int taille, taille_name;

	taille_name = strlen(olona.name);
	taille = 191 - (taille_name + 7);
	printf("-|  %s  |", olona.name);
	for ( int i = 1 ; i < taille ; ++i )
	{
		printf("-");
	}
	printf("\n");
	printf("\t\t\t\t\t");
    printf("    █████╗ ████████╗██╗████████╗██████╗  █████╗     ███╗   ███╗ █████╗ ██╗██╗   ██╗ █████╗ ███╗   ██╗ █████╗ \n");
    printf("\t\t\t\t\t");
    printf("   ██╔══██╗╚══██╔══╝██║╚══██╔══╝██╔══██╗██╔══██╗    ████╗ ████║██╔══██╗██║██║   ██║██╔══██╗████╗  ██║██╔══██╗\n");
    printf("\t\t\t\t\t");
    printf("   ███████║   ██║   ██║   ██║   ██████╔╝███████║    ██╔████╔██║███████║██║██║   ██║███████║██╔██╗ ██║███████║\n");
    printf("\t\t\t\t\t");
    printf("   ██╔══██║   ██║   ██║   ██║   ██╔══██╗██╔══██║    ██║╚██╔╝██║██╔══██║██║╚██╗ ██╔╝██╔══██║██║╚██╗██║██╔══██║\n");
    printf("\t\t\t\t\t");
    printf("   ██║  ██║   ██║   ██║   ██║   ██║  ██║██║  ██║    ██║ ╚═╝ ██║██║  ██║██║ ╚████╔╝ ██║  ██║██║ ╚████║██║  ██║\n");
    printf("\t\t\t\t\t");
    printf("   ╚═╝  ╚═╝   ╚═╝   ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═╝    ╚═╝     ╚═╝╚═╝  ╚═╝╚═╝  ╚═══╝  ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝  ╚═╝\n");
	printf("----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
}

void home_menu(USER olona)
{
	int choice;
	char blc;
	TIME final_time;

reload1:
	system("clear");
	header(olona);

	printf("\n");
	printf("\t\t\t\t\t\t\t\t\t\t   ");
	printf("1- Place an order      \n");
	printf("\t\t\t\t\t\t\t\t\t\t   ");
	printf("2- Track current orders\n");
	printf("\t\t\t\t\t\t\t\t\t\t   ");
	printf("3- Order history       \n");
	printf("\t\t\t\t\t\t\t\t\t\t   ");
	printf("4- Log out             \n");
	printf("\t\t\t\t\t\t\t\t\t\t   ");
	printf("5- Exit                \n");
	printf("\t\t\t\t\t\t\t\t\t\t");
	printf(" ____________________________\n");
	printf("\t\t\t\t\t\t\t\t\t\t");
	printf("| Choice | ");
	scanf("%d", &choice);
	while(getchar()!='\n');

	switch (choice)
	{
		case 1:
			place_order(olona, &final_time);
			break;
		case 2:
			client_status(olona);
			break;
		case 3:
			client_history(olona);
			break;
		case 4:
			signOut(olona);
			break;
		case 5:
			exit(0);
			break;	
		default:
			goto reload1;
			break;
	}
}

void place_order(USER olona, TIME *final_time)
{
	int i = 0;
	int pnbr;
	char blc, tmp;
	char region_start[20];
    char region_end[20];
    int result_start, result_end;
    float price, time;
    TIME time_d;
	PRODUIT *product;
	FILE *command;

    REGION Madagascar[23] = {
    {"Diana", 190.208, 734.577},
    {"Sava", 283.823, 514.744},
    {"Sofia", 48.550, 448.514},
    {"Boeny", -130.589, 355.065},
    {"Betsiboka", -74.768, 218.210},
    {"Melaky", -372.003, 90.498},
    {"Bongolava", -158.218, 15.675},
    {"Analamanga", 0.000, 0.000},
    {"Itasy", -66.893, -5.361},
    {"Vakinankaratra", -52.584, -105.956},
    {"Alaotra-Mangoro", 93.219, 119.907},
    {"Analanjirofo", 198.833, 171.582},
    {"Atsinanana", 197.191, 83.981},
    {"Amoron'i Mania", -29.796, -180.116},
    {"Haute Matsiatra", -46.689, -282.598},
    {"Vatovavy", 82.658, -256.276},
    {"Fitovinany", 49.528, -358.075},
    {"Atsimo-Atsinanana", 29.807, -434.721},
    {"Ihorombe", -146.010, -388.280},
    {"Menabe", -339.278, -155.488},
    {"Atsimo-Andrefana", -337.199, -429.917},
    {"Androy", -146.092, -697.266},
    {"Anosy", -55.801, -680.477}};

command_modification:
	while(1)
	{
		int rtn1;
		system("clear");
		header(olona);
		printf("\n\t");
		printf("Number of product types: ");
		rtn1 = scanf("%d", &pnbr);
	
		if ( rtn1 != 1 )
		{
			while(getchar()!='\n');
		}
			else
			{
				while(getchar()!='\n');
				if(pnbr <= 0 || pnbr > 100)
				{
			        printf("\t\t\tNombre de produits invalide (1-100)\n");
			    	sleep(1);    
			    }
			    	else
			    	{
			    		break;
			    	}
	    	}
	}
	
	product = calloc(pnbr, sizeof(PRODUIT));

	for ( i = 0 ; i < pnbr ; ++i )
	{
		printf("\t\t");
		printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
		printf("\t\t");
		printf("-       PRODUCT N°%02d\n", (i+1));
		printf("\t\t");
		printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
		printf("\t\t");
		printf("-   Product name    :  ");
		fgets(product[i].name, 50*sizeof(char), stdin);
		product[i].name[strcspn(product[i].name, "\n")] = '\0';

		while(1)
		{
			int rtn2;
			
			system("clear");
			header(olona);
			printf("\n\t");
			printf("Number of product types: %d\n", pnbr);
			for( int j = 0 ; j <= i ; j++)
			{
				printf("\t\t");
				printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
				printf("\t\t");
				printf("-       PRODUCT N°%02d\n", (j+1));
				printf("\t\t");
				printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
				printf("\t\t");
				printf("-   Product name    :  %s\n", product[j].name);

				if( i == j )
				{
					printf("\t\t");
					printf("-   Quantity        :  ");
					rtn2 = scanf("%d", &product[i].number);
				}
					else
					{
						printf("\t\t");
						printf("-   Quantity        :  %d\n", product[j].number);
						printf("\t\t");
						printf("-   Weight          :  %g\n", product[j].weight);
					}
			}

			if ( rtn2 != 1 )
			{
				while(getchar()!='\n');
			}
				else
				{
					while(getchar()!='\n');
					break;		
				}
	    }

	    while(1)
	    {
	    	int rtn3;
			
			system("clear");
			header(olona);
			printf("\n\t");
			printf("Number of product types: %d\n", pnbr);
			for( int k = 0 ; k <= i ; k++)
			{
				printf("\t\t");
				printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
				printf("\t\t");
				printf("-       PRODUCT N°%02d\n", (k+1));
				printf("\t\t");
				printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
				printf("\t\t");
				printf("-   Product name    :  %s\n", product[k].name);
				printf("\t\t");
				printf("-   Quantity        :  %d\n", product[k].number);

				if( i == k )
				{
					printf("\t\t");
					printf("-   Weight          :  ");
					rtn3 = scanf("%f", &product[i].weight);
				}
					else
					{
						printf("\t\t");
						printf("-   Weight          :  %g\n", product[k].weight);
					}
			}

			if ( rtn3 != 1 )
			{
				while(getchar()!='\n');
			}
				else
				{
					while(getchar()!='\n');
					break;		
				}
		}

		strcpy(product[i].customer, olona.name);
	}
    
Y_N:	
	affiche_order(olona, i, pnbr, product);
	printf("\t\t\t\t\t\t\t\t        ");
	printf("Do you want to confirm the order? (y/n) :  ");
	scanf("%c", &blc);
	while(getchar()!='\n');

	if ( blc == 'y' || blc == 'Y' )
	{
		while(1)
		{
			system("clear");
			header(olona);
			printf("\n\t\t");
			printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
			printf("\t\t");
			printf("-\t\t   Departure region :  ");
		    fgets(region_start, 20 , stdin);
		    region_start[strcspn(region_start , "\n")] = '\0';
		    result_start = verify_region(region_start, Madagascar);
		    
		    if ( result_start != 1)
		    {
		    	printf("\t\t\t\t\t\t\t\t\t\t  ");
		        printf("Region not found. Try again.\n");
		        sleep(1);
		    }
		    	else
		    	{
		    		break;
		    	}
		}

		while(1)
		{
			system("clear");
			header(olona);
			printf("\n\t\t");
			printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
			printf("\t\t");
			printf("-\t\t   Departure region :  %s\n", region_start);
		    printf("\t\t");
		    printf("-\t\t   Arrival region   :  ");
		    fgets(region_end , 20, stdin);
		    region_end[strcspn(region_end , "\n")] = '\0';
		    result_end = verify_region(region_end, Madagascar);
		    
		    if ( result_end != 1)
		    {
		    	printf("\t\t\t\t\t\t\t\t\t\t  ");
		        printf("Region not found. Try again.\n");
		        sleep(1);
		    }
		    	else
		    	{
		    		break;
		    	}
		}

	    get_regions(region_start, region_end, product, Madagascar);
	        
	    price = delivery_price(product->start, product->end, product, pnbr);
	        
	    time = time_taken(product->start, product->end);
	    time_d = time_decomposition(time);
	        
	    cashing(product, price);
	    *final_time = arrival_time(time_d);
	        
	    printf("Le temps de livraison est de %d jours %d heures, %d minutes et %d secondes(approximativement)\n",time_d.jours, time_d.hour, time_d.minutes, time_d.second);
	    printf("%02dH %02dM %02dS\n", final_time->hour, final_time->minutes, final_time->second);

	    command = fopen("./command.txt", "a");
	    fprintf(command, "\n%s\t%d\t%s\t%s\t%02dJ%02dH%02dM%02dS\t%.0f", product[0].customer, pnbr, product->start.name, product->end.name, final_time->jours, final_time->hour, final_time->minutes, final_time->second, price);
		
		for ( int l = 0 ; l < pnbr ; ++l )
		{
			fprintf(command, "\n%s\t%d", product[l].name, product[l].number);
		}

		fclose(command);
    }
		else if ( blc == 'n' || blc == 'N' )
		{
		reload2:
			int choice = 0;
				
			affiche_order(olona, i, pnbr, product);
			printf("\t\t\t\t\t\t\t\t        ");
			printf("Do you want to confirm the order? (y/n) :  %c\n", blc);
			
			printf("\n\t\t\t\t\t\t\t\t\t\t   ");
			printf("1- Modifie la commande\n");
			printf("\t\t\t\t\t\t\t\t\t\t   ");
			printf("2- Menu principale\n");
			printf("\t\t\t\t\t\t\t\t\t\t   ");
			printf("3- Exit\n");
			printf("\t\t\t\t\t\t\t\t\t\t");
			printf(" ____________________________\n");
			printf("\t\t\t\t\t\t\t\t\t\t");
			printf("| Choice | ");
			scanf("%d", &choice);
			while(getchar()!='\n');

			switch (choice)
			{
				case 1:
					goto command_modification;
					break;
				case 2:	
					home_menu(olona);
					break;
				case 3:
					exit(0);
					break;
				default:
					goto reload2;
					break;
			}
		}
			else
			{
				goto Y_N;
			}
}

void affiche_order(USER olona, int i, int pnbr, PRODUIT *product)
{
	system("clear");
	header(olona);
	printf("\n\t");
	printf("Number of product types: %d\n", pnbr);
	for( int m = 0 ; m < i ; m++)
	{
		printf("\t\t");
		printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
		printf("\t\t");
		printf("-       PRODUCT N°%02d\n", (m+1));
		printf("\t\t");
		printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
		printf("\t\t");
		printf("-   Product name    :  %s\n", product[m].name);
		printf("\t\t");
		printf("-   Quantity        :  %d\n", product[m].number);
		printf("\t\t");
		printf("-   Weight          :  %g\n", product[m].weight);
	}
	printf("\t\t");
	printf("------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
}