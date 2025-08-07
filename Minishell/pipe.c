#include"main1.h"

void pipe_fun(char **buff,int p_flag)
{
		
		int cmd_pos[p_flag+1];
		int cmd_count = 1;
		cmd_pos[0] = 0;
		int status;
		int pid;
		for(int i = 0 ; buff[i] != NULL ; i++)
		{
		//	printf("%s\n",buff[i]);
		//	printf("inside for\n");
			if(strcmp(buff[i],"|")==0)
			{
				buff[i] = NULL;
				//printf("%d\n",cmd_pos[j]);
				cmd_pos[cmd_count++] = i+1;
			}
		}

		//for(int i = 0;i<j;i++)
		//{
		//	printf("pos is %d\n",cmd_pos[i]);
		//}

		for(int i = 0;i<cmd_count; i++)
		{
			int fd[2];

			if(i<p_flag)
			{
				pipe(fd);
			}
			pid = fork();
			if(pid>0)
			{
				if(i<p_flag)
				{
					close(fd[1]);
					dup2(fd[0],0);
					close(fd[0]);
				}
			}
			else if(pid==0)
			{
				//dup2(fd[1],1);
				if(i<p_flag)
				{
					close(fd[0]);
					dup2(fd[1],1);
					//close(fd[1]);
				}
				execvp(buff[cmd_pos[i]],buff+cmd_pos[i]);
				exit(0);
			}
		}
		waitpid(pid,&status,0);
}


