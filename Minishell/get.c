#include"main1.h"

char *get_command(char *input_string)
{
	static char command[25];
        int i = 0;
		int j = 0;
        char ch;
        //char *command = malloc(100);

        while(input_string[j] != ' ' && input_string[j] != '\0')
        {
			command[i++] = input_string[j++];
		}
		command[i] ='\0';
//		printf("in get cmd : %s\n",command);
        return command;
}
