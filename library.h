#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdlib.h>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

/* Fixed Admin Credentials */
#define ADMIN_USERNAME "admin123"
#define ADMIN_PASSWORD "Sanapo123@"

/* CSV File Names */
#define USER_FILE  "user.csv"
#define BOOK_FILE  "books.csv"
#define ISSUE_FILE "issues.csv"
#define TEMP_FILE  "temp.csv"
#define RULES_FILE "rule.csv"

/* Default Library Rules */
#define DEFAULT_LOAN_DAYS    14
#define DEFAULT_FINE_PER_DAY 10
#define DEFAULT_MAX_BORROW   3
#define DAY_SECONDS          86400L

struct User {
    int id;
    char username[50];
    char email[100];
    char password[50];
    char color[30];
    char role[20];
    char status[20];
};

struct Book {
    int id;
    char title[100];
    char author[100];
    int total;
    int available;
};

struct Trans {
    int id;
    int memberId;
    int bookId;
    long issueTime;
    long dueTime;
    long returnTime;
    int returned;
    int overdueDays;
    long fine;
};

/* Shared global library settings (defined once in common.c) */
extern int loanDays;
extern int finePerDay;
extern int maxIssueLimit;
extern char adminHash[20];

/* Function declarations */
int getch(void);
long getLateDays(long dueTime, long nowTime);
long calcFine(long dueTime, long nowTime);
void getPassword(char pass[], int max);
void encryptPassword(char input[], char output[]);
int hasComma(char text[]);
int checkEmail(char email[]);
int checkPassword(char password[]);
int sameIgnoreCase(char a[], char b[]);
int containsText(char text[], char keyword[]);
void readLine(char text[], int size);
int readInt();
void showDate(long t, char out[]);
int askYes(char question[]);
void showMenu(const char *title, const char *items[], int count);
void replaceFile(char target[]);
int readUser(FILE *fp, struct User *u);
void writeUser(FILE *fp, struct User *u);
int findUserById(int id, struct User *u);
int findUserByName(char username[], struct User *u);
int nextUserId();
void saveUser(struct User *newUser);
void getMemberName(int memberId, char name[]);
int readBook(FILE *fp, struct Book *b);
void writeBook(FILE *fp, struct Book *b);
int findBook(int id, struct Book *b);
void changeBook(int id, struct Book *newBook, int removeIt);
void printBookHeader();
void printBookRow(struct Book *b);
void getBookTitle(int bookId, char title[]);
int readTrans(FILE *fp, struct Trans *t);
void writeTrans(FILE *fp, struct Trans *t);
int findTrans(int id, struct Trans *t);
void saveTrans(struct Trans *newT);
int nextTransId();
int countActiveIssues(int memberId);
int countBookIssued(int bookId);
void saveRules();
void loadRules();
void changeRule(char name[], int *value, int min, int max);
void configureRules();
int listUsers(char role[], char status[], char keyword[]);
void approveLibrarian();
void toggleAccount(char role[], char activeStatus[]);
void manageStaff();
void manageMembers();
void generateReports();
void adminDashboard();
void addBook();
void viewBooks();
void updateBook();
void deleteBook();
void searchBooks();
int chooseBook(struct Book *b);
void viewIssuedBooks();
void viewReturnedBooks();
void calculateFine();
void viewFineRecords();
void manageFine();
void librarianDashboard();
void borrowBook(int memberId);
void myBorrowedBooks(int memberId);
void memberReturnBook(int memberId);
void viewMyFine(int memberId);
void memberDashboard(int memberId);
void registerUser(char role[]);
void registrationMenu();
int canLogin(struct User *u);
void loginUser(char role[]);
void adminLogin();
void loginMenu();
void ensureFile(char filename[]);
int main();

#endif
