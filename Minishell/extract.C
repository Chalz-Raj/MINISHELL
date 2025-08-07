
#include"main1.h"

void extract_external_commands(char **external_commands)
{

	//char **external_commands = malloc(sizeof(char *) * 200);
        int fd = open("external_commands.txt",O_RDONLY);
        if(fd == -1)
        {
                perror("External file not found");
           
        }
        char buff[100],data;
        int ret = 0;
        int i = 0,j=0;

		while((ret =read(fd,&data,1)) >0)
		{
			if(data != '\n')
			{
				buff[i] = data;
				i++;
			}
			else
			{

				buff[i] = '\0';
				i = 0;
				external_commands[j] = malloc(20);
				strcpy(external_commands[j], buff);
				j++;
			}
		}
		external_commands[j] = NULL;
		j = 0;
	//	while(external_commands[j] != NULL)
	//	{
	//		printf("external : %s\n",external_commands[j]);
	//		j++;
	//	}
		//	return external_commands;
}
