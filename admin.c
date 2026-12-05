#include "library.h"

int listUsers(char role[], char status[], char keyword[])
{
    struct User u;
    char idText[20];
    int count = 0;
    FILE *fp = fopen(USER_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo users found!\n");
        return 0;
    }

    printf("\n%-6s %-20s %-30s %s\n", "ID", "Name", "Email", "Status");
    printf("------------------------------------------------------------------------\n");

    while(readUser(fp, &u))
    {
        sprintf(idText, "%d", u.id);
        if(strcmp(u.role, role) != 0) continue;
        if(status[0] != '\0' && strcmp(u.status, status) != 0) continue;
        if(keyword[0] != '\0' && strcmp(idText, keyword) != 0 &&
           !containsText(u.username, keyword))
            continue;

        printf("%-6d %-20.20s %-30.30s %s\n", u.id, u.username, u.email, u.status);
        count++;
    }

    printf("------------------------------------------------------------------------\nTotal: %d\n", count);
    fclose(fp);
    return count;
}

void approveLibrarian()
{
    struct User u;
    int id, choice;

    if(listUsers("Librarian", "Pending", "") == 0)
        return;

    printf("Enter Librarian ID: ");
    id = readInt();

    if(!findUserById(id, &u) || strcmp(u.role, "Librarian") != 0 ||
       strcmp(u.status, "Pending") != 0)
    {
        printf("Pending Librarian not found!\n");
        return;
    }

    printf("1. Approve\n2. Reject\n3. Cancel\nEnter choice: ");
    choice = readInt();

    if(choice == 1)
    {
        strcpy(u.status, "Approved");
        saveUser(&u);
        printf("Approved!\n");
    }
    else if(choice == 2)
    {
        strcpy(u.status, "Rejected");
        saveUser(&u);
        printf("Rejected!\n");
    }
    else
        printf("Cancelled.\n");
}

void toggleAccount(char role[], char activeStatus[])
{
    struct User u;
    char q[80];
    int id;

    listUsers(role, "", "");
    printf("Enter %s ID: ", role);
    id = readInt();

    if(!findUserById(id, &u) || strcmp(u.role, role) != 0)
    {
        printf("Account not found!\n");
        return;
    }

    if(strcmp(u.status, activeStatus) == 0)
    {
        sprintf(q, "Deactivate %s?", u.username);
        if(!askYes(q)) return;
        strcpy(u.status, "Deactivated");
    }
    else if(strcmp(u.status, "Deactivated") == 0)
    {
        sprintf(q, "Activate %s?", u.username);
        if(!askYes(q)) return;
        strcpy(u.status, activeStatus);
    }
    else
    {
        printf("Status cannot be toggled now.\n");
        return;
    }

    saveUser(&u);
    printf("Status updated to %s.\n", u.status);
}

void manageStaff()
{
    const char *items[] = {"View Librarians", "Pending Librarians",
                           "Approve / Reject Librarian",
                           "Activate / Deactivate Librarian", "Back"};
    int choice;

    do
    {
        showMenu("MANAGE STAFF ACCOUNTS", items, 5);
        choice = readInt();
        switch(choice)
        {
            case 1: listUsers("Librarian", "", ""); break;
            case 2: listUsers("Librarian", "Pending", ""); break;
            case 3: approveLibrarian(); break;
            case 4: toggleAccount("Librarian", "Approved"); break;
            case 5: break;
            default: printf("\nInvalid choice!\n");
        }
    } while(choice != 5);
}

void manageMembers()
{
    const char *items[] = {"View All Members", "Search Member",
                           "Activate / Deactivate Member", "Back"};
    char keyword[50];
    int choice;

    do
    {
        showMenu("MANAGE MEMBER ACCOUNTS", items, 4);
        choice = readInt();
        switch(choice)
        {
            case 1:
                listUsers("Member", "", "");
                break;
            case 2:
                printf("\nEnter Member ID or Name: ");
                readLine(keyword, sizeof(keyword));
                if(strlen(keyword) > 0)
                    listUsers("Member", "", keyword);
                break;
            case 3:
                toggleAccount("Member", "Active");
                break;
            case 4:
                break;
            default:
                printf("\nInvalid choice!\n");
        }
    } while(choice != 4);
}

void generateReports()
{
    struct Book b;
    struct Trans t;
    struct User u;
    int titles = 0, totalCopies = 0, availCopies = 0;
    int issued = 0, returned = 0, members = 0, librarians = 0;
    FILE *fp;

    fp = fopen(BOOK_FILE, "r");
    if(fp)
    {
        while(readBook(fp, &b))
        {
            titles++;
            totalCopies += b.total;
            availCopies += b.available;
        }
        fclose(fp);
    }

    fp = fopen(ISSUE_FILE, "r");
    if(fp)
    {
        while(readTrans(fp, &t))
        {
            if(t.returned == 0) issued++;
            else returned++;
        }
        fclose(fp);
    }

    fp = fopen(USER_FILE, "r");
    if(fp)
    {
        while(readUser(fp, &u))
        {
            if(strcmp(u.role, "Member") == 0) members++;
            else if(strcmp(u.role, "Librarian") == 0) librarians++;
        }
        fclose(fp);
    }

    printf("\n========== LIBRARY REPORT ==========\n");
    printf("Book Titles          : %d\n", titles);
    printf("Total Book Copies    : %d\n", totalCopies);
    printf("Available Copies     : %d\n", availCopies);
    printf("Currently Issued     : %d\n", issued);
    printf("Total Returned       : %d\n", returned);
    printf("Registered Members   : %d\n", members);
    printf("Registered Librarians: %d\n", librarians);
}

void adminDashboard()
{
    const char *items[] = {"Manage Staff Accounts", "Manage Member Accounts",
                           "Configure Library Rules", "Generate Reports", "Logout"};
    int choice;

    do
    {
        showMenu("ADMIN DASHBOARD", items, 5);
        choice = readInt();
        switch(choice)
        {
            case 1: manageStaff(); break;
            case 2: manageMembers(); break;
            case 3: configureRules(); break;
            case 4: generateReports(); break;
            case 5: printf("\nAdmin logged out.\n"); break;
            default: printf("\nInvalid choice!\n");
        }
    } while(choice != 5);
}

