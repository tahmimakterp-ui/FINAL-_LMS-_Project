#include "library.h"

int readBook(FILE *fp, struct Book *b)
{
    char line[300];
    while(fgets(line, sizeof(line), fp) != NULL)
    {
        if(sscanf(line, "%d,%99[^,],%99[^,],%d,%d",
                  &b->id, b->title, b->author, &b->total, &b->available) == 5)
            return 1;
    }
    return 0;
}

void writeBook(FILE *fp, struct Book *b)
{
    fprintf(fp, "%d,%s,%s,%d,%d\n",
            b->id, b->title, b->author, b->total, b->available);
}

int findBook(int id, struct Book *b)
{
    FILE *fp = fopen(BOOK_FILE, "r");
    if(fp == NULL) return 0;

    while(readBook(fp, b))
    {
        if(b->id == id)
        {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void changeBook(int id, struct Book *newBook, int removeIt)
{
    struct Book b;
    FILE *in = fopen(BOOK_FILE, "r");
    FILE *out = fopen(TEMP_FILE, "w");
    if(in == NULL || out == NULL)
    {
        if(in) fclose(in);
        if(out) fclose(out);
        return;
    }

    while(readBook(in, &b))
    {
        if(b.id == id)
        {
            if(removeIt) continue;
            b = *newBook;
        }
        writeBook(out, &b);
    }

    fclose(in);
    fclose(out);
    replaceFile(BOOK_FILE);
}

void printBookHeader()
{
    printf("%-6s %-28s %-22s %-6s %-9s\n",
           "ID", "Title", "Author", "Total", "Available");
    printf("-------------------------------------------------------------------------\n");
}

void printBookRow(struct Book *b)
{
    printf("%-6d %-28.28s %-22.22s %-6d %-9d\n",
           b->id, b->title, b->author, b->total, b->available);
}

void getBookTitle(int bookId, char title[])
{
    struct Book b;
    if(findBook(bookId, &b))
        strcpy(title, b.title);
    else
        strcpy(title, "(book removed)");
}

void addBook()
{
    struct Book b, old;
    FILE *fp;

    printf("\n========== ADD BOOK ==========\n");
    printf("Enter book ID: ");
    b.id = readInt();
    if(b.id <= 0 || findBook(b.id, &old))
    {
        printf("Invalid or duplicate ID!\n");
        return;
    }

    printf("Enter title: ");
    readLine(b.title, sizeof(b.title));
    if(strlen(b.title) == 0 || hasComma(b.title))
    {
        printf("Invalid title!\n");
        return;
    }

    printf("Enter author: ");
    readLine(b.author, sizeof(b.author));
    if(strlen(b.author) == 0 || hasComma(b.author))
    {
        printf("Invalid author!\n");
        return;
    }

    printf("Enter total copies: ");
    b.total = readInt();
    if(b.total <= 0)
    {
        printf("Invalid copies!\n");
        return;
    }

    b.available = b.total;
    fp = fopen(BOOK_FILE, "a");
    if(fp)
    {
        writeBook(fp, &b);
        fclose(fp);
        printf("Book added!\n");
    }
}

void viewBooks()
{
    struct Book b;
    int count = 0;
    FILE *fp = fopen(BOOK_FILE, "r");

    if(fp == NULL)
    {
        printf("\nNo books found!\n");
        return;
    }

    printf("\n=============================== ALL BOOKS ===============================\n");
    printBookHeader();
    while(readBook(fp, &b))
    {
        printBookRow(&b);
        count++;
    }
    printf("-------------------------------------------------------------------------\nTotal Titles: %d\n", count);
    fclose(fp);
}

void updateBook()
{
    struct Book b;
    char text[100];
    int id, issued, n;

    printf("\nEnter book ID to update: ");
    id = readInt();
    if(!findBook(id, &b))
    {
        printf("Book not found!\n");
        return;
    }

    issued = countBookIssued(id);
    printf("Current: %s | %s | Total: %d (Available: %d)\n",
           b.title, b.author, b.total, b.available);

    printf("New title (Enter to keep): ");
    readLine(text, sizeof(text));
    if(strlen(text) > 0)
    {
        if(hasComma(text)) { printf("No comma allowed!\n"); return; }
        strcpy(b.title, text);
    }

    printf("New author (Enter to keep): ");
    readLine(text, sizeof(text));
    if(strlen(text) > 0)
    {
        if(hasComma(text)) { printf("No comma allowed!\n"); return; }
        strcpy(b.author, text);
    }

    printf("New total copies (Enter to keep): ");
    readLine(text, sizeof(text));
    if(strlen(text) > 0)
    {
        if(sscanf(text, "%d", &n) != 1 || n < 1 || n < issued)
        {
            printf("Invalid total copies!\n");
            return;
        }
        b.total = n;
        b.available = n - issued;
    }

    changeBook(id, &b, 0);
    printf("Book updated!\n");
}

void deleteBook()
{
    struct Book b;
    char q[150];
    int id;

    printf("\nEnter book ID to delete: ");
    id = readInt();
    if(!findBook(id, &b))
    {
        printf("Book not found!\n");
        return;
    }

    if(countBookIssued(id) > 0)
    {
        printf("Book is currently issued and cannot be deleted!\n");
        return;
    }

    sprintf(q, "Delete \"%s\"?", b.title);
    if(!askYes(q)) return;

    changeBook(id, &b, 1);
    printf("Book deleted!\n");
}

void searchBooks()
{
    struct Book b;
    char keyword[100], idText[20];
    int count = 0;
    FILE *fp;

    printf("\nEnter Book ID or Title: ");
    readLine(keyword, sizeof(keyword));
    if(strlen(keyword) == 0) return;

    fp = fopen(BOOK_FILE, "r");
    if(fp == NULL) return;

    printBookHeader();
    while(readBook(fp, &b))
    {
        sprintf(idText, "%d", b.id);
        if(strcmp(idText, keyword) == 0 || containsText(b.title, keyword))
        {
            printBookRow(&b);
            count++;
        }
    }
    printf("-------------------------------------------------------------------------\nFound: %d\n", count);
    fclose(fp);
}

int chooseBook(struct Book *b)
{
    struct Book x;
    char keyword[100];
    int id, count = 0;
    FILE *fp;

    printf("Enter Book ID or Title: ");
    readLine(keyword, sizeof(keyword));
    if(strlen(keyword) == 0) return 0;

    if(sscanf(keyword, "%d", &id) == 1 && findBook(id, b))
        return 1;

    fp = fopen(BOOK_FILE, "r");
    if(fp == NULL) return 0;

    while(readBook(fp, &x))
    {
        if(containsText(x.title, keyword))
        {
            *b = x;
            count++;
        }
    }
    fclose(fp);

    if(count == 1) return 1;
    printf(count == 0 ? "Book not found!\n" : "Multiple matches found. Enter exact Book ID.\n");
    return 0;
}

