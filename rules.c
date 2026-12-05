#include "library.h"

void saveRules()
{
    FILE *fp = fopen(RULES_FILE, "w");
    if(fp == NULL) return;

    fprintf(fp, "loan_days,%d\n", loanDays);
    fprintf(fp, "fine_per_day,%d\n", finePerDay);
    fprintf(fp, "max_borrow_limit,%d\n", maxIssueLimit);
    fclose(fp);
}

void loadRules()
{
    char line[200], key[50];
    int n;
    FILE *fp = fopen(RULES_FILE, "r");

    if(fp == NULL)
    {
        saveRules();
        return;
    }

    while(fgets(line, sizeof(line), fp) != NULL)
    {
        if(sscanf(line, "%49[^,],%d", key, &n) != 2)
            continue;
        if(strcmp(key, "loan_days") == 0 && n >= 1 && n <= 90)
            loanDays = n;
        else if(strcmp(key, "fine_per_day") == 0 && n >= 0 && n <= 1000)
            finePerDay = n;
        else if(strcmp(key, "max_borrow_limit") == 0 && n >= 1 && n <= 20)
            maxIssueLimit = n;
    }
    fclose(fp);
}

void changeRule(char name[], int *value, int min, int max)
{
    int n;
    printf("\nCurrent %s: %d\nEnter new value (%d-%d): ", name, *value, min, max);
    n = readInt();

    if(n < min || n > max)
    {
        printf("Invalid value!\n");
        return;
    }

    *value = n;
    saveRules();
    printf("Updated and saved.\n");
}

void configureRules()
{
    const char *items[] = {"Maximum Borrowing Limit", "Borrowing Duration",
                           "Fine Per Day", "Back"};
    int choice;

    do
    {
        showMenu("CONFIGURE LIBRARY RULES", items, 4);
        choice = readInt();
        switch(choice)
        {
            case 1: changeRule("Max Borrow Limit", &maxIssueLimit, 1, 20); break;
            case 2: changeRule("Borrowing Days", &loanDays, 1, 90); break;
            case 3: changeRule("Fine Per Day", &finePerDay, 0, 1000); break;
            case 4: break;
            default: printf("\nInvalid choice!\n");
        }
    } while(choice != 4);
}

