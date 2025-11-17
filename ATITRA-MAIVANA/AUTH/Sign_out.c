#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../Library.h"

void signOut(USER user)
{
	USER User;
	FILE *userListe = fopen("./MANAGER/user.txt", "r");
	FILE *new = fopen("./MANAGER/new.txt", "a");
	char *ligne;
	int i = 0;
	ligne = calloc(1000, sizeof(char));

	User.name = calloc(50, sizeof(char));
	User.email = calloc(50, sizeof(char));
	User.env = calloc(50, sizeof(char));
	User.password = calloc(50, sizeof(char));

	while( feof(userListe) != 1 )
	{
		fgets(ligne, 1000*sizeof(char), userListe);
		sscanf(ligne, "%s\t%s\t%s\t%s\n", User.name, User.email, User.password, User.env);
		
		if( strcmp(user.name, User.name) == 0 || strcmp(user.password, User.email) == 0 )
		{
			strcpy(User.env, "unknown");
		}

		if ( i == 0 )
		{
			fprintf(new, "%s\t%s\t%s\t%s", User.name, User.email, User.password, User.env);
		}
			else if ( i > 0 )
			{
				fprintf(new, "\n%s\t%s\t%s\t%s", User.name, User.email, User.password, User.env);
			}

		++i;
	}
	remove("./MANAGER/user.txt");
	rename("./MANAGER/new.txt", "./MANAGER/user.txt");
	fclose(userListe);
	fclose(new);
}