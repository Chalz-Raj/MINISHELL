#include"main1.h"
char *external_commands[200];
extern char prompt[25];
extern int pid;
extern Slist *head;
extern char input_string[50];
extern int status;
void scan_input(char *prompt, char *input_string)
{
	extract_external_commands(external_commands);
	signal(SIGINT,signal_handler);
	signal(SIGTSTP,signal_handler);

		char *val;
		char *cmd;
	while(1)
	{
		char buff[20];
		printf("%s",prompt); // MINISHELL is present OVERWRITTEN BY CHALZ
		//__fpurge(stdin);
		scanf("%[^\n]",input_string); // Taking the input from user and storing it in input_string
		int l= strlen(input_string); // calculate the len of the input string
		input_string[l] = '\0';
		fflush(stdout); // remove the garbage from stdout
		getchar();
		val = strstr(input_string,"PS1");   //PS1=CHALZ, strstr will return the address of PS1 if present in input string
		if(val != NULL)
		{
			if(strstr(input_string," ") != NULL)
			{
				printf("Invalid Command\n");
				continue;

		
			}
			else
			{
				strncpy(prompt,input_string+4,24); //PS1=CHALZ
				prompt[24] = '\0';
				continue;

			}
		}
		else
		{
			cmd = get_command(input_string);
		}
		//printf("cmzkdjcd : %s\n",input_string);
		if(check_command_type(cmd) == BUILTIN)
		{
		  printf("BUILTIN Command\n");
		  execute_internal_commands(input_string);
		  continue;

		}
		else if(check_command_type(cmd) == EXTERNAL) // cmd = ls
		{
			printf("EXTERNAL COMMAND\n");
			

			pid = fork();
			if(pid>0)
			{
				waitpid(pid,&status,WUNTRACED);
				pid = 0;
			}
			else if(pid == 0)
			{
				signal(SIGINT,SIG_DFL);
				signal(SIGTSTP,SIG_DFL);
			    execute_external_commands(input_string);
				//exit(0);
			}
		}
		else
		{
			printf("No such command is found\n");
			continue;
		}
	memset(input_string,'\0',30);	
	}
}

void signal_handler(int signum)
{
	if(signum == SIGINT)
	{
		if(pid == 0)
		{
			printf("\n");
			printf("%s",prompt);
			fflush(stdout);
		}
	}
	else if(signum == SIGTSTP)
	{
		if(pid == 0)
		{
			printf("\n");
			printf("%s",prompt);
			fflush(stdout);
		}
		else
		{
			insert_at_first(&head,pid,input_string);
		}
	}
}

void sigchild_handler(int signum)
{
	waitpid(-1,NULL,WNOHANG);
}
