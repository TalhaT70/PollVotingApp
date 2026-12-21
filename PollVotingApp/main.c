
#include "database.h"
#include "voter.h"
#include "admin.h"

int main(void)
{
    int choice;
    int voterID;

    if (!connectDatabase())
    {
        closeDatabase();
        return 1;
    }

    printf("\nMySQL Connected Successfully!\n");

    do
    {
        printf("\n================================================\n");
        printf("           POLITICAL PARTY VOTING SYSTEM\n");
        printf("================================================\n\n");

        printf("             WELCOME TO VOTING SYSTEM\n\n");

        printf("1. Admin Login\n");
        printf("2. Voter Registration\n");
        printf("3. Voter Login\n");
        printf("4. Exit\n\n");

        printf("------------------------------------------------\n");

        choice = readInt("Enter Your Choice: ");

        switch (choice)
        {
            case 1:
                if (adminLogin())
                {
                    adminMenu();
                }
                break;

            case 2:
                voterRegistration();
                break;

            case 3:
                voterID = voterLogin();

                if (voterID > 0)
                {
                    voterMenu(voterID);
                }
                break;

            case 4:
                printf("\n================================================\n");
                printf("          THANK YOU FOR USING OUR SYSTEM\n");
                printf("================================================\n\n");

                printf("             APPLICATION CLOSED\n\n");

                printf("================================================\n");
                break;

            default:
                printf("\nInvalid Choice! Please Try Again.\n");
        }

    } while (choice != 4);

    closeDatabase();
    return 0;
}
