#include"main1.h"

extern char *external_commands[200];

int check_command_type(char *command)
{
        char *builtins[] = {"echo","jobs","fg","bg","printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
                                                "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
                                                "exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help",NULL};


		for(int i = 0; builtins[i] != NULL;i++)
		{
			if(strcmp(command,builtins[i])==0)
			{
				return BUILTIN;
			}
		
		}
		//	printf("cmd in exe 1: %s\n",command);
		for(int i = 0;external_commands[i]!= NULL;i++)
		{
		    //printf("cmd in exe 1: %s\n",command);
			//printf("ex : %s\n",external_commands[i]);
			if(strncmp(command,external_commands[i],strlen(command))==0)
			{
				return EXTERNAL;
			}
		}

		return NO_COMMAND;

}
