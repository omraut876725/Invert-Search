#include "inverted_search.h"

char *file_name;
void create_database(Flist *f_head, Wlist *head[])
{
    while(f_head)
    {
       //read file one after another and creat DB
     if(read_datafile(f_head,head,f_head->file_name)==FAILURE)
     {
       printf("Error:fail to read data file\n");
       return ;
     }
      //traverse the f_head
     f_head=f_head->link;
        
    }
    printf("INFO:Successfully Created the Database\n");

}
int read_datafile(Flist *file, Wlist *head[], char *filename)
{//function to read the data file and create the database
    
    FILE *fptr=fopen(filename,"r");
    file_name=filename;
    if (fptr == NULL)
{
    printf("ERROR: Unable to open %s\n", filename);
    return FAILURE;
}
    char word[WORD_SIZE];
   
    while(fscanf(fptr,"%s",word)!=EOF)
    {
        int flag=1;
     int index=tolower(word[0])%97;//index of the word in the array of structure
     if(!(index>=0&&index<=25))//if the word is not starting with an alphabet
     {
        index=27;
     }
     if(head[index]==NULL)
     {
        Wlist *new=malloc(sizeof(Wlist));
        if(new==NULL)
        {
            printf("Error:fail to add the word \n");
            return 0;
        }
        new->file_count=1;
        strcpy(new->word,word);
        new->link=NULL;
        head[index]=new;
         if(update_link_table(&new)==FAILURE)
    {
        return FAILURE;
    }
    continue;
    } 
     if(head[index]!=NULL)
     {
      Wlist *tem=head[index];
      while(tem!=NULL)
      {
        if(strcmp(tem->word,word)==0)
        {
            // if word found duplicate
          update_word_count(&tem,filename);

          flag=0;
          break;
        }
        tem=tem->link;
      }
     }
     if(flag==1)
     {
       insert_at_last(&head[index],word);
     }
    }
    fclose(fptr);
    return SUCCESS;
}

int update_word_count(Wlist ** head, char * file_name)
{
  Ltable *temp=(*head)->Tlink;
  while(temp!=NULL)
  {
    if(strcmp(file_name,temp->file_name)==0)
    {
        (temp->word_count)++;
       return SUCCESS;
    }
    if(temp->table_link==NULL)
    {
        Ltable *new=malloc(sizeof(Ltable));
        if(new==NULL)
        {
            return FAILURE;
        }
        new->word_count=1;
       strcpy(new->file_name,file_name);
        new->table_link=NULL;
        temp->table_link=new;
        (*head)->file_count++;
        return SUCCESS;
    }
    temp=temp->table_link;
  }
  return SUCCESS;
}