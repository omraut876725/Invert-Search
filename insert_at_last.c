#include "inverted_search.h"
#include<stdlib.h>
extern char *file_name;
int insert_at_last(Wlist **head, data_t *data)//function to insert the word at last of the linked list
{
    Wlist *new=malloc(sizeof(Wlist));
    if(new==NULL)
    {
        printf("Error:fail to insert last\n");
        return FAILURE;
    }
    new->file_count=1;
    strcpy(new->word, data);
    new->Tlink = NULL;
    new->link=NULL;
    if(update_link_table(&new)==FAILURE)
    {
        return FAILURE;
    }
    if(*head==NULL)
        {
            *head=new;
           
            return SUCCESS;
        }
   Wlist *tem=*head;
  while(tem->link!=NULL)
  {
    tem=tem->link;
  }
  tem->link=new;
  
  return SUCCESS;
}
int update_link_table(Wlist **head)//function to update the link table of the word node
{
    Ltable *new=malloc(sizeof(Ltable));
    if(new==NULL)
    {
        return FAILURE;
    }
   new->word_count=1;
   strcpy(new->file_name,file_name);
   new->table_link=NULL;
(*head)->Tlink = new;//linking the link table to the word node
return SUCCESS;
}