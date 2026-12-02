#include"inverted_search.h"
#include<stdio.h>
#include<ctype.h>
void display_database(Wlist *head[])
{  printf("---------------------------------------------------------\n");
   printf("---------------------------------------------------------\n");
    printf("INFO: Displaying the Database\n");
    printf("+-------+--------+------------+------------+------------+\n");
    printf("| Index | Word   | File Count | File Name  | Word Count |\n");
    printf("+-------+--------+------------+------------+------------+\n");

    for(int i = 0; i < 27; i++)
    {
        if(head[i] != NULL)
        {
            if(print_word_count(head[i]) == FAILURE)
            {
                printf("Error: Failed to display database\n");
                return;
            }
        }
    }

    printf("+-------+--------+------------+------------+------------+\n");
}
//display word count
int print_word_count(Wlist *head)
{
    while(head != NULL)
    {
        Ltable *Thead = head->Tlink;
        int flag = 1;

        while(Thead != NULL)
        {
            if(flag)
            {
                printf("| %-5d | %-6s | %-10d | %-10s | %-10d |\n",
                tolower((unsigned char)head->word[0]) % 97,
                head->word,
                head->file_count,
                Thead->file_name,
                Thead->word_count);

                flag = 0;
            }
            else
            {
                printf("| %-5s | %-6s | %-10s | %-10s | %-10d |\n",
                "", "", "", 
                Thead->file_name,
                Thead->word_count);
            }

            Thead = Thead->table_link;
        }

        printf("--------------------------------------------------------\n");

        head = head->link;
    }

    return SUCCESS;
}