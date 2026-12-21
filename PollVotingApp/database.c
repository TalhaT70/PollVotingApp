
#include "database.h"

MYSQL *conn = NULL;

int connectDatabase(void)
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return 0;
    }

    if (!mysql_real_connect(conn, DB_HOST, DB_USER, DB_PASS,
                            DB_NAME, DB_PORT, NULL, 0))
    {
        printf("\nDatabase Connection Failed!\n");
        printf("%s\n", mysql_error(conn));
        return 0;
    }

    return 1;
}

void closeDatabase(void)
{
    if (conn != NULL)
    {
        mysql_close(conn);
        conn = NULL;
    }
}

void readLine(const char *message, char *buffer, size_t size)
{
    printf("%s", message);

    if (fgets(buffer, (int)size, stdin) != NULL)
    {
        size_t len = strlen(buffer);

        if (len > 0 && buffer[len - 1] == '\n')
        {
            buffer[len - 1] = '\0';
        }
        else
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
        }
    }
    else
    {
        buffer[0] = '\0';
    }
}

int readInt(const char *message)
{
    char buffer[50];
    readLine(message, buffer, sizeof(buffer));
    return atoi(buffer);
}

void readPassword(const char *message, char *password, size_t size)
{
    int ch;
    size_t i = 0;

    printf("%s", message);

    while ((ch = _getch()) != '\r')
    {
        if (ch == '\b')
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if (ch >= 32 && ch <= 126 && i < size - 1)
        {
            password[i++] = (char)ch;
            printf("*");
        }
    }

    password[i] = '\0';
    printf("\n");
}

void pauseScreen(void)
{
    printf("\nPress Enter to Continue...");
    getchar();
}

void clearScreen(void)
{
    system("cls");
}

void dbEscape(const char *input, char *output)
{
    mysql_real_escape_string(conn, output, input,
                             (unsigned long)strlen(input));
}
