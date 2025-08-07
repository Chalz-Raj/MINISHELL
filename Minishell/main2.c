#include"main1.h"

//char *external_commands[200];

char prompt[25] = "Minishell$:";
Slist *head = NULL;
char input_string[50];
int main()
{
	system("clear");
	//char input_string[50];
	scan_input(prompt,input_string);
}


