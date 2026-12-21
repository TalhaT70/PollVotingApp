
#include "database.h"
#include "dashboard.h"

void viewResults(void)
{
    const char *query =
        "SELECT p.party_name, COUNT(v.vote_id) "
        "FROM parties p "
        "LEFT JOIN votes v ON p.party_id=v.party_id "
        "GROUP BY p.party_id,p.party_name "
        "ORDER BY p.party_id";

    if (mysql_query(conn, query) != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;

    if (result == NULL)
        return;

    unsigned long totalVotes = 0;
    unsigned long counts[100];
    char names[100][101];
    int count = 0;

    while ((row = mysql_fetch_row(result)) != NULL && count < 100)
    {
        snprintf(names[count], sizeof(names[count]), "%s", row[0]);
        counts[count] = strtoul(row[1], NULL, 10);

        totalVotes += counts[count];
        count++;
    }

    mysql_free_result(result);

    printf("\n================================================\n");
    printf("                ELECTION RESULTS\n");
    printf("================================================\n\n");

    printf("Total Votes       : %lu\n", totalVotes);
    printf("Political Parties : %d\n\n", count);

    for (int i = 0; i < count; i++)
    {
        double percentage = 0.0;

        if (totalVotes > 0)
        {
            percentage = (counts[i] * 100.0) / totalVotes;
        }

        printf("-----------------------------------------------\n");
        printf("%s\n", names[i]);
        printf("%lu votes | %.2f%%\n",
               counts[i], percentage);
    }

    printf("\n-----------------------------------------------\n");
    printf("Results are based on actual database votes.\n");

    pauseScreen();
}

void viewVoters(void)
{
    if (mysql_query(conn,
                    "SELECT voter_id,name FROM users ORDER BY voter_id") != 0)
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *result = mysql_store_result(conn);
    MYSQL_ROW row;

    if (result == NULL)
        return;

    printf("\n================================================\n");
    printf("              REGISTERED VOTERS\n");
    printf("================================================\n\n");

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        printf("Voter ID : %s\n", row[0]);
        printf("Name     : %s\n", row[1]);
        printf("-----------------------------------------------\n");
    }

    if (mysql_num_rows(result) == 0)
        printf("No registered voters found.\n");

    mysql_free_result(result);
    pauseScreen();
}
