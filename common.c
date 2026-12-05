#include "library.h"

int loanDays = DEFAULT_LOAN_DAYS;
int finePerDay = DEFAULT_FINE_PER_DAY;
int maxIssueLimit = DEFAULT_MAX_BORROW;
char adminHash[20];

#ifdef _WIN32
/* getch() is supplied by conio.h on Windows. */
#else
int getch(void)
{
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

long getLateDays(long dueTime, long nowTime)
{
    if(nowTime <= dueTime)
        return 0;
    return (nowTime - dueTime) / DAY_SECONDS;
}

long calcFine(long dueTime, long nowTime)
{
    return getLateDays(dueTime, nowTime) * (long)finePerDay;
}

void getPassword(char pass[], int max)
{
    int i = 0, ch;

    while(1)
    {
        ch = getch();
        if(ch == EOF)
            exit(0);

        if(ch == '\r' || ch == '\n')
        {
            if(i == 0)
                continue;
            break;
        }

        if((ch == 8 || ch == 127) && i > 0)
        {
            i--;
            printf("\b \b");
            fflush(stdout);
        }
        else if(i < max - 1 && ch >= 32 && ch < 127)
        {
            pass[i++] = (char)ch;
            printf("*");
            fflush(stdout);
        }
    }

    pass[i] = '\0';
    printf("\n");
}

void encryptPassword(char input[], char output[])
{
    unsigned long long hash = 5381;
    for(int i = 0; input[i] != '\0'; i++)
        hash = ((hash << 5) + hash) + (unsigned char)input[i];
    sprintf(output, "%016llx", hash);
}

int hasComma(char text[])
{
    return strchr(text, ',') != NULL;
}

int checkEmail(char email[])
{
    if(strstr(email, "@gmail.com") != NULL ||
       strstr(email, "@yahoo.com") != NULL ||
       strstr(email, "@outlook.com") != NULL ||
       strstr(email, "@edu.bd") != NULL ||
       strstr(email, "@diu.edu.bd") != NULL)
        return 1;
    return 0;
}

int checkPassword(char password[])
{
    int upper = 0, lower = 0, digit = 0, special = 0;

    if(strlen(password) < 6)
        return 0;

    for(int i = 0; password[i] != '\0'; i++)
    {
        if(isupper((unsigned char)password[i])) upper = 1;
        if(islower((unsigned char)password[i])) lower = 1;
        if(isdigit((unsigned char)password[i])) digit = 1;
        if(strchr("@#$!", password[i]) != NULL) special = 1;
    }

    return upper && lower && digit && special;
}

int sameIgnoreCase(char a[], char b[])
{
    int i = 0;
    while(a[i] != '\0' && b[i] != '\0')
    {
        if(tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
            return 0;
        i++;
    }
    return a[i] == b[i];
}

int containsText(char text[], char keyword[])
{
    char a[120], b[120];
    int i;

    for(i = 0; text[i] != '\0' && i < 119; i++)
        a[i] = (char)tolower((unsigned char)text[i]);
    a[i] = '\0';

    for(i = 0; keyword[i] != '\0' && i < 119; i++)
        b[i] = (char)tolower((unsigned char)keyword[i]);
    b[i] = '\0';

    return strstr(a, b) != NULL;
}

void readLine(char text[], int size)
{
    int len;

    if(fgets(text, size, stdin) == NULL)
    {
        text[0] = '\0';
        return;
    }

    if(strchr(text, '\n') == NULL)
    {
        int c;
        while((c = getchar()) != '\n' && c != EOF)
            ;
    }

    len = (int)strlen(text);
    while(len > 0 && (text[len - 1] == '\n' || text[len - 1] == '\r'))
    {
        text[len - 1] = '\0';
        len--;
    }
}

int readInt()
{
    char line[50];
    int n;

    do
    {
        readLine(line, sizeof(line));
    } while(line[0] == '\0' && !feof(stdin));

    if(feof(stdin) && line[0] == '\0')
        exit(0);

    if(sscanf(line, "%d", &n) != 1)
        return -1;
    return n;
}

void showDate(long t, char out[])
{
    time_t tt = (time_t)t;
    strftime(out, 20, "%d-%m-%Y", localtime(&tt));
}

int askYes(char question[])
{
    char answer[20];
    printf("%s (y/n): ", question);
    readLine(answer, sizeof(answer));
    return tolower((unsigned char)answer[0]) == 'y';
}

void showMenu(const char *title, const char *items[], int count)
{
    printf("\n========================================\n");
    printf("%s\n", title);
    printf("========================================\n\n");
    for(int i = 0; i < count; i++)
        printf("%d. %s\n", i + 1, items[i]);
    printf("\n========================================\n");
    printf("Enter your choice: ");
}

void replaceFile(char target[])
{
    remove(target);
    rename(TEMP_FILE, target);
}

