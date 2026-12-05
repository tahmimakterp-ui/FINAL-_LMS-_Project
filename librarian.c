#include "library.h"

void viewIssuedBooks()
{
    struct Trans t;
    char title[100], name[50], issueDate[20], dueDate[20];
    int count = 0;
    long now = (long)time(NULL);
    FILE *fp = fopen(ISSUE_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo issued books!\n");
        return;
    }

    printf("\n%-7s %-6s %-12s %-6s %-18s %-11s %-11s %s\n",
           "TransID", "MemID", "Member", "BookID", "Title", "Issue", "Due", "Status");
    printf("------------------------------------------------------------------------------------\n");

    while(readTrans(fp, &t))
    {
        if(t.returned != 0) continue;
        getBookTitle(t.bookId, title);
        getMemberName(t.memberId, name);
        showDate(t.issueTime, issueDate);
        showDate(t.dueTime, dueDate);

        printf("%-7d %-6d %-12.12s %-6d %-18.18s %-11s %-11s %s\n",
               t.id, t.memberId, name, t.bookId, title, issueDate, dueDate,
               now > t.dueTime ? "Overdue" : "Issued");
        count++;
    }
    printf("------------------------------------------------------------------------------------\nTotal Issued: %d\n", count);
    fclose(fp);
}

void viewReturnedBooks()
{
    struct Trans t;
    char title[100], name[50], issueDate[20], dueDate[20], returnDate[20];
    int count = 0;
    long total = 0;
    FILE *fp = fopen(ISSUE_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo return records found!\n");
        return;
    }

    printf("\n%-7s %-6s %-12s %-18s %-11s %-11s %-11s %-8s %s\n",
           "TransID", "MemID", "Member", "Title", "Issue", "Due", "Returned", "Overdue", "Fine");
    printf("-------------------------------------------------------------------------------------------------\n");

    while(readTrans(fp, &t))
    {
        if(t.returned == 0) continue;

        getBookTitle(t.bookId, title);
        getMemberName(t.memberId, name);
        showDate(t.issueTime, issueDate);
        showDate(t.dueTime, dueDate);
        showDate(t.returnTime, returnDate);

        printf("%-7d %-6d %-12.12s %-18.18s %-11s %-11s %-11s %-8d %ld Taka\n",
               t.id, t.memberId, name, title, issueDate, dueDate, returnDate,
               t.overdueDays, t.fine);
        count++;
        total += t.fine;
    }

    if(count == 0)
        printf("No books have been returned yet.\n");
    printf("-------------------------------------------------------------------------------------------------\n");
    printf("Total Returned: %d | Total Fine: %ld Taka\n", count, total);
    fclose(fp);
}

void calculateFine()
{
    struct Trans t;
    long endTime, days, fine;
    int id;

    printf("\nEnter Transaction ID: ");
    id = readInt();
    if(!findTrans(id, &t))
    {
        printf("Transaction not found!\n");
        return;
    }

    endTime = t.returned ? t.returnTime : (long)time(NULL);
    days = getLateDays(t.dueTime, endTime);
    fine = calcFine(t.dueTime, endTime);

    printf("Overdue Days: %ld | Fine Per Day: %d Taka | Total Fine: %ld Taka\n",
           days, finePerDay, fine);
}

void viewFineRecords()
{
    struct Trans t;
    char name[50], title[100];
    int memberId, count = 0;
    long total = 0;
    FILE *fp = fopen(ISSUE_FILE, "r");

    if(fp == NULL) return;

    printf("\nEnter Member ID (0 for all): ");
    memberId = readInt();

    printf("\n%-7s %-6s %-14s %-20s %-8s %s\n",
           "TransID", "MemID", "Member", "Book Title", "Overdue", "Fine");
    printf("--------------------------------------------------------------------\n");

    while(readTrans(fp, &t))
    {
        if(!t.returned || t.overdueDays <= 0) continue;
        if(memberId > 0 && t.memberId != memberId) continue;

        getMemberName(t.memberId, name);
        getBookTitle(t.bookId, title);
        printf("%-7d %-6d %-14.14s %-20.20s %-8d %ld Taka\n",
               t.id, t.memberId, name, title, t.overdueDays, t.fine);
        count++;
        total += t.fine;
    }
    printf("--------------------------------------------------------------------\nTotal Fine: %ld Taka (%d records)\n", total, count);
    fclose(fp);
}

void manageFine()
{
    const char *items[] = {"Calculate Fine", "View Fine Records", "Back"};
    int choice;

    do
    {
        showMenu("MANAGE FINE", items, 3);
        choice = readInt();
        switch(choice)
        {
            case 1: calculateFine(); break;
            case 2: viewFineRecords(); break;
            case 3: break;
            default: printf("\nInvalid choice!\n");
        }
    } while(choice != 3);
}

void librarianDashboard()
{
    const char *items[] = {"Add Book", "View All Books", "Update Book",
                           "Delete Book", "Search Book", "View Issued Books",
                           "Return Book Information", "Manage Fine", "Logout"};
    int choice;

    do
    {
        showMenu("LIBRARIAN DASHBOARD", items, 9);
        choice = readInt();
        switch(choice)
        {
            case 1: addBook(); break;
            case 2: viewBooks(); break;
            case 3: updateBook(); break;
            case 4: deleteBook(); break;
            case 5: searchBooks(); break;
            case 6: viewIssuedBooks(); break;
            case 7: viewReturnedBooks(); break;
            case 8: manageFine(); break;
            case 9: printf("\nLibrarian logged out.\n"); break;
            default: printf("\nInvalid choice!\n");
        }
    } while(choice != 9);
}

