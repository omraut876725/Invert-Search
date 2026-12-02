#include "inverted_search.h"

int  save_database(Wlist *head[])
{
    FILE *fptr = fopen("database.txt", "w");
    if (fptr == NULL)
    {
        printf("Error: Unable to create database.txt\n");
        return FAILURE;
    }

    for (int i = 0; i < 27; i++)
    {
        if (head[i] != NULL)
        {
            Wlist *current_word = head[i];
            while (current_word != NULL)
            {
                write_databasefile(current_word, &fptr);
                current_word = current_word->link;
            }
        }
    }

    fclose(fptr);
    printf("INFO: Database saved to database.txt\n");
    return SUCCESS;
}
void write_databasefile(Wlist *head, FILE** databasefile)
{
    Ltable *Thead = head->Tlink;
    while (Thead != NULL)
    {
        fprintf(*databasefile,"%d %s %d %s %d\n", tolower((unsigned char)head->word[0]) % 97, head->word, head->file_count, 
        Thead->file_name, Thead->word_count);
        Thead = Thead->table_link;
    }
}