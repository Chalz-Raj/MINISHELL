#include"main1.h"
extern int status;
int pid = 0;
void execute_external_commands(char *input_string)
{
	char *buff[25];
	char str[25];
	char ch;
	int p_flag = 0;
	int i = 0;
	int j = 0;
	while(*input_string)
	{
		if(*input_string =='|')
		{
			p_flag++;
		}
		if(*input_string != ' ' && *input_string != '\0' )
		{
			str[i++] = *input_string;
		}
		else
		{
			str[i] = '\0';
			printf("%s\n",str);
			i = 0;
			buff[j] = malloc(strlen(str)+1);
			strcpy(buff[j],str);
			j++;
		}
		input_string++;
	}
	str[i] = '\0';
	buff[j] = malloc(strlen(str)+1);
	strcpy(buff[j],str);
	printf("%s\n",*buff);
	j++;
	buff[j] = NULL;
  
	printf("pipe count is %d\n",p_flag);
	if(p_flag > 0)
	{
		pipe_fun(buff,p_flag);
	}
	else
	{
		execvp(buff[0],buff);
	}

	
}
