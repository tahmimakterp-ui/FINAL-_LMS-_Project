#include "library.h"

void ensureFile(char filename[])
{
    FILE *fp = fopen(filename, "r");
    if(fp == NULL)
    {
        fp = fopen(filename, "w");
        if(fp) fclose(fp);
    }
    else
        fclose(fp);
}

int main()
{
    int choice;

    ensureFile(USER_FILE);
    ensureFile(BOOK_FILE);
    ensureFile(ISSUE_FILE);
    loadRules();
    encryptPassword(ADMIN_PASSWORD, adminHash);

    do
    {
        printf("\n====================================\n");
        printf("     LIBRARY MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Registration\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        choice = readInt();

        switch(choice)
        {
            case 1: registrationMenu(); break;
            case 2: loginMenu(); break;
            case 3: printf("\nThank you!\n"); break;
            default: printf("\nInvalid choice!\n");
        }
    } while(choice != 3);

    return 0;
}

