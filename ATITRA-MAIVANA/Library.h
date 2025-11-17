/*   MAIN   */
typedef struct USER{
	char *name;
	char *email;
	char *password;
	char *env;
}USER;

//LIBRARY.H
void atitra_maivana();
void home(USER *user);
void start_home(USER olona);


/*   AUTH   */
//LIBRARY.H
char **alloc2D(int nbr, int taille);
char *chiffrement(char *password);
void getPassword(char *password);

//SIGN_UP.H
USER signUp();
int verifyUser(char **carts, char *cart, int nbr);
int verifyName(char *name);
int verifyEmail(char *email);
int verifyPassword(char *password);

//SIGN_IN.H
USER signIn();
void verify_Name(char *name, int *rtn);
void verify_Password(char *name, char *password, int *rtn);	

//AUTO_CONNECTION.H
USER autoConnection();

//SUGN_OUT
void signOut(USER user);


/*    CLIENT   */
typedef struct REGION
{
    char name[50];
    float x;
    float y;    
}REGION;

typedef struct time
{
    int jours;
    int minutes;
    int second;
    int hour;
}TIME;

typedef struct PRODUIT
{
    char customer[50];
	char name[50];
	int number;
    float weight;
	REGION start;
	REGION end;
    TIME final_time;
	float price;
    float coeff;
}PRODUIT;

void header(USER olona);
void home_menu(USER olona);
void place_order(USER olona , TIME* final_time);
void affiche_order(USER olona, int i, int pnbr, PRODUIT *product);
int verify_region(char* nom, REGION *Madagascar);
void get_regions(char* region_start, char* region_end, PRODUIT *product, REGION *Madagascar);
float delivery_price(REGION r1, REGION r2, PRODUIT *items, int nb);
void cashing(PRODUIT *item, float total_price);
float time_taken(REGION r1 , REGION r2);
TIME time_decomposition(float time);
TIME arrival_time(TIME delivery_time);
void client_status(USER olona);
TIME command_status(PRODUIT tmp, PRODUIT product, int pnbr, FILE *command, TIME final_time);
void client_history(USER olona);
TIME command_history(PRODUIT tmp, PRODUIT product, int pnbr, FILE *command, TIME final_time);
