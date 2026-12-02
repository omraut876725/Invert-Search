#include "inverted_search.h"
int update_database(Wlist *head[], Flist **f_head)
{
    char file_name[FNAME_SIZE];
    printf("Enter the file name to update the database: ");
    scanf("%s", file_name);
    //validation of CLA(availability, content, repeatation)
    int empty;
    empty = isFileEmpty(file_name);//check file is empty or not
    if(empty == FILE_NOTAVAILABLE)
    {//file is not available
        printf("File %s is not available\n", file_name);    
    printf("Hence we are not adding that file into LL\n");
    return FAILURE;
    }
    else if(empty == FILE_EMPTY)
    {
        printf("File %s is not having any content\n", file_name);
        return FAILURE;
    }
    else
    {
        //create the file linked list
        int status = to_create_list_of_files(f_head, file_name);
        if(status == SUCCESS)
        {
            printf("Successfully inserted %s file into file linked list\n", file_name);
            create_database(*f_head, head);
            return SUCCESS;
        }
        else if(status == REPEATATION)
        {
            printf("%s file is already added so cannot be added\n", file_name);
            return FAILURE;

        }
        else
        {
            printf("any other failures\n");
            return FAILURE;
        }
    }
    return SUCCESS;
}