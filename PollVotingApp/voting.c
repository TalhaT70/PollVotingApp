
#include "database.h"
#include "voting.h"

void viewParties(void)
{
    int choice;

    do
    {
        printf("\n================================================\n");
        printf("              AVAILABLE PARTIES\n");
        printf("================================================\n\n");

        if (mysql_query(conn,
                        "SELECT party_id, party_name FROM parties "
                        "ORDER BY party_id") != 0)
        {
            printf("Error: %s\n", mysql_error(conn));
            return;
        }

        MYSQL_RES *result = mysql_store_result(conn);
        MYSQL_ROW row;

        if (result == NULL)
            return;

        while ((row = mysql_fetch_row(result)) != NULL)
        {
            printf("%s. %s\n", row[0], row[1]);
        }

        mysql_free_result(result);

        printf("\n0. Back to Menu\n\n");
        choice = readInt("Enter Your Choice: ");

        if (choice != 0)
        {
            printf("\nSelect a valid party or 0 to go back.\n");
        }

    } while (choice != 0);
}

void castVote(int voterID)
{
    int partyID;
    int confirmation;
    char query[500];

    printf("\n================================================\n");
    printf("                    CAST VOTE\n");
    printf("================================================\n\n");

    snprintf(query, sizeof(query),
             "SELECT vote_id FROM votes WHERE voter_id=%d",
             voterID);

    if (mysql_query(conn, query) != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *check = mysql_store_result(conn);

    if (check == NULL)
        return;

    if (mysql_num_rows(check) > 0)
    {
        mysql_free_result(check);

        printf("\n================================================\n");
        printf("                 VOTING STATUS\n");
        printf("================================================\n\n");

        printf("You Have Already Voted!\n");
        printf("You Cannot Vote Again.\n");

        printf("\n-----------------------------------------------\n");
        pauseScreen();
        return;
    }

    mysql_free_result(check);

    printf("Select Your Political Party:\n\n");

    if (mysql_query(conn,
                    "SELECT party_id, party_name FROM parties "
                    "ORDER BY party_id") != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;

    if (result == NULL)
        return;

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        printf("%s. %s\n", row[0], row[1]);
    }

    mysql_free_result(result);

    partyID = readInt("\nEnter Your Choice: ");

    snprintf(query, sizeof(query),
             "SELECT party_id FROM parties WHERE party_id=%d",
             partyID);

    if (mysql_query(conn, query) != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL || mysql_num_rows(result) == 0)
    {
        if (result != NULL)
            mysql_free_result(result);

        printf("\nInvalid Party Choice!\n");
        pauseScreen();
        return;
    }

    mysql_free_result(result);

    printf("\nAre You Sure You Want To Submit Your Vote?\n\n");
    printf("1. Yes\n");
    printf("2. No\n\n");

    confirmation = readInt("Enter Choice: ");

    if (confirmation != 1)
    {
        printf("\nVote Cancelled.\n");
        pauseScreen();
        return;
    }

    snprintf(query, sizeof(query),
             "INSERT INTO votes(voter_id,party_id) VALUES(%d,%d)",
             voterID, partyID);

    if (mysql_query(conn, query) != 0)
    {
        printf("\nVote Submission Failed: %s\n", mysql_error(conn));
        pauseScreen();
        return;
    }

    printf("\n-----------------------------------------------\n");
    printf("       YOUR VOTE SUBMITTED SUCCESSFULLY!\n");
    printf("-----------------------------------------------\n");
    printf("\nThank You For Participating.\n");

    pauseScreen();
}
