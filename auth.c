#include "library.h"

void registerUser(char role[])
{
    struct User u, other;
    char confirmPass[50];
    FILE *fp;

    printf("\n========== REGISTRATION (%s) ==========\n", role);
    printf("Enter username: ");
    scanf("%49s", u.username);

    if(sameIgnoreCase(u.username, ADMIN_USERNAME) || sameIgnoreCase(u.username, "Admin") ||
       hasComma(u.username) || findUserByName(u.username, &other))
    {
        printf("Invalid or existing username!\n");
        return;
    }

    printf("Enter email: ");
    scanf("%99s", u.email);
    if(!checkEmail(u.email) || hasComma(u.email))
    {
        printf("Invalid email!\n");
        return;
    }

    printf("Enter password: ");
    getPassword(u.password, 50);
    if(!checkPassword(u.password) || hasComma(u.password))
    {
        printf("Password must be 6+ chars with upper, lower, digit & special char (@#$!).\n");
        return;
    }

    printf("Confirm password: ");
    getPassword(confirmPass, 50);
    if(strcmp(u.password, confirmPass) != 0)
    {
        printf("Passwords do not match!\n");
        return;
    }

    printf("Enter favorite color: ");
    scanf("%29s", u.color);
    if(hasComma(u.color))
    {
        printf("Comma not allowed!\n");
        return;
    }

    u.id = nextUserId();
    strcpy(u.role, role);
    strcpy(u.status, strcmp(role, "Librarian") == 0 ? "Pending" : "Active");
    encryptPassword(u.password, u.password);

    fp = fopen(USER_FILE, "a");
    if(fp)
    {
        writeUser(fp, &u);
        fclose(fp);
        printf("Registered successfully! ID: %d\n", u.id);
        if(strcmp(role, "Librarian") == 0)
            printf("Wait for Admin approval before logging in.\n");
    }
}

void registrationMenu()
{
    int choice;
    do
    {
        printf("\n1. Register as Member\n2. Register as Librarian\n3. Back\nEnter choice: ");
        choice = readInt();
        switch(choice)
        {
            case 1: registerUser("Member"); break;
            case 2: registerUser("Librarian"); break;
            case 3: break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 3);
}

int canLogin(struct User *u)
{
    if(strcmp(u->status, "Pending") == 0)
    {
        printf("\nPending Admin approval.\n");
        return 0;
    }
    if(strcmp(u->status, "Rejected") == 0)
    {
        printf("\nRegistration rejected by Admin.\n");
        return 0;
    }
    if(strcmp(u->status, "Deactivated") == 0)
    {
        printf("\nAccount is deactivated.\n");
        return 0;
    }
    return 1;
}

void loginUser(char role[])
{
    struct User u;
    char username[50], password[50], answer[30];
    int found = 0, attempts = 0;
    FILE *fp;

    printf("\n========== LOGIN AS %s ==========\n", role);
    printf("Enter username: ");
    scanf("%49s", username);

    fp = fopen(USER_FILE, "r");
    if(fp == NULL)
    {
        printf("No users found!\n");
        return;
    }

    while(readUser(fp, &u))
    {
        if(strcmp(u.username, username) == 0 && strcmp(u.role, role) == 0)
        {
            found = 1;
            break;
        }
    }
    fclose(fp);

    if(!found)
    {
        printf("Account not found!\n");
        return;
    }

    if(!canLogin(&u))
        return;

    while(attempts < 3)
    {
        printf("Enter password: ");
        getPassword(password, 50);
        encryptPassword(password, password);

        if(strcmp(password, u.password) == 0)
        {
            printf("\nLogin successful!\n");
            if(strcmp(role, "Librarian") == 0) librarianDashboard();
            else memberDashboard(u.id);
            return;
        }
        attempts++;
        printf("Wrong password! Attempts left: %d\n", 3 - attempts);
    }

    printf("\nSecurity Question - Favorite color: ");
    scanf("%29s", answer);
    if(strcmp(answer, u.color) == 0)
    {
        printf("Enter password again: ");
        getPassword(password, 50);
        encryptPassword(password, password);
        if(strcmp(password, u.password) == 0)
        {
            printf("\nLogin successful!\n");
            if(strcmp(role, "Librarian") == 0) librarianDashboard();
            else memberDashboard(u.id);
            return;
        }
    }

    printf("Login failed!\n");
}

void adminLogin()
{
    char username[50], password[50], hash[20];
    int attempts = 0;

    printf("\n========== ADMIN LOGIN ==========\n");
    while(attempts < 3)
    {
        printf("Enter admin username: ");
        readLine(username, sizeof(username));
        printf("Enter admin password: ");
        getPassword(password, 50);
        encryptPassword(password, hash);

        if(sameIgnoreCase(username, ADMIN_USERNAME) && strcmp(hash, adminHash) == 0)
        {
            printf("\nAdmin login successful!\n");
            adminDashboard();
            return;
        }
        attempts++;
        printf("Invalid credentials! Attempts left: %d\n", 3 - attempts);
    }
}

void loginMenu()
{
    int choice;
    do
    {
        printf("\n1. Login as Member\n2. Login as Librarian\n3. Login as Admin\n4. Back\nEnter choice: ");
        choice = readInt();
        switch(choice)
        {
            case 1: loginUser("Member"); break;
            case 2: loginUser("Librarian"); break;
            case 3: adminLogin(); break;
            case 4: break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 4);
}

