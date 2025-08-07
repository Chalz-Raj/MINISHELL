#include"main1.h"

int insert_at_first(Slist **head, int pid , char*input_string)
{
	Slist *new = (Slist *)malloc(sizeof(Slist));
	if(new == NULL)
	{
		printf("Memory not allocated\n");
		perror("new");
		return 1;
	}
	new->pid = pid;
	strcpy(new->command,input_string);
	new->link = NULL;
	if(*head == NULL)
	{

		*head = new;
		return 0;
	}
	else
	{
		Slist *temp = *head;
		*head = new;
		new->link = temp;
		return 0;
	}

}

int delete_first(Slist **head)
{
	if(*head == NULL)
	{
		printf("List is empty\n");
		return 1;
	}
	Slist *temp = *head;
	*head = (*head)->link;
	free(temp);
	return 0;
}

void print_list(Slist *head)
{
	if(head == NULL)
	{
		printf("List is empty\n");
		return;
	}
	else
	{
		while(head)
		{
			printf("PID NUM is %d\n",head->pid);
			printf("Command is %s\n",head->command);
			head = head->link;
			printf("\n");
		}
	}
}

int find_pid(Slist **head, char *command)
{
	if(*head == NULL)
	{
		return -1;
	}
	else
	{
		strcpy(command,(*head)->command);

	}
	return (*head)->pid;
}
