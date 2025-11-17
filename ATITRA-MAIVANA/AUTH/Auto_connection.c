#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../Library.h"

USER autoConnection()
{
	USER user;
	USER null;
	char *ligne;
	char *env;
	int rtn = 0;
	FILE *userListe = fopen("./MANAGER/user.txt","r");

	user.name = calloc(50, sizeof(char));
	user.email = calloc(50, sizeof(char));
	user.env = calloc(50, sizeof(char));
	user.password = calloc(50, sizeof(char));
	
	null.name = calloc(50, sizeof(char));
	null.email = calloc(50, sizeof(char));
	null.env = calloc(50, sizeof(char));
	null.password = calloc(50, sizeof(char));
	
	ligne = calloc(1000, sizeof(char));
	env = calloc(50, sizeof(char));
	
	env = getenv("USER");
	null.name = NULL;
	null.email = NULL;
	null.env = NULL;
	null.password = NULL;
	
	while( feof(userListe) != 1 )
	{
		fgets(ligne, sizeof(char)*1000, userListe);
		sscanf(ligne, ("%s\t%s\t%s\t%s\n"), user.name, user.email, user.password, user.env);
		if ( strcmp(env, user.env) == 0 )
		{
			rtn = 1;
			break;
		}
	}

	if ( rtn == 1 )
	{
		return user;
	}
		else
		{
			return null;
		}

	fclose(userListe);
}