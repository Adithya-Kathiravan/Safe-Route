/*
 * ============================================================================
 * File        : admin.c
 * Project     : SafeRoute - Campus Emergency Assistance and Reporting System
 * Module      : Module 6 - Administrator Panel
 * Owner       : Team Member 4 - File Management and Testing
 *
 * Description : Provides authenticated access (academic offline demo) to
 *               manage emergency contacts, campus locations, report statuses,
 *               text summary exports, and system activity logs.
 *
 * SECURITY NOTE: The sample administrator account stored in data/admin.dat
 *                is strictly for offline classroom demonstration. Real-world
 *                deployments must never store plain-text passwords.
 * ============================================================================
 */

#include "saferoute.h"

/*
 * Displays the Administrator Dashboard menu and routes all admin actions.
 */
void adminDashboardMenu(struct SafeRouteSystem *sys)
{
    int choice;

    if (sys == NULL) {
        return;
    }

    do {
        printf("\n=============================================\n");
        printf("      MODULE 6: ADMINISTRATOR PANEL\n");
        printf("=============================================\n");
        printf("  1. View All Emergency Contacts\n");
        printf("  2. Add Emergency Contact\n");
        printf("  3. Update Emergency Contact\n");
        printf("  4. View All Campus Locations\n");
        printf("  5. Add Campus Location\n");
        printf("  6. Update Campus Location\n");
        printf("  7. View Registered Emergency Reports\n");
        printf("  8. Update Report Status\n");
        printf("  9. Export Report Summary (Text File)\n");
        printf(" 10. View Exported Summary & Activity Log\n");
        printf(" 11. Logout to Main Menu\n");
        choice = readIntInRange("Enter your choice (1-11): ", 1, 11);

        switch (choice) {
            case 1:
                displayAllContacts(sys->contacts, sys->contactCount);
                pauseForUser();
                break;
            case 2:
                addContactInteractive(sys);
                pauseForUser();
                break;
            case 3:
                updateContactInteractive(sys);
                pauseForUser();
                break;
            case 4:
                displayAllLocations(sys->locations, sys->locationCount);
                pauseForUser();
                break;
            case 5:
                addLocationInteractive(sys);
                pauseForUser();
                break;
            case 6:
                updateLocationInteractive(sys);
                pauseForUser();
                break;
            case 7:
                displayAllReports(sys->reports, sys->reportCount);
                pauseForUser();
                break;
            case 8:
                updateReportStatusInteractive(sys);
                pauseForUser();
                break;
            case 9:
                if (exportReportSummaryText(sys->reports, sys->reportCount)) {
                    printf("Success: Report summary exported to '%s'.\n", SUMMARY_TEXT_FILE);
                } else {
                    printf("Error: Failed to export report summary.\n");
                }
                pauseForUser();
                break;
            case 10:
                viewExportedReportSummary();
                viewActivityLog();
                pauseForUser();
                break;
            case 11:
                printf("Logging out of Administrator Panel...\n");
                logSystemActivity("Administrator logged out.");
                break;
        }
        if (feof(stdin)) {
            break;
        }
    } while (choice != 11);
}

/*
 * Handles administrator login (up to 3 attempts) before opening dashboard.
 */
void adminLoginAndPanel(struct SafeRouteSystem *sys)
{
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    int attempts = 0;
    const int maxAttempts = 3;
    int authenticated = 0;

    if (sys == NULL) {
        return;
    }

    printf("\n=============================================\n");
    printf("          ADMINISTRATOR LOGIN\n");
    printf("=============================================\n");
    printf("Note: Offline academic demonstration authentication.\n");

    while (attempts < maxAttempts) {
        printf("\nAttempt %d of %d\n", attempts + 1, maxAttempts);
        printf("Username: ");
        if (!readLineSafe(username, MAX_USERNAME_LEN) || strlen(username) == 0) {
            printf("Error: Username cannot be empty.\n");
            attempts++;
            continue;
        }

        printf("Password: ");
        if (!readLineSafe(password, MAX_PASSWORD_LEN) || strlen(password) == 0) {
            printf("Error: Password cannot be empty.\n");
            attempts++;
            continue;
        }

        if (verifyAdminCredentials(username, password)) {
            authenticated = 1;
            break;
        } else {
            printf("Authentication failed: Invalid username or password.\n");
            attempts++;
        }
    }

    if (authenticated) {
        printf("\nLogin successful! Welcome, %s.\n", username);
        logSystemActivity("Administrator logged in successfully.");
        incrementOperationCounter();
        adminDashboardMenu(sys);
    } else {
        printf("\nToo many failed login attempts. Returning to Main Menu.\n");
        logSystemActivity("Failed administrator login (3 attempts exceeded).");
        pauseForUser();
    }
}
