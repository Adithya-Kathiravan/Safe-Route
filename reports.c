/*
 * ============================================================================
 * File        : reports.c
 * Project     : SafeRoute - Campus Emergency Assistance and Reporting System
 * Modules     : Module 4 (Emergency Report Registration) &
 *               Module 5 (Report Management)
 * Owner       : Team Member 3 - Emergency Reporting
 *
 * Description : Handles emergency report registration, unique persistent ID
 *               generation (SR1001...), recursive report searching, filtering
 *               by category/status, 2D analytics matrix, and pointer-based
 *               status updates.
 *
 * C Concepts  : Nested structs, Unions, Recursion, Pointers to structs,
 *               2D arrays, Nested loops, continue/break, strcat/strcpy/strcmp.
 * ============================================================================
 */

#include "saferoute.h"

/*
 * Appends a Report record to the dynamic Report array using realloc().
 */
int appendReportRecord(struct Report **list, int *count, int *capacity,
                       const struct Report *newReport)
{
    struct Report *resized;
    int newCapacity;

    if (list == NULL || count == NULL || capacity == NULL || newReport == NULL) {
        return 0;
    }

    if (*list == NULL || *capacity == 0) {
        newCapacity = INITIAL_CAPACITY;
        *list = (struct Report *)calloc((size_t)newCapacity, sizeof(struct Report));
        if (*list == NULL) {
            printf("Memory allocation failed for reports list.\n");
            return 0;
        }
        *capacity = newCapacity;
    } else if (*count >= *capacity) {
        newCapacity = (*capacity) * 2;
        resized = (struct Report *)realloc(*list, (size_t)newCapacity * sizeof(struct Report));
        if (resized == NULL) {
            printf("Memory reallocation failed while growing reports list.\n");
            return 0;
        }
        *list = resized;
        *capacity = newCapacity;
    }

    (*list)[*count] = *newReport;
    (*count)++;
    return 1;
}

/*
 * Generates the next unique Report ID in format SR1001, SR1002, ...
 * Scans all loaded reports so IDs stay unique across application restarts.
 * UNIT III: Demonstrates strcpy() and strcat().
 */
void generateNextReportID(const struct Report *reports, int count, char *outID)
{
    int maxNum = REPORT_ID_START - 1;
    int i;
    int currentNum;
    char numberPart[12];

    for (i = 0; i < count; i++) {
        if (strncmp(reports[i].reportID, "SR", 2) == 0) {
            currentNum = atoi(&reports[i].reportID[2]);
            if (currentNum > maxNum) {
                maxNum = currentNum;
            }
        }
    }

    /* Static counter guarantees monotonic ID within current session as well */
    {
        static int sessionHighest = 0;
        int nextNum = maxNum + 1;
        if (nextNum <= sessionHighest) {
            nextNum = sessionHighest + 1;
        }
        sessionHighest = nextNum;

        sprintf(numberPart, "%d", nextNum);
        strcpy(outID, "SR");
        strcat(outID, numberPart);
    }
}

/*
 * Validates student roll number (4-20 alphanumeric chars, '-' or '/' allowed,
 * must contain at least one digit).
 */
int isValidRollNumber(const char *rollNumber)
{
    int i;
    int len;
    int hasDigit = 0;

    if (rollNumber == NULL) {
        return 0;
    }

    len = (int)strlen(rollNumber);
    if (len < 4 || len >= MAX_ROLL_LEN) {
        return 0;
    }

    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)rollNumber[i];
        if (isdigit(ch)) {
            hasDigit = 1;
        } else if (!isalpha(ch) && ch != '-' && ch != '/') {
            return 0;
        }
    }

    return hasDigit;
}

/*
 * Recursive function to search for a report by Report ID.
 * UNIT IV: Demonstrates recursion with clear base and recursive cases.
 * Returns the array index if found, or -1 if not found.
 */
int searchReportRecursive(const struct Report *reports, int count,
                          int index, const char *targetID)
{
    if (reports == NULL || targetID == NULL || index >= count) {
        return -1;
    }
    if (equalsIgnoreCase(reports[index].reportID, targetID)) {
        return index;
    }
    return searchReportRecursive(reports, count, index + 1, targetID);
}

/*
 * Prints category-specific information stored inside union EmergencyDetail.
 * UNIT V: Tagged Union access.
 */
static void displayUnionDetails(const struct Report *r)
{
    if (equalsIgnoreCase(r->emergencyCategory, "Medical")) {
        printf("  [Medical Detail]    Injured Persons: %d | Ambulance Needed: %s\n",
               r->detail.medical.injuredCount,
               r->detail.medical.ambulanceNeeded ? "Yes" : "No");
    } else if (equalsIgnoreCase(r->emergencyCategory, "Fire")) {
        printf("  [Fire Detail]       Floor Level: %d | Smoke Visible: %s\n",
               r->detail.fire.floorLevel,
               r->detail.fire.smokeVisible ? "Yes" : "No");
    } else if (equalsIgnoreCase(r->emergencyCategory, "Security")) {
        printf("  [Security Detail]   Persons Involved: %d | Active Threat: %s\n",
               r->detail.security.personsInvolved,
               r->detail.security.threatActive ? "Yes" : "No");
    } else if (equalsIgnoreCase(r->emergencyCategory, "Electrical")) {
        printf("  [Electrical Detail] High Voltage Hazard: %s | Power Cut Needed: %s\n",
               r->detail.electrical.voltageHazard ? "Yes" : "No",
               r->detail.electrical.powerCutNeeded ? "Yes" : "No");
    } else {
        printf("  [General Detail]    Urgency (1-3): %d | Quick Note: %s\n",
               r->detail.general.urgencyLevel,
               strlen(r->detail.general.quickNote) > 0 ? r->detail.general.quickNote : "None");
    }
}

/*
 * Displays full details of a single Report structure.
 */
void displaySingleReportDetailed(const struct Report *r)
{
    if (r == NULL) {
        return;
    }

    printf("  Report ID   : %s\n", r->reportID);
    printf("  Status      : %s\n", r->reportStatus);
    printf("  Category    : %s\n", r->emergencyCategory);
    printf("  Registered  : %s\n", r->registrationDate);
    printf("  Student     : %s (Roll: %s, Dept: %s)\n",
           r->reporter.name, r->reporter.rollNumber, r->reporter.department);
    printf("  Location    : %s\n", r->incidentLocation);
    printf("  Description : %s\n", r->incidentDescription);
    displayUnionDetails(r);
    printf("---------------------------------------------\n");
}

/*
 * Displays all registered emergency reports.
 */
void displayAllReports(const struct Report *reports, int count)
{
    int i;

    printf("\n=============================================\n");
    printf("        REGISTERED EMERGENCY REPORTS\n");
    printf("=============================================\n");

    if (reports == NULL || count <= 0) {
        printf("No emergency reports registered yet.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        displaySingleReportDetailed(&reports[i]);
    }
    printf("Total Reports: %d\n", count);
}

/*
 * Helper: collects category-specific details into the Report's union.
 */
static void collectCategoryUnionDetails(struct Report *r, int categoryChoice)
{
    switch (categoryChoice) {
        case 1: /* Medical */
            r->detail.medical.injuredCount =
                readIntInRange("  Approx. number of injured persons (0-50): ", 0, 50);
            r->detail.medical.ambulanceNeeded =
                readIntInRange("  Is an ambulance/stretcher needed? (1=Yes, 0=No): ", 0, 1);
            break;
        case 2: /* Fire */
            r->detail.fire.floorLevel =
                readIntInRange("  Building floor level (0=Ground, 1-20): ", 0, 20);
            r->detail.fire.smokeVisible =
                readIntInRange("  Is heavy smoke visible? (1=Yes, 0=No): ", 0, 1);
            break;
        case 3: /* Security */
            r->detail.security.personsInvolved =
                readIntInRange("  Approx. persons involved (1-50): ", 1, 50);
            r->detail.security.threatActive =
                readIntInRange("  Is the threat currently active? (1=Yes, 0=No): ", 0, 1);
            break;
        case 4: /* Electrical */
            r->detail.electrical.voltageHazard =
                readIntInRange("  Exposed wire / high-voltage spark? (1=Yes, 0=No): ", 0, 1);
            r->detail.electrical.powerCutNeeded =
                readIntInRange("  Immediate main power cut needed? (1=Yes, 0=No): ", 0, 1);
            break;
        case 5: /* General Assistance */
        default:
            r->detail.general.urgencyLevel =
                readIntInRange("  Urgency level (1=Low, 2=Medium, 3=High): ", 1, 3);
            printf("  Short tag/note (optional, max 39 chars): ");
            readLineSafe(r->detail.general.quickNote, MAX_NOTE_LEN);
            break;
    }
}

/*
 * Module 4: Interactive emergency report registration.
 * Collects reporter & incident data, validates inputs, assigns "Pending",
 * generates unique SR-prefixed ID, and saves permanently to reports.dat.
 */
void registerEmergencyReport(struct SafeRouteSystem *sys)
{
    struct Report newReport;
    int i;
    int catChoice;
    char logMsg[128];

    if (sys == NULL) {
        return;
    }

    memset(&newReport, 0, sizeof(struct Report));

    printf("\n=============================================\n");
    printf("     MODULE 4: REGISTER EMERGENCY REPORT\n");
    printf("=============================================\n");
    displaySafetyDisclaimer();

    do {
        printf("Enter Student Name: ");
        if (!readLineSafe(newReport.reporter.name, MAX_NAME_LEN)) {
            printf("Input aborted.\n");
            return;
        }
        if (strlen(newReport.reporter.name) == 0) {
            printf("Error: Student name cannot be empty.\n");
        }
    } while (strlen(newReport.reporter.name) == 0);

    do {
        printf("Enter Roll Number (e.g., AI26001): ");
        if (!readLineSafe(newReport.reporter.rollNumber, MAX_ROLL_LEN)) {
            printf("Input aborted.\n");
            return;
        }
        if (!isValidRollNumber(newReport.reporter.rollNumber)) {
            printf("Error: Roll number must be 4-20 alphanumeric chars with at least 1 digit.\n");
            newReport.reporter.rollNumber[0] = '\0';
        }
    } while (strlen(newReport.reporter.rollNumber) == 0);

    do {
        printf("Enter Department (e.g., B.Tech AI & DS): ");
        if (!readLineSafe(newReport.reporter.department, MAX_DEPT_LEN)) {
            printf("Input aborted.\n");
            return;
        }
        if (strlen(newReport.reporter.department) == 0) {
            printf("Error: Department cannot be empty.\n");
        }
    } while (strlen(newReport.reporter.department) == 0);

    printf("\nSelect Emergency Category:\n");
    for (i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %d. %s\n", i + 1, EMERGENCY_CATEGORIES[i]);
    }
    catChoice = readIntInRange("Enter category choice (1-5): ", 1, NUM_CATEGORIES);
    strcpy(newReport.emergencyCategory, EMERGENCY_CATEGORIES[catChoice - 1]);

    do {
        printf("Enter Incident Location (building/room/area): ");
        if (!readLineSafe(newReport.incidentLocation, MAX_LOC_NAME_LEN)) {
            printf("Input aborted.\n");
            return;
        }
        if (strlen(newReport.incidentLocation) == 0) {
            printf("Error: Incident location cannot be empty.\n");
        }
    } while (strlen(newReport.incidentLocation) == 0);

    do {
        printf("Enter Incident Description: ");
        if (!readLineSafe(newReport.incidentDescription, MAX_DESC_LEN)) {
            printf("Input aborted.\n");
            return;
        }
        if (strlen(newReport.incidentDescription) == 0) {
            printf("Error: Incident description cannot be empty.\n");
        }
    } while (strlen(newReport.incidentDescription) == 0);

    printf("\nAdditional Category-Specific Questions:\n");
    collectCategoryUnionDetails(&newReport, catChoice);

    /* Assign automatic status, timestamp, and unique ID */
    strcpy(newReport.reportStatus, "Pending");
    getCurrentDateTimeString(newReport.registrationDate, MAX_DATE_LEN);
    generateNextReportID(sys->reports, sys->reportCount, newReport.reportID);

    if (!appendReportRecord(&sys->reports, &sys->reportCount,
                            &sys->reportCapacity, &newReport)) {
        printf("Error: Could not store report in memory.\n");
        return;
    }

    /* Persist immediately using binary append mode ("ab") */
    if (appendSingleReportToFile(&newReport)) {
        printf("\n=============================================\n");
        printf("  REPORT REGISTERED SUCCESSFULLY!\n");
        printf("  Your Report ID : %s\n", newReport.reportID);
        printf("  Initial Status : %s\n", newReport.reportStatus);
        printf("  Saved On       : %s\n", newReport.registrationDate);
        printf("=============================================\n");
        printf("Please save your Report ID (%s) to track status later.\n",
               newReport.reportID);

        sprintf(logMsg, "Registered new report %s (%s).",
                newReport.reportID, newReport.emergencyCategory);
        logSystemActivity(logMsg);
    } else {
        printf("Warning: Report stored in memory, but failed to append to file.\n");
    }
    incrementOperationCounter();
}

/*
 * Searches for a report by its Report ID using recursive search.
 */
void searchReportByIDInteractive(const struct Report *reports, int count)
{
    char targetID[MAX_ID_LEN];
    int idx;

    if (reports == NULL || count <= 0) {
        printf("\nNo reports available to search.\n");
        return;
    }

    printf("\nEnter Report ID (e.g., SR1001): ");
    if (!readLineSafe(targetID, MAX_ID_LEN) || strlen(targetID) == 0) {
        printf("Error: Report ID cannot be empty.\n");
        return;
    }

    idx = searchReportRecursive(reports, count, 0, targetID);
    if (idx == -1) {
        printf("No report found with ID '%s'.\n", targetID);
    } else {
        printf("\n--- Report Found ---\n");
        displaySingleReportDetailed(&reports[idx]);
    }
    incrementOperationCounter();
}

/*
 * Searches and displays reports belonging to a selected category.
 */
void searchReportsByCategoryInteractive(const struct Report *reports, int count)
{
    int i;
    int choice;
    int found = 0;
    const char *cat;

    if (reports == NULL || count <= 0) {
        printf("\nNo reports available.\n");
        return;
    }

    printf("\nSelect Category:\n");
    for (i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %d. %s\n", i + 1, EMERGENCY_CATEGORIES[i]);
    }
    choice = readIntInRange("Enter category choice (1-5): ", 1, NUM_CATEGORIES);
    cat = EMERGENCY_CATEGORIES[choice - 1];

    printf("\n--- Reports in Category: %s ---\n", cat);
    for (i = 0; i < count; i++) {
        if (equalsIgnoreCase(reports[i].emergencyCategory, cat)) {
            displaySingleReportDetailed(&reports[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No reports found in '%s'.\n", cat);
    } else {
        printf("Found %d report(s).\n", found);
    }
    incrementOperationCounter();
}

/*
 * Displays reports matching a given status.
 * UNIT II: Demonstrates the 'continue' statement to skip non-matching records.
 */
void displayReportsByStatus(const struct Report *reports, int count,
                            const char *targetStatus)
{
    int i;
    int found = 0;

    printf("\n--- Reports with Status: %s ---\n", targetStatus);
    if (reports == NULL || count <= 0) {
        printf("No reports available.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        if (!equalsIgnoreCase(reports[i].reportStatus, targetStatus)) {
            continue;
        }
        displaySingleReportDetailed(&reports[i]);
        found++;
    }

    if (found == 0) {
        printf("No reports currently have status '%s'.\n", targetStatus);
    } else {
        printf("Total '%s' Reports: %d\n", targetStatus, found);
    }
    incrementOperationCounter();
}

/*
 * Displays a 2D analytics matrix (Categories x Statuses) and statistics.
 * UNIT III: 2D integer array & nested loops.
 * UNIT I: Explicit typecasting and math.h (floor/ceil).
 */
void displayReportStatistics(const struct Report *reports, int count)
{
    int matrix[NUM_CATEGORIES][NUM_STATUSES];
    int r;
    int c;
    int i;
    int resolvedTotal = 0;
    float resolutionRate = 0.0f;

    /* Initialize 2D matrix to zero using nested loops */
    for (r = 0; r < NUM_CATEGORIES; r++) {
        for (c = 0; c < NUM_STATUSES; c++) {
            matrix[r][c] = 0;
        }
    }

    for (i = 0; i < count; i++) {
        int catIdx = -1;
        int statIdx = -1;

        for (r = 0; r < NUM_CATEGORIES; r++) {
            if (equalsIgnoreCase(reports[i].emergencyCategory, EMERGENCY_CATEGORIES[r])) {
                catIdx = r;
                break;
            }
        }
        for (c = 0; c < NUM_STATUSES; c++) {
            if (equalsIgnoreCase(reports[i].reportStatus, REPORT_STATUSES[c])) {
                statIdx = c;
                break;
            }
        }
        if (catIdx >= 0 && statIdx >= 0) {
            matrix[catIdx][statIdx]++;
        }
        if (equalsIgnoreCase(reports[i].reportStatus, "Resolved") ||
            equalsIgnoreCase(reports[i].reportStatus, "Closed")) {
            resolvedTotal++;
        }
    }

    printf("\n=============================================================\n");
    printf("           REPORT ANALYTICS MATRIX (2D ARRAY SUMMARY)\n");
    printf("=============================================================\n");
    printf("%-20s | %-7s | %-11s | %-8s | %-6s\n",
           "Category", "Pending", "In Progress", "Resolved", "Closed");
    printf("-------------------------------------------------------------\n");

    for (r = 0; r < NUM_CATEGORIES; r++) {
        printf("%-20s | %-7d | %-11d | %-8d | %-6d\n",
               EMERGENCY_CATEGORIES[r],
               matrix[r][0], matrix[r][1], matrix[r][2], matrix[r][3]);
    }
    printf("-------------------------------------------------------------\n");

    if (count > 0) {
        resolutionRate = ((float)resolvedTotal / (float)count) * 100.0f;
        printf("Total Reports: %d | Resolved/Closed: %d | Completion: %.1f%% (Floor: %.0f%%)\n",
               count, resolvedTotal, resolutionRate, floor((double)resolutionRate));
    } else {
        printf("Total Reports: 0\n");
    }
    incrementOperationCounter();
}

/*
 * Updates the status of a Report using a structure pointer (pass by reference).
 * UNIT IV: Pointers to structures.
 */
int updateReportStatusByPointer(struct Report *targetReport, const char *newStatus)
{
    if (targetReport == NULL || newStatus == NULL) {
        return 0;
    }
    strcpy(targetReport->reportStatus, newStatus);
    return 1;
}

/*
 * Administrator function: locates a report by ID and updates its status.
 * Uses r+b random-access binary file update to modify the exact record on disk.
 */
void updateReportStatusInteractive(struct SafeRouteSystem *sys)
{
    char targetID[MAX_ID_LEN];
    int idx;
    int statusChoice;
    int i;
    char logMsg[128];

    if (sys == NULL || sys->reportCount == 0) {
        printf("\nNo reports available to update.\n");
        return;
    }

    displayAllReports(sys->reports, sys->reportCount);
    printf("Enter Report ID to update (e.g., SR1001): ");
    if (!readLineSafe(targetID, MAX_ID_LEN) || strlen(targetID) == 0) {
        printf("Error: Report ID cannot be empty.\n");
        return;
    }

    idx = searchReportRecursive(sys->reports, sys->reportCount, 0, targetID);
    if (idx == -1) {
        printf("Error: Report ID '%s' not found.\n", targetID);
        return;
    }

    printf("\nCurrent Report Details:\n");
    displaySingleReportDetailed(&sys->reports[idx]);

    printf("Select New Status:\n");
    for (i = 0; i < NUM_STATUSES; i++) {
        printf("  %d. %s\n", i + 1, REPORT_STATUSES[i]);
    }
    statusChoice = readIntInRange("Enter status choice (1-4): ", 1, NUM_STATUSES);

    updateReportStatusByPointer(&sys->reports[idx], REPORT_STATUSES[statusChoice - 1]);

    if (updateReportRecordInFile(idx, &sys->reports[idx])) {
        printf("Success: Report %s status updated to '%s'.\n",
               sys->reports[idx].reportID, sys->reports[idx].reportStatus);
        sprintf(logMsg, "Updated report %s status to %s.",
                sys->reports[idx].reportID, sys->reports[idx].reportStatus);
        logSystemActivity(logMsg);
    } else {
        /* Fallback full rewrite if random-access update failed */
        if (saveReportsToFile(sys->reports, sys->reportCount)) {
            printf("Success: Report %s status updated to '%s' (saved).\n",
                   sys->reports[idx].reportID, sys->reports[idx].reportStatus);
        } else {
            printf("Warning: Status updated in memory, but file save failed.\n");
        }
    }
    incrementOperationCounter();
}

/*
 * Module 5: Report Viewing & Tracking Sub-menu (Student/User view).
 */
void viewReportsMenu(const struct SafeRouteSystem *sys)
{
    int choice;

    if (sys == NULL) {
        return;
    }

    do {
        printf("\n=============================================\n");
        printf("       MODULE 5: VIEW & TRACK REPORTS\n");
        printf("=============================================\n");
        printf("  1. Display All Registered Reports\n");
        printf("  2. Search Report by Report ID\n");
        printf("  3. Search Reports by Category\n");
        printf("  4. Display Pending Reports\n");
        printf("  5. Display Resolved Reports\n");
        printf("  6. View Report Analytics Summary\n");
        printf("  7. Return to Main Menu\n");
        choice = readIntInRange("Enter your choice (1-7): ", 1, 7);

        switch (choice) {
            case 1:
                displayAllReports(sys->reports, sys->reportCount);
                incrementOperationCounter();
                pauseForUser();
                break;
            case 2:
                searchReportByIDInteractive(sys->reports, sys->reportCount);
                pauseForUser();
                break;
            case 3:
                searchReportsByCategoryInteractive(sys->reports, sys->reportCount);
                pauseForUser();
                break;
            case 4:
                displayReportsByStatus(sys->reports, sys->reportCount, "Pending");
                pauseForUser();
                break;
            case 5:
                displayReportsByStatus(sys->reports, sys->reportCount, "Resolved");
                pauseForUser();
                break;
            case 6:
                displayReportStatistics(sys->reports, sys->reportCount);
                pauseForUser();
                break;
            case 7:
                break;
        }
        if (feof(stdin)) {
            break;
        }
    } while (choice != 7);
}
