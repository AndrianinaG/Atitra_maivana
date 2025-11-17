#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../Library.h"

void client_status(USER olona)
{
	int j, pnbr;
	FILE *command = fopen("./command.txt", "r");
	char ligne[1000];
	PRODUIT product;
	PRODUIT tmp;
	TIME final_time;

	while ( feof(command) != 1 )
	{	
		fgets(ligne, 1000*sizeof(char), command);
		ligne[strcspn(ligne, "\n")] = '\0';
		sscanf(ligne, "%s\t%d\t%s\t%s\t%dJ%dH%dM%d\t%f" ,tmp.customer, &pnbr, tmp.start.name, tmp.end.name, &final_time.jours, &final_time.hour, &final_time.minutes, &final_time.second, &tmp.price);
		
		if ( strcmp(tmp.customer, olona.name) == 0 )
		{
			command_status(tmp, product, pnbr, command, final_time);
		}
			else
			{
				continue;
			}
	}	
	fclose(command);
}

TIME command_status(PRODUIT tmp, PRODUIT product, int pnbr, FILE *command, TIME final_time)
{
	char ligne[1000];
    TIME local_time , time_left;
    time_t temps;
    struct tm *time_now;

    time(&temps);
    time_now = localtime(&temps);

	local_time.jours = time_now->tm_mday;
    local_time.hour = time_now->tm_hour;
    local_time.minutes = time_now->tm_min;
    local_time.second = time_now->tm_sec;

	time_left.jours = final_time.jours - local_time.jours;
    time_left.hour = final_time.hour - local_time.hour;
    time_left.minutes = final_time.minutes - local_time.minutes;
    time_left.second = final_time.second - local_time.second;


    if (time_left.second < 0)
    {
        time_left.second += 60;
        time_left.minutes -= 1;
    }
   		if (time_left.minutes < 0)
    	{
        	time_left.minutes += 60;
        	time_left.hour -= 1;
    	}
    		if (time_left.hour < 0)
    		{
        		time_left.hour += 24;
				time_left.jours -= 1;
    		}

    if ( (time_left.jours < 0) || (time_left.jours == 0 && time_left.hour == 0 && time_left.minutes == 0 && time_left.second == 0) )  
    {
    	
    }
        else
        {
        	for( int i = 0 ; i < pnbr ; ++i )
        	{
        		fgets(ligne, 1000*sizeof(char), command);
				ligne[strcspn(ligne, "\n")] = '\0';
				sscanf(ligne, "%s\t%d" ,product.name, &product.number);
				printf("Name: %s | Number: %d\n", product.name, product.number);
        	} 
        }

    return time_left; 
}
