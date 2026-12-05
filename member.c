#include "library.h"

void borrowBook(int memberId)
{
    struct Book b;
    struct User u;
    struct Trans t;
    char issueDate[20], dueDate[20];
    long now;
    FILE *fp;

    printf("\n========== BORROW BOOK ==========\n");
    if(!chooseBook(&b)) return;

    printBookHeader();
    printBookRow(&b);

    if(b.available <= 0)
    {
        printf("No copies available!\n");
        return;
    }

    if(!findUserById(memberId, &u) || strcmp(u.status, "Active") != 0)
    {
        printf("Your account is not active!\n");
        return;
    }

    if(countActiveIssues(memberId) >= maxIssueLimit)
    {
        printf("Borrow limit reached (%d books max)!\n", maxIssueLimit);
        return;
    }

    if(!askYes("Confirm borrowing")) return;

    now = (long)time(NULL);
    t.id = nextTransId();
    t.memberId = memberId;
    t.bookId = b.id;
    t.issueTime = now;
    t.dueTime = now + (long)loanDays * DAY_SECONDS;
    t.returnTime = 0;
    t.returned = 0;
    t.overdueDays = 0;
    t.fine = 0;

    fp = fopen(ISSUE_FILE, "a");
    if(fp)
    {
        writeTrans(fp, &t);
        fclose(fp);
    }

    b.available--;
    changeBook(b.id, &b, 0);

    showDate(t.issueTime, issueDate);
    showDate(t.dueTime, dueDate);
    printf("Issued! Trans ID: %d | Issue: %s | Due: %s\n", t.id, issueDate, dueDate);
}

void myBorrowedBooks(int memberId)
{
    struct Trans t;
    struct Book b;
    char issueDate[20], dueDate[20];
    int count = 0;
    long now = (long)time(NULL);
    FILE *fp = fopen(ISSUE_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo borrowed books.\n");
        return;
    }

    while(readTrans(fp, &t))
    {
        if(t.returned != 0 || t.memberId != memberId) continue;

        if(count == 0)
        {
            printf("\n%-7s %-24s %-16s %-11s %-11s %s\n",
                   "BookID", "Title", "Author", "Issue", "Due", "Status");
            printf("-----------------------------------------------------------------------------\n");
        }

        if(!findBook(t.bookId, &b))
        {
            strcpy(b.title, "(book removed)");
            strcpy(b.author, "-");
        }

        showDate(t.issueTime, issueDate);
        showDate(t.dueTime, dueDate);
        printf("%-7d %-24.24s %-16.16s %-11s %-11s %s\n",
               t.bookId, b.title, b.author, issueDate, dueDate,
               now > t.dueTime ? "Overdue" : "Issued");
        count++;
    }

    if(count == 0) printf("\nNo active borrowed books.\n");
    fclose(fp);
}

void memberReturnBook(int memberId)
{
    struct Trans t, found;
    struct Book b;
    char keyword[100], idText[20], title[100], returnDate[20];
    int matched = 0;
    FILE *fp;

    printf("\n========== RETURN BOOK ==========\n");

    if(countActiveIssues(memberId) == 0)
    {
        printf("You have no borrowed books to return.\n");
        return;
    }

    myBorrowedBooks(memberId);

    printf("\nEnter Book ID or Title to return: ");
    readLine(keyword, sizeof(keyword));
    if(strlen(keyword) == 0) return;

    fp = fopen(ISSUE_FILE, "r");
    if(fp == NULL)
    {
        printf("No records found!\n");
        return;
    }

    while(readTrans(fp, &t))
    {
        if(t.returned != 0 || t.memberId != memberId) continue;

        getBookTitle(t.bookId, title);
        sprintf(idText, "%d", t.bookId);
        if(strcmp(idText, keyword) == 0 || containsText(title, keyword))
        {
            found = t;
            matched = 1;
            break;
        }
    }
    fclose(fp);

    if(!matched)
    {
        printf("You have not borrowed any book matching that ID or title!\n");
        return;
    }

    getBookTitle(found.bookId, title);
    {
        char q[150];
        sprintf(q, "Return \"%s\"", title);
        if(!askYes(q)) return;
    }

    found.returnTime = (long)time(NULL);
    found.returned = 1;
    found.overdueDays = (int)getLateDays(found.dueTime, found.returnTime);
    found.fine = calcFine(found.dueTime, found.returnTime);
    saveTrans(&found);

    if(findBook(found.bookId, &b) && b.available < b.total)
    {
        b.available++;
        changeBook(b.id, &b, 0);
    }

    showDate(found.returnTime, returnDate);
    printf("Book returned on %s | Overdue: %d day(s) | Fine: %ld Taka\n",
           returnDate, found.overdueDays, found.fine);
}

void viewMyFine(int memberId)
{
    struct Trans t;
    char title[100], dueDate[20];
    int count = 0;
    long days, fine, total = 0, now = (long)time(NULL);
    FILE *fp = fopen(ISSUE_FILE, "r");

    if(fp == NULL)
    {
        printf("\nYou have no fines.\n");
        return;
    }

    while(readTrans(fp, &t))
    {
        if(t.memberId != memberId) continue;

        if(t.returned)
        {
            days = t.overdueDays;
            fine = t.fine;
        }
        else
        {
            days = getLateDays(t.dueTime, now);
            fine = calcFine(t.dueTime, now);
        }

        if(days <= 0) continue;

        if(count == 0)
        {
            printf("\n%-24s %-11s %-8s %s\n", "Book Title", "Due Date", "Overdue", "Fine");
            printf("--------------------------------------------------------\n");
        }

        getBookTitle(t.bookId, title);
        showDate(t.dueTime, dueDate);
        printf("%-24.24s %-11s %-8ld %ld Taka\n", title, dueDate, days, fine);
        count++;
        total += fine;
    }

    if(count == 0)
        printf("\nYou have no fines.\n");
    else
        printf("--------------------------------------------------------\nTotal Fine: %ld Taka\n", total);
    fclose(fp);
}

void memberDashboard(int memberId)
{
    const char *items[] = {"Search Book", "View All Books", "Borrow Book",
                           "My Borrowed Books", "Return Book", "View Fine", "Logout"};
    int choice;

    do
    {
        showMenu("MEMBER DASHBOARD", items, 7);
        choice = readInt();
        switch(choice)
        {
            case 1: searchBooks(); break;
            case 2: viewBooks(); break;
            case 3: borrowBook(memberId); break;
            case 4: myBorrowedBooks(memberId); break;
            case 5: memberReturnBook(memberId); break;
            case 6: viewMyFine(memberId); break;
            case 7: printf("\nMember logged out.\n"); break;
            default: printf("\nInvalid choice!\n");
        }
    } while(choice != 7);
}

