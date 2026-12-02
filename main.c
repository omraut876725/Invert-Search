/*
===============================================================================
Project Name :Inverted Search
Name         : Om Raut
Date         : 01 December 2026
Batch ID     : 26019f_009
Language     : C

Description:
    This project implements an Inverted Index for efficient text search operations.
 *
 * It uses a hash table to map words to their occurrences across multiple files.
 * The implementation supports creating, displaying, searching, updating, and saving the inverted index.
 *
 * The files and their contents are provided through command-line arguments,
 * and the search results are displayed on the console.
	
===============================================================================
*/
 
 
#include "inverted_search.h"

int main(int argc, char *argv[])
{
    system("clear");

    // validation CLA
    if (argc <= 1)
    {
        printf("Enter the valid number of arguments\n");
        printf("./inverted.exe file1.txt file2.txt.......\n");
        return 0;
    } 
    //create the file linked list
    //declare a head pointer
    Flist *f_head = NULL;
    //array of structure wich is used to map the word count by alphabetically
    Wlist *head[27]={NULL};

    //vlidation of CLA(availability, content, repeatation)
    file_validation_n_file_list(&f_head, argv);
    if(f_head == NULL) //if LL is empty -- no file is added
    {
        printf("No files added to file linked list\n");
        printf("Hence the process will be terminated\n");
        return 1;
    }
    //prompt the menu for user
    //2. TODO -- create menu
    /*  
        1. Create Database
        2. Display Database
        3. Search Database
        4. Update Database
        5. Save Database
        6. Exit
    */
   
while (1)
{
    printf("\n");
    printf("*-------------------------------------------------------*\n");
    printf("                  INVERTED SEARCH                       \n");
    printf("*-------------------------------------------------------*\n");

    printf("1. Create Database\n");
    printf("2. Display Database\n");
    printf("3. Search Database\n");
    printf("4. Update Database\n");
    printf("5. Save Database\n");
    printf("6. Exit\n");

    printf("Enter the choice: ");

    int choice;
    scanf("%d", &choice);

    switch (choice)
    {
        case 1:
           // printf("Create database is selected\n");
            create_database(f_head,head);
            break;

        case 2:
          //  printf("Display database is selected\n");
            display_database(head);
            break;

        case 3:
            char search_word[WORD_SIZE];
            printf("Enter the word to search: ");
            scanf("%s", search_word);
            int index = tolower(search_word[0]) % 97;
        
            search(head[index], search_word);
            break;

        case 4:
             update_database(head,&f_head);
            break;

        case 5:
           save_database(head);
            break;

        case 6:
            printf("Exit is selected\n");
            return 0;

        default:
            printf("Invalid choice! Please enter 1 to 6.\n");
    }
}

    return 0;
}
