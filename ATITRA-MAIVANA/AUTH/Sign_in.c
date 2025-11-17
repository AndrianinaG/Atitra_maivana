#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../Library.h"

USER signIn()
{
	USER user;
	USER User;
	char *name;
	char *password;
	char *ligne;
	FILE *userListe = fopen("./MANAGER/user.txt","r");
	FILE *new = fopen("./MANAGER/new.txt", "a");

	user.name = calloc(50, sizeof(char));
	user.email = calloc(50, sizeof(char));
	user.env = calloc(50, sizeof(char));
	user.password = calloc(50, sizeof(char));

	User.name = calloc(50, sizeof(char));
	User.email = calloc(50, sizeof(char));
	User.env = calloc(50, sizeof(char));
	User.password = calloc(50, sizeof(char));

	name = calloc(50, sizeof(char));
	password = calloc(50, sizeof(char));
	ligne = calloc(1000, sizeof(char));

	while(1)
	{
		int rtn = 0	;
		printf("User name or email : ");
		fgets(name, sizeof(char)*50, stdin);
		name[strcspn(name, "\n")] = '\0';
		verify_Name(name, &rtn);
		if( rtn == 1 )
		{
			break;
		}
	}

	while(1)
	{
		int rtn = 0;
		printf("Password           : ");
		getPassword(password);
		password = chiffrement(password);
		verify_Password(name, password, &rtn);
		if( rtn == 1 )
		{
			break;
		}
	}

	int i = 0;
	while( feof(userListe) != 1 )
	{
		fgets(ligne, 1000*sizeof(char), userListe);
		sscanf(ligne, "%s\t%s\t%s\t%s\n", user.name, user.email, user.password, user.env);
		if( strcmp(name, user.name) == 0 || strcmp(name, user.email) == 0 )
		{
			user.env = getenv("USER");
			
			strcpy(User.name, user.name);
			strcpy(User.email, user.email);
			strcpy(User.password, user.password);
			strcpy(User.env, user.env);	
		}

		if ( i == 0 )
		{
			fprintf(new, "%s\t%s\t%s\t%s", user.name, user.email, user.password, user.env);
		}
			else if ( i > 0 )
			{
				fprintf(new, "\n%s\t%s\t%s\t%s", user.name, user.email, user.password, user.env);
			}

		++i;
	}

	remove("./MANAGER/user.txt");
	rename("./MANAGER/new.txt", "./MANAGER/user.txt");
	fclose(userListe);
	fclose(new);
	return User;
}

void verify_Name(char *name, int *rtn)
{
	USER listeUser;
	char *ligne;
	FILE *userListe = fopen("./MANAGER/user.txt","r");

	listeUser.name = calloc(50, sizeof(char));
	listeUser.email = calloc(50, sizeof(char));
	listeUser.env = calloc(50, sizeof(char));
	listeUser.password = calloc(50, sizeof(char));
	
	ligne = calloc(1000, sizeof(char));

	while ( feof(userListe) != 1 )
	{	
		fgets(ligne, 1000*sizeof(char), userListe);
		sscanf(ligne, "%s\t%s\t%s\t%s\n", listeUser.name, listeUser.email, listeUser.password, listeUser.env);
		if ( strcmp(name, listeUser.name) == 0 || strcmp(name, listeUser.email) == 0 )
		{
			*rtn = 1;
			break;
		}
	}
	fclose(userListe);
}

void verify_Password(char *name, char *password, int *rtn)
{
	USER listeUser;
	char *ligne;
	FILE *userListe = fopen("./MANAGER/user.txt","r");

	listeUser.name = calloc(50, sizeof(char));
	listeUser.email = calloc(50, sizeof(char));
	listeUser.env = calloc(50, sizeof(char));
	listeUser.password = calloc(50, sizeof(char));
	
	ligne = calloc(1000, sizeof(char));

	while ( feof(userListe) != 1 )
	{	
		fgets(ligne, 1000*sizeof(char), userListe);
		sscanf(ligne, "%s\t%s\t%s\t%s\n", listeUser.name, listeUser.email, listeUser.password, listeUser.env);
		if ( strcmp(password, listeUser.password) == 0 && (strcmp(name, listeUser.name) == 0 || strcmp(name, listeUser.email) == 0) )
		{
			*rtn = 1;
			break;
		}
	}
	fclose(userListe);
}