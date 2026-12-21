
#include "database.h"
#include "admin.h"
#include "dashboard.h"
#include "voting.h"

int adminLogin(void)
{
    char username[50];
    char password[100];
    char safeUser[101];
    char safePass[201];
    char query[500];

    printf("\n================================================\n");
    printf("                   ADMIN LOGIN\n");
    printf("================================================\n\n");

    readLine("Enter Admin ID : ", username, sizeof(username));
    readPassword("Enter Password : ", password, sizeof(password));

    dbEscape(username, safeUser);
    dbEscape(password, safePass);

    snprintf(query, sizeof(query),
             "SELECT admin_id FROM admins "
             "WHERE username='%s' AND password='%s'",
             safeUser, safePass);

    if (mysql_query(conn, query) != 0)
    {
        printf("Login Error: %s\n", mysql_error(conn));
        pauseScreen();
        return 0;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL)
        return 0;

    int success = mysql_num_rows(result) > 0;
    mysql_free_result(result);

    if (success)
    {
        printf("\nAdmin Login Successful!\n");
        printf("Welcome, Administrator.\n");
        return 1;
    }

    printf("\nInvalid Admin ID or Password!\n");
    pauseScreen();
    return 0;
}

void addParty(void)
{
    char name[100];
    char safeName[201];
    char query[500];

    readLine("\nEnter Political Party Name: ", name, sizeof(name));

    if (strlen(name) == 0)
    {
        printf("Party name cannot be empty!\n");
        return;
    }

    dbEscape(name, safeName);

    snprintf(query, sizeof(query),
             "INSERT INTO parties(party_name) VALUES('%s')",
             safeName);

    if (mysql_query(conn, query) == 0)
        printf("\nPolitical Party Added Successfully!\n");
    else
        printf("\nUnable to Add Party: %s\n", mysql_error(conn));
}

void updateParty(void)
{
    int id;
    char name[100];
    char safeName[201];
    char query[500];

    viewParties();

    id = readInt("\nEnter Party ID to Update: ");
    readLine("Enter New Party Name: ", name, sizeof(name));

    if (strlen(name) == 0)
    {
        printf("Party name cannot be empty!\n");
        return;
    }

    dbEscape(name, safeName);

    snprintf(query, sizeof(query),
             "UPDATE parties SET party_name='%s' WHERE party_id=%d",
             safeName, id);

    if (mysql_query(conn, query) != 0)
        printf("\nUpdate Failed: %s\n", mysql_error(conn));
    else if (mysql_affected_rows(conn) == 0)
        printf("\nParty not found or no changes made.\n");
    else
        printf("\nPolitical Party Updated Successfully!\n");
}

void deleteParty(void)
{
    int id;
    char query[300];

    viewParties();

    id = readInt("\nEnter Party ID to Delete: ");

    snprintf(query, sizeof(query),
             "DELETE FROM parties WHERE party_id=%d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("\nParty cannot be deleted.\n");
        printf("It may already have votes.\n");
    }
    else if (mysql_affected_rows(conn) == 0)
    {
        printf("\nParty Not Found!\n");
    }
    else
    {
        printf("\nPolitical Party Deleted Successfully!\n");
    }
}

void adminMenu(void)
{
    int choice;

    do
    {
        printf("\n================================================\n");
        printf("                 ADMIN DASHBOARD\n");
        printf("================================================\n\n");

        printf("1. Add Political Party\n");
        printf("2. View Political Parties\n");
        printf("3. Update Political Party\n");
        printf("4. Delete Political Party\n");
        printf("5. View Registered Voters\n");
        printf("6. View Election Results\n");
        printf("7. Logout\n\n");

        choice = readInt("Enter Your Choice: ");

        switch (choice)
        {
            case 1:
                addParty();
                pauseScreen();
                break;

            case 2:
                viewParties();
                break;

            case 3:
                updateParty();
                pauseScreen();
                break;

            case 4:
                deleteParty();
                pauseScreen();
                break;

            case 5:
                viewVoters();
                break;

            case 6:
                viewResults();
                break;

            case 7:
                printf("\nAdmin Logged Out Successfully!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
                pauseScreen();
        }

    } while (choice != 7);
}
