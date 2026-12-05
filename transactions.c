#include "library.h"

int readTrans(FILE *fp, struct Trans *t)
{
    char line[300];
    while(fgets(line, sizeof(line), fp) != NULL)
    {
        if(sscanf(line, "%d,%d,%d,%ld,%ld,%ld,%d,%d,%ld",
                  &t->id, &t->memberId, &t->bookId,
                  &t->issueTime, &t->dueTime, &t->returnTime,
                  &t->returned, &t->overdueDays, &t->fine) == 9)
            return 1;
    }
    return 0;
}

void writeTrans(FILE *fp, struct Trans *t)
{
    fprintf(fp, "%d,%d,%d,%ld,%ld,%ld,%d,%d,%ld\n",
            t->id, t->memberId, t->bookId,
            t->issueTime, t->dueTime, t->returnTime,
            t->returned, t->overdueDays, t->fine);
}

int findTrans(int id, struct Trans *t)
{
    FILE *fp = fopen(ISSUE_FILE, "r");
    if(fp == NULL) return 0;

    while(readTrans(fp, t))
    {
        if(t->id == id)
        {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void saveTrans(struct Trans *newT)
{
    struct Trans t;
    FILE *in = fopen(ISSUE_FILE, "r");
    FILE *out = fopen(TEMP_FILE, "w");
    if(in == NULL || out == NULL)
    {
        if(in) fclose(in);
        if(out) fclose(out);
        return;
    }

    while(readTrans(in, &t))
    {
        if(t.id == newT->id)
            t = *newT;
        writeTrans(out, &t);
    }

    fclose(in);
    fclose(out);
    replaceFile(ISSUE_FILE);
}

int nextTransId()
{
    struct Trans t;
    int max = 0;
    FILE *fp = fopen(ISSUE_FILE, "r");
    if(fp == NULL) return 1;

    while(readTrans(fp, &t))
    {
        if(t.id > max) max = t.id;
    }
    fclose(fp);
    return max + 1;
}

int countActiveIssues(int memberId)
{
    struct Trans t;
    int count = 0;
    FILE *fp = fopen(ISSUE_FILE, "r");
    if(fp == NULL) return 0;

    while(readTrans(fp, &t))
    {
        if(t.returned == 0 && t.memberId == memberId)
            count++;
    }
    fclose(fp);
    return count;
}

int countBookIssued(int bookId)
{
    struct Trans t;
    int count = 0;
    FILE *fp = fopen(ISSUE_FILE, "r");
    if(fp == NULL) return 0;

    while(readTrans(fp, &t))
    {
        if(t.returned == 0 && t.bookId == bookId)
            count++;
    }
    fclose(fp);
    return count;
}

