#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../Library.h"

USER signUp()
{
	USER user;
	USER precedent;
	FILE *userListe = fopen("./MANAGER/user.txt","a+");
	char *ligne; 
	char char1;
	char **email = NULL;
	char **name = NULL;
	int rtn;

	user.name = calloc(50, sizeof(char));
	user.email = calloc(50, sizeof(char));
	user.env = calloc(50, sizeof(char));
	user.password = calloc(50, sizeof(char));
	
	precedent.name = calloc(50, sizeof(char));
	precedent.email = calloc(50, sizeof(char));
	precedent.env = calloc(50, sizeof(char));
	precedent.password = calloc(50, sizeof(char));
	
	ligne = calloc(1000, sizeof(char));
	email = alloc2D(50, 1000);
	name = alloc2D(50, 1000);

	char1 = fgetc(userListe);
	if( char1 == EOF )
	{
		rtn = 1;
		printf("1er inscription\n");
		while(1)
		{
			printf("User Name : "); 
			fgets(user.name, sizeof(char)*50, stdin);
			user.name[strcspn(user.name, "\n")] = '\0';
			if( verifyName(user.name) == 1 )
			{
				break;
			}
		}
		while(1)
		{
			printf("Email     : ");
			fgets(user.email, sizeof(char)*50, stdin);
			user.email[strcspn(user.email, "\n")] = '\0';
			if ( verifyEmail(user.email) == 1 )
			{
				break;
			}
		}

		while(1)
		{
			printf("Password  : ");
			getPassword(user.password);
			if ( verifyPassword(user.password) == 1 )
			{
				user.password = chiffrement(user.password);
				break;
			}
		}
		
		user.env = getenv("USER");
	}
		else
		{
			int i = 0;
			rtn = 2;
			ungetc(char1, userListe);
			while(feof(userListe) != 1)
			{
				fgets(ligne, sizeof(char)*1000, userListe);
				sscanf(ligne, ("%s\t%s\t%s\t%s\n"), precedent.name, precedent.email, precedent.password, precedent.env);
				strcpy(name[i], precedent.name);
				strcpy(email[i], precedent.email);
				i++;
			}

			while(1)
			{
				printf("User Name : "); 
				fgets(user.name, sizeof(char)*50, stdin);
				user.name[strcspn(user.name, "\n")] = '\0';
				if ( verifyUser(name, user.name, i) == 1 && verifyName(user.name) == 1 )
				{
					break;
				}
			}
			while(1)
			{
				printf("Email     : ");
				fgets(user.email, sizeof(char)*50, stdin);
				user.email[strcspn(user.email, "\n")] = '\0';
				if ( verifyUser(email, user.email, i) == 1 && verifyEmail(user.email) == 1 )
				{
					break;
				}
			}
			while(1)
			{
				printf("Password  : ");
				getPassword(user.password);
				if ( verifyPassword(user.password) == 1 )
				{
					user.password = chiffrement(user.password);
					break;
				}
			}

			user.env = getenv("USER");
		}

	if ( rtn == 1 )
	{
		fprintf(userListe, ("%s\t%s\t%s\t%s"), user.name, user.email, user.password, user.env);
	}
		else
		{
			fprintf(userListe, "\n%s\t%s\t%s\t%s", user.name, user.email, user.password, user.env);
		}
	
	fclose(userListe);

	return user;
}

int verifyUser(char **carts, char *cart, int nbr)
{
	int boleen;
	for (int i = 0; i < nbr ; ++i)
	{
		if ( strcmp(cart, carts[i]) == 0 )
		{
			boleen = 0;
			break;
		}
			else
			{
				boleen = 1;
			}
	}

	if ( boleen == 0 )
	{
		return 0;
	}
		else
		{
			return 1;
		}
}

int verifyName(char *name)
{
	int i = 0;
	if (name[i] == '\0') return 0;

	while ( name[i] != '\0' )
	{
		if ( name[i] < 48 || (name[i] > 57 && name[i] < 65) || (name[i] > 90 && name[i] != 95 && name[i] < 97) || name[i] > 122 )
		{
			return 0;
		}
		i++;
	}
	return 1;
}

int verifyEmail(char *email)
{
	char *tmp = strstr(email, "@gmail.com");
	
	if ( tmp != NULL && strcmp(tmp, "@gmail.com") ==  0 && strlen(email) > 10 )
	{
		return 1;
	}
	return 0;
}

int verifyPassword(char *password)
{
	if ( strlen(password) >= 8 && strlen(password) != 0 )
	{
		return 1;
	}
	return 0;
}