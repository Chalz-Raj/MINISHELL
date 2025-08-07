#include"main1.h"
int status;
extern Slist *head;
void execute_internal_commands(char *input_string)
{
	if(strcmp(input_string,"exit")==0)
	{
		exit(1);
	}
	if(strcmp(input_string,"pwd")==0)
	{
		char buff[30];
		printf("%s\n",getcwd(buff,30));
	}
	if(strcmp(input_string,"cd")==0)
	{
		chdir(input_string);
	}
	else if(strncmp(input_string,"cd ",3)==0)
	{
		chdir(input_string+3);
	}

	if(strcmp(input_string,"echo $SHELL")==0)
	{
		printf("%s\n",getenv("SHELL"));
	}
	if(strcmp(input_string,"echo $$")==0)
	{
		printf("%d\n",getpid());
	}
	if(strcmp(input_string," echo $?")==0)
	{
		printf("%d\n",WEXITSTATUS(status));
	}

	if(strcmp(input_string,"jobs") == 0)
	{
		print_list(head);
	}
	if(strcmp(input_string,"fg") == 0)
	{
		char cmd[30];
		int p = find_pid(&head,cmd);
		printf("Inside fg command is %s\n",cmd);
		if(p>0)
		{
			kill(p,SIGCONT);
			waitpid(p,&status,WUNTRACED);
			delete_first(&head);
		}
	}

	if(strcmp(input_string,"bg") == 0)
	{
		char cmd[30];
		int p = find_pid(&head,cmd);
		printf("Inside bg is %s\n",cmd);
		kill(p,SIGCONT);
		signal(SIGCHLD,sigchild_handler);
		delete_first(&head);
	}	
}
