#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include "../Library.h"

char **alloc2D(int nbr, int taille)
{
	char **cart;
	cart = calloc(nbr, sizeof(char*));
	for (int i = 0; i < nbr; ++i)
	{
		*(cart+i) = calloc(taille, sizeof(char));
	}

	return cart;
}

char *chiffrement(char *password)
{
	int i = 0;
	char *newPassword;

	newPassword = calloc(1000, sizeof(char));

	while ( password[i] != '\0' )
	{
		if ( password[i] <= 89 && password[i] >= 32 )
		{
			newPassword[i] = password[i] + 37;
		}
			else if ( password[i] <= 126 && password[i] >= 90 )
			{
				newPassword[i] = password[i] - 58 ;
			}
		i++;
	}
	return newPassword;
}

void getPassword(char *password)
{
	struct termios enable, desable;
	int i;

	tcgetattr(STDIN_FILENO, &enable);
	desable = enable;
	desable.c_lflag &= ~(ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &desable);

	fgets(password, 1000*sizeof(char), stdin);
	password[strcspn(password, "\n")] = '\0';

	i=0;
	while( password[i] != '\0' )
	{
		printf("*");
		i++;
	} 
	printf("\n");
	password[i] = '\0';

	tcsetattr(STDIN_FILENO, TCSANOW, &enable);
}