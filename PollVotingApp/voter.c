
#include "database.h"
#include "voter.h"
#include "voting.h"
#include "dashboard.h"

int voterRegistration(void)
{
    char name[100];
    char password[100];
    char safeName[201];
    char safePassword[201];
    char query[600];

    printf("\n================================================\n");
    printf("                VOTER REGISTRATION\n");
    printf("================================================\n\n");

    readLine("Enter Full Name : ", name, sizeof(name));
    readPassword("Enter Password  : ", password, sizeof(password));

    if (strlen(name) == 0 || strlen(password) == 0)
    {
        printf("\nName and password cannot be empty!\n");
        pauseScreen();
        return 0;
    }

    dbEscape(name, safeName);
    dbEscape(password, safePassword);

    snprintf(query, sizeof(query),
             "INSERT INTO users(name,password) VALUES('%s','%s')",
             safeName, safePassword);

    if (mysql_query(conn, query) != 0)
    {
        printf("\nRegistration Failed: %s\n", mysql_error(conn));
        pauseScreen();
        return 0;
    }

    printf("\n-----------------------------------------------\n");
    printf("       REGISTRATION SUCCESSFUL!\n");
    printf("-----------------------------------------------\n\n");

    printf("Your Voter ID : %lu\n",
           (unsigned long)mysql_insert_id(conn));

    printf("\nPlease Remember Your Voter ID.\n");

    pauseScreen();
    return 1;
}

int voterLogin(void)
{
    int voterID;
    char password[100];
    char safePassword[201];
    char query[500];

    printf("\n================================================\n");
    printf("                  VOTER LOGIN\n");
    printf("================================================\n\n");

    voterID = readInt("Enter Voter ID : ");

    readPassword("Enter Password : ", password, sizeof(password));

    dbEscape(password, safePassword);

    snprintf(query, sizeof(query),
             "SELECT voter_id, name FROM users "
             "WHERE voter_id=%d AND password='%s'",
             voterID, safePassword);

    if (mysql_query(conn, query) != 0)
    {
        printf("Login Error: %s\n", mysql_error(conn));
        pauseScreen();
        return 0;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Database Error: %s\n", mysql_error(conn));
        pauseScreen();
        return 0;
    }

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row == NULL)
    {
        printf("\nInvalid Voter ID or Password!\n");
        mysql_free_result(result);
        pauseScreen();
        return 0;
    }

    voterID = atoi(row[0]);

    printf("\n-----------------------------------------------\n");
    printf("Login Successful!\n");
    printf("Welcome, %s\n", row[1]);
    printf("-----------------------------------------------\n");

    mysql_free_result(result);
    return voterID;
}

void voterMenu(int voterID)
{
    int choice;

    do
    {
        printf("\n================================================\n");
        printf("                  VOTER MENU\n");
        printf("================================================\n\n");

        printf("1. View Political Parties\n");
        printf("2. Cast Vote\n");
        printf("3. View Live Results\n");
        printf("4. Logout\n\n");

        choice = readInt("Enter Your Choice: ");

        switch (choice)
        {
            case 1:
                viewParties();
                break;

            case 2:
                castVote(voterID);
                break;

            case 3:
                viewResults();
                break;

            case 4:
                printf("\nVoter Logged Out Successfully!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 4);
}
