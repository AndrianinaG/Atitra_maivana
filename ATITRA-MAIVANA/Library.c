#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "./Library.h"

void atitra_maivana()
{
	USER user;

	user = autoConnection();

	if ( user.name == NULL )
	{
		home(&user);
	}	

	start_home(user);
	home_menu(user);
}

void home(USER *user)
{
	int choix1, choix2;
	printf("1- Sign Up\n");
	printf("2- Sign In\n");

	printf("Choix: ");
	scanf("%d", &choix1);
	getchar();
	
	switch (choix1)
	{
		case 1:
			*user = signUp();
			break;
		case 2:
			*user = signIn();
			break;
		default:
			exit(1);
			break;
	}
}

void start_home(USER olona)
{
    int i = 3;
    while( i != -1)
    {
        system("clear");
        printf("\n\n\n\n\n\n\n\n\n");
        printf("\t\t\t\t\t\t      ");
        printf("██╗    ██╗███████╗██╗     ██████╗  ██████╗ ███╗   ███╗███████╗    ████████╗ ██████╗ \n");
        printf("\t\t\t\t\t\t      ");
        printf("██║    ██║██╔════╝██║     ██╔═══╝ ██╔═══██╗████╗ ████║██╔════╝    ╚══██╔══╝██╔═══██╗\n");
        printf("\t\t\t\t\t\t      ");
        printf("██║ █╗ ██║█████╗  ██║     ██║     ██║   ██║██╔████╔██║█████╗         ██║   ██║   ██║\n");
        printf("\t\t\t\t\t\t      ");
        printf("██║███╗██║██╔══╝  ██║     ██║     ██║   ██║██║╚██╔╝██║██╔══╝         ██║   ██║   ██║\n");
        printf("\t\t\t\t\t\t      ");
        printf("╚███╔███╔╝███████╗███████╗██████╗ ╚██████╔╝██║ ╚═╝ ██║███████╗       ██║   ╚██████╔╝\n");
        printf("\t\t\t\t\t\t      ");
        printf(" ╚══╝╚══╝ ╚══════╝╚══════╝╚═════╝  ╚═════╝ ╚═╝     ╚═╝╚══════╝       ╚═╝    ╚═════╝ \n");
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
        if ( i == 3 )
        {
            printf("\n\n");
            printf("\t                                                                           Wait a moment\n");
        }
            else if ( i == 2 )
            {
                printf("\n\n");
                printf("\t                                                                           Wait a moment ...\n");
            }
                else if ( i == 1 )
                {
                    printf("\n\n");
                    printf("\t                                                                           Wait a moment ......\n");
                }
                    else if ( i == 0 )
                    {
                        printf("\n\n");
                        printf("\t                                                                           Wait a moment ........\n");
                    }
        i--;
        sleep(1);
    }
}