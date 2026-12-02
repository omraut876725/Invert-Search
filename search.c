#include "inverted_search.h"
int search(Wlist *head, char *word)
{
    if(head==NULL)
    {
        printf("Database is empty\n");
        return 0;
    }
    while(head!=NULL)
    {
        if(strcmp(head->word,word)==0)
        {
            printf("Word found in the database\n");
            printf("Word: %s\n",head->word);
            printf("File Count: %d\n",head->file_count);
            Ltable *Thead=head->Tlink;
            while(Thead!=NULL)
            {
                printf("File Name: %s\n",Thead->file_name);
                printf("Word Count: %d\n",Thead->word_count);
                Thead=Thead->table_link;
            }
            return 1;
        }
        head=head->link;
    }
    printf("%s not found in the database\n", word);
    return 0;
}