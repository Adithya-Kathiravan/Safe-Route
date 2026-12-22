/*
 * ============================================================================
 * File        : main.c
 * Project     : SafeRoute - Campus Emergency Assistance and Reporting System
 * Modules     : Main System, Menu Navigation, & Module 2 (Category Selection)
 * Owner       : Team Member 1 - Main System and Menu
 *
 * Description : Entry point of the SafeRoute console application. Handles
 *               command-line arguments (--help, --admin, --summary), main menu
 *               loop, Emergency Category Selection (Module 2), and shared safe
 *               input/string helper functions.
 *
 * DISCLAIMER  : SafeRoute is an offline academic simulation. It does not
 *               dispatch real emergency services, send live alerts, or provide
 *               GPS tracking. In a real emergency, contact verified emergency
 *               services directly.
 * ============================================================================
 */

#include "saferoute.h"

/* ============================================================================
 * GLOBAL CONSTANTS & 2D ARRAYS (UNIT I, UNIT III & UNIT V: extern definitions)
 * ============================================================================ */

const char *APP_VERSION = "1.0.0";
int totalSessionOperations = 0;

/* 2D Character Array storing the 5 canonical emergency categories */
const char EMERGENCY_CATEGORIES[NUM_CATEGORIES][MAX_CATEGORY_LEN] = {
    "Medical",
    "Fire",
    "Security",
    "Electrical",
    "General Assistance"
};

/* 2D Character Array storing immediate guidance per emergency category */
const char CATEGORY_GUIDANCE[NUM_CATEGORIES][160] = {
    "Stay calm, do not move an injured person unnecessarily, and call campus medical staff.",
    "Activate the nearest fire alarm, evacuate via stairs (never elevators), and alert wardens.",
    "Move to a well-lit, populated area or guard post and notify Campus Security immediately.",
    "Keep away from exposed wires or water near panels; request main power isolation.",
    "Contact Main Reception or the Administrative Office for non-critical campus assistance."
};

/* 2D Character Array storing valid report lifecycle statuses */
const char REPORT_STATUSES[NUM_STATUSES][MAX_STATUS_LEN] = {
    "Pending",
    "In Progress",
    "Resolved",
    "Closed"
};

/* ============================================================================
 * SHARED INPUT & UTILITY FUNCTIONS (UNIT I, II, III)
 * ============================================================================ */

/*
 * Flushes remaining characters from stdin up to newline or EOF.
 */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard remaining characters */
    }
}

/*
 * Safely reads a line from stdin using fgets(), removes trailing '\r' or '\n',
 * and clears leftover characters if input exceeded maxLength.
 */
int readLineSafe(char *buffer, int maxLength)
{
    size_t len;
    int hasNewline = 0;

    if (buffer == NULL || maxLength <= 1) {
        return 0;
    }

    if (fgets(buffer, maxLength, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        len--;
        hasNewline = 1;
    }
    if (len > 0 && buffer[len - 1] == '\r') {
        buffer[len - 1] = '\0';
    }

    if (!hasNewline) {
        clearInputBuffer();
    }

    return 1;
}

/*
 * Safely reads an integer within [minVal, maxVal] from stdin.
 * Prevents infinite loops on non-numeric input and validates bounds.
 */
int readIntInRange(const char *prompt, int minVal, int maxVal)
{
    char line[64];
    char *endPtr;
    long parsed;

    while (1) {
        printf("%s", prompt);
        if (!readLineSafe(line, sizeof(line))) {
            printf("Input stream closed. Returning default %d.\n", minVal);
            return minVal;
        }

        if (strlen(line) == 0) {
            printf("Error: Input cannot be empty. Enter a number (%d-%d).\n", minVal, maxVal);
            continue;
        }

        parsed = strtol(line, &endPtr, 10);
        while (*endPtr == ' ' || *endPtr == '\t') {
            endPtr++;
        }

        if (*endPtr != '\0') {
            printf("Error: Invalid number. Please enter digits only (%d-%d).\n",
                   minVal, maxVal);
            continue;
        }

        if (parsed < (long)minVal || parsed > (long)maxVal) {
            printf("Error: Choice must be between %d and %d.\n", minVal, maxVal);
            continue;
        }

        return (int)parsed;
    }
}

/*
 * Case-insensitive substring check using <ctype.h> tolower().
 */
int containsIgnoreCase(const char *haystack, const char *needle)
{
    size_t hLen;
    size_t nLen;
    size_t i;
    size_t j;

    if (haystack == NULL || needle == NULL) {
        return 0;
    }

    hLen = strlen(haystack);
    nLen = strlen(needle);
    if (nLen == 0 || nLen > hLen) {
        return 0;
    }

    /* UNIT II: Nested loop for substring comparison */
    for (i = 0; i <= hLen - nLen; i++) {
        int matched = 1;
        for (j = 0; j < nLen; j++) {
            if (tolower((unsigned char)haystack[i + j]) !=
                tolower((unsigned char)needle[j])) {
                matched = 0;
                break;
            }
        }
        if (matched) {
            return 1;
        }
    }

    return 0;
}

/*
 * Case-insensitive full-string equality check.
 */
int equalsIgnoreCase(const char *a, const char *b)
{
    size_t i = 0;

    if (a == NULL || b == NULL) {
        return 0;
    }

    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }

    return (a[i] == '\0' && b[i] == '\0');
}

/*
 * Formats current local date/time into YYYY-MM-DD HH:MM using <time.h>.
 */
void getCurrentDateTimeString(char *buffer, int maxLength)
{
    time_t now;
    struct tm *timeInfo;

    if (buffer == NULL || maxLength < 17) {
        return;
    }

    now = time(NULL);
    timeInfo = localtime(&now);
    if (timeInfo != NULL) {
        strftime(buffer, (size_t)maxLength, "%Y-%m-%d %H:%M", timeInfo);
    } else {
        strcpy(buffer, "2026-01-01 00:00");
    }
}

/*
 * Pauses console output until the user presses Enter.
 */
void pauseForUser(void)
{
    char dummy[8];
    printf("\nPress Enter to continue...");
    readLineSafe(dummy, sizeof(dummy));
}

/*
 * Increments both the extern session counter and a local static counter.
 * UNIT V: Demonstrates extern and static storage classes together.
 */
void incrementOperationCounter(void)
{
    static int internalCallCount = 0;
    internalCallCount++;
    totalSessionOperations = internalCallCount;
}

/* ============================================================================
 * MODULE 1 & MODULE 2 UI FUNCTIONS
 * ============================================================================ */

/*
 * Displays the safety notice reminding users this is an offline simulation.
 */
void displaySafetyDisclaimer(void)
{
    printf("---------------------------------------------\n");
    printf("NOTICE: Offline academic simulation only.\n");
    printf("In a real emergency, contact verified campus\n");
    printf("or local emergency services directly!\n");
    printf("---------------------------------------------\n");
}

/*
 * Displays startup welcome banner.
 */
void displayWelcomeBanner(void)
{
    printf("\n=============================================\n");
    printf("      %s (v%s)\n", APP_NAME, APP_VERSION);
    printf("  %s\n", APP_SUBTITLE);
    printf("=============================================\n");
    displaySafetyDisclaimer();
}

/*
 * Displays command-line help when invoked with --help or -h.
 * UNIT IV: Command-line arguments.
 */
void displayCommandHelp(const char *programName)
{
    printf("Usage: %s [OPTION]\n", programName);
    printf("SafeRoute - Campus Emergency Assistance and Reporting System (v%s)\n\n",
           APP_VERSION);
    printf("Options:\n");
    printf("  (no args)   Launch standard interactive SafeRoute menu\n");
    printf("  --admin     Launch directly into Administrator Login\n");
    printf("  --summary   Export and display report summary, then exit\n");
    printf("  --help, -h  Display this help message and exit\n");
}

/*
 * Displays the main application menu (Section 8 specification).
 */
void displayMainMenu(void)
{
    printf("\n=============================================\n");
    printf("             %s\n", APP_NAME);
    printf(" %s\n", APP_SUBTITLE);
    printf("=============================================\n\n");
    printf("1. Emergency Contact Directory\n");
    printf("2. Emergency Category Selection\n");
    printf("3. Campus Assistance Locations\n");
    printf("4. Register Emergency Report\n");
    printf("5. View Previous Reports\n");
    printf("6. Administrator Login\n");
    printf("7. Exit\n\n");
}

/*
 * Module 2: Emergency Category Selection.
 * Allows user to pick an emergency type, displays matching contacts,
 * guidance, suggested location, and real-emergency warning.
 */
void handleEmergencyCategorySelection(const struct SafeRouteSystem *sys)
{
    int choice;
    int catIndex;
    int i;
    int contactFound = 0;
    const char *selectedCategory;

    if (sys == NULL) {
        return;
    }

    printf("\n=============================================\n");
    printf("    MODULE 2: EMERGENCY CATEGORY SELECTION\n");
    printf("=============================================\n");
    printf("  1. Medical Emergency\n");
    printf("  2. Fire Emergency\n");
    printf("  3. Security Emergency\n");
    printf("  4. Electrical Emergency\n");
    printf("  5. Other Emergency\n");
    printf("  6. Return to Main Menu\n");

    choice = readIntInRange("Select emergency type (1-6): ", 1, 6);
    if (choice == 6) {
        return;
    }

    /* UNIT II: else-if ladder mapping menu option to category index */
    if (choice == 1) {
        catIndex = 0;
    } else if (choice == 2) {
        catIndex = 1;
    } else if (choice == 3) {
        catIndex = 2;
    } else if (choice == 4) {
        catIndex = 3;
    } else {
        catIndex = 4;
    }

    selectedCategory = EMERGENCY_CATEGORIES[catIndex];

    printf("\n=============================================\n");
    printf("  ASSISTANCE GUIDE: %s\n", selectedCategory);
    printf("=============================================\n");
    printf("Immediate Guidance:\n  %s\n", CATEGORY_GUIDANCE[catIndex]);

    /* Nested if demonstration for priority reminder */
    if (choice >= 1 && choice <= 4) {
        if (choice == 1 || choice == 2) {
            printf("Priority Warning: Life/safety critical category! Contact verified\n");
            printf("real emergency services (ambulance/fire brigade) immediately.\n");
        } else {
            printf("Warning: For active threats or live electrical hazards, contact\n");
            printf("verified campus authorities directly without delay.\n");
        }
    } else {
        printf("Note: Contact verified campus authorities directly if urgent.\n");
    }

    printf("\n--- Recommended Emergency Contact(s) ---\n");
    for (i = 0; i < sys->contactCount; i++) {
        if (equalsIgnoreCase(sys->contacts[i].category, selectedCategory)) {
            displaySingleContact(&sys->contacts[i]);
            contactFound++;
        }
    }
    if (contactFound == 0) {
        printf("No dedicated contact found for '%s'.\n", selectedCategory);
    }

    printf("\n--- Suggested Campus Assistance Location ---\n");
    suggestLocationForCategory(sys->locations, sys->locationCount, selectedCategory);

    incrementOperationCounter();
    pauseForUser();
}

/* ============================================================================
 * APPLICATION ENTRY POINT
 * ============================================================================ */

int main(int argc, char *argv[])
{
    struct SafeRouteSystem sys;
    int choice;
    int launchAdminOnStart = 0;
    int summaryOnlyMode = 0;

    /* UNIT IV: Command-line argument parsing */
    if (argc > 1) {
        if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
            displayCommandHelp(argv[0]);
            return 0;
        } else if (strcmp(argv[1], "--admin") == 0) {
            launchAdminOnStart = 1;
        } else if (strcmp(argv[1], "--summary") == 0) {
            summaryOnlyMode = 1;
        } else {
            printf("Unknown option: %s\n", argv[1]);
            displayCommandHelp(argv[0]);
            return 1;
        }
    }

    if (!initializeSystemData(&sys)) {
        printf("Fatal Error: Could not initialize SafeRoute data.\n");
        freeSystemMemory(&sys);
        return 1;
    }

    if (summaryOnlyMode) {
        displayReportStatistics(sys.reports, sys.reportCount);
        if (exportReportSummaryText(sys.reports, sys.reportCount)) {
            printf("Summary exported to '%s'.\n", SUMMARY_TEXT_FILE);
        }
        freeSystemMemory(&sys);
        return 0;
    }

    displayWelcomeBanner();

    if (launchAdminOnStart) {
        adminLoginAndPanel(&sys);
    }

    /* UNIT II: do-while + switch-case main application loop */
    do {
        displayMainMenu();
        choice = readIntInRange("Enter your choice: ", 1, 7);

        switch (choice) {
            case 1:
                contactDirectoryMenu(&sys);
                break;
            case 2:
                handleEmergencyCategorySelection(&sys);
                break;
            case 3:
                locationDirectoryMenu(&sys);
                break;
            case 4:
                registerEmergencyReport(&sys);
                pauseForUser();
                break;
            case 5:
                viewReportsMenu(&sys);
                break;
            case 6:
                adminLoginAndPanel(&sys);
                break;
            case 7:
                printf("\nExiting SafeRoute. Total operations performed: %d\n",
                       totalSessionOperations);
                logSystemActivity("SafeRoute session closed normally.");
                break;
        }
        if (feof(stdin)) {
            break;
        }
    } while (choice != 7);

    freeSystemMemory(&sys);
    return 0;
}
