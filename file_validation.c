#include "inverted_search.h"
#include<stdlib.h>
#include<string.h>
#include <errno.h>
#include <stdio.h>
void file_validation_n_file_list(Flist **f_head, char *argv[])
{
    //validation of CLA(availability, content, repeatation)
    int i = 1, empty;
    while(argv[i] != NULL)
    {
        empty = isFileEmpty(argv[i]);//check file is empty or not
        if(empty == FILE_NOTAVAILABLE)
        {//file is not available
            printf("File %s is not available\n", argv[i]);
            printf("Hence we are not adding that file into LL\n");
            i++;
            //continue;
        }
        else if(empty == FILE_EMPTY)
        {
            printf("File %s is not having any content\n", argv[i]);
            i++;
            //continue;
        }
        else
        {
            //create the file linked list
            int status = to_create_list_of_files(f_head, argv[i]);
            if(status == SUCCESS)
            {
                printf("Successfully inserted %s file into file linked list\n", argv[i]);
            }
            else if(status == REPEATATION)
            {
                printf("%s file is already added so cannot be added\n", argv[i]);

            }
            else
            {
                printf("any other failures\n");
            }
            i++;
        }
    }
}
int to_create_list_of_files(Flist **head, char *name)
{
    //create the file linked list
    if(*head==NULL)
    {
        Flist *node=malloc(sizeof(Flist));
        if(node==NULL)
        {
            printf("ERROR:fail to creat node in create list of files\n");
            return FAILURE;
        }
        node->link=NULL;
        strcpy(node->file_name,name);
        *head=node;
        return SUCCESS;
    }
    Flist *tem=*head;
    while(tem!=NULL)
    {
        if(strcmp(tem->file_name,name)==0)
        {
            return REPEATATION;//file is already added so cannot be added
        }
        if(tem->link==NULL)
        {
           
          
              Flist *node=malloc(sizeof(Flist));
        if(node==NULL)
        {
            printf("ERROR:fail to creat node in create list of files\n");
            return FAILURE;
        }
        node->link=NULL;
        strcpy(node->file_name,name);
        tem->link=node;
        return SUCCESS;
             }
        
        tem=tem->link;
    }
     
}
int isFileEmpty(char *filename)//function to check the file is empty or not
{
    FILE *fptr = fopen(filename, "r");
    //file avaialability
    if(fptr == NULL)
    {
        
        if(errno == ENOENT)
        {
            return FILE_NOTAVAILABLE;
        }
    }
    //file is empty or not

    fseek(fptr, 0, SEEK_END);
    if(ftell(fptr) == 0)
    { fclose(fptr);
        return FILE_EMPTY;
    }
}
