#include "library.h"

int readUser(FILE *fp, struct User *u)
{
    char line[400];
    while(fgets(line, sizeof(line), fp) != NULL)
    {
        if(sscanf(line, "%d,%49[^,],%99[^,],%49[^,],%29[^,],%19[^,],%19[^\r\n]",
                  &u->id, u->username, u->email, u->password,
                  u->color, u->role, u->status) == 7)
            return 1;
    }
    return 0;
}

void writeUser(FILE *fp, struct User *u)
{
    fprintf(fp, "%d,%s,%s,%s,%s,%s,%s\n",
            u->id, u->username, u->email, u->password,
            u->color, u->role, u->status);
}

int findUserById(int id, struct User *u)
{
    FILE *fp = fopen(USER_FILE, "r");
    if(fp == NULL) return 0;

    while(readUser(fp, u))
    {
        if(u->id == id)
        {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int findUserByName(char username[], struct User *u)
{
    FILE *fp = fopen(USER_FILE, "r");
    if(fp == NULL) return 0;

    while(readUser(fp, u))
    {
        if(strcmp(u->username, username) == 0)
        {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int nextUserId()
{
    struct User u;
    int max = 0;
    FILE *fp = fopen(USER_FILE, "r");
    if(fp == NULL) return 1;

    while(readUser(fp, &u))
    {
        if(u.id > max) max = u.id;
    }
    fclose(fp);
    return max + 1;
}

void saveUser(struct User *newUser)
{
    struct User u;
    FILE *in = fopen(USER_FILE, "r");
    FILE *out = fopen(TEMP_FILE, "w");
    if(in == NULL || out == NULL)
    {
        if(in) fclose(in);
        if(out) fclose(out);
        return;
    }

    while(readUser(in, &u))
    {
        if(u.id == newUser->id)
            u = *newUser;
        writeUser(out, &u);
    }

    fclose(in);
    fclose(out);
    replaceFile(USER_FILE);
}

void getMemberName(int memberId, char name[])
{
    struct User u;
    if(findUserById(memberId, &u))
        strcpy(name, u.username);
    else
        strcpy(name, "(unknown)");
}

