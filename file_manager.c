/*
 * ============================================================================
 * File        : file_manager.c
 * Project     : SafeRoute - Campus Emergency Assistance and Reporting System
 * Module      : File Management & Data Persistence (UNIT IV & UNIT V)
 * Owner       : Team Member 4 - File Management and Testing
 *
 * Description : Handles all binary (.dat) and text (.txt) file operations,
 *               dynamic memory management (malloc, calloc, realloc, free),
 *               fictional sample data initialization, error recovery, and
 *               activity logging.
 * ============================================================================
 */

#include "saferoute.h"

/*
 * Static helper: seeds clearly labeled FICTIONAL sample contacts
 * when data/contacts.dat does not exist yet.
 */
static int seedSampleContacts(struct Contact **contacts, int *count, int *capacity)
{
    struct Contact samples[5] = {
        {101, "Dr. Asha Verma [SAMPLE]", "Campus Medical Officer",
         "Medical", "000-101-1001"},
        {102, "Mr. Rajesh Nair [SAMPLE]", "Fire Safety Warden",
         "Fire", "000-101-1002"},
        {103, "Mr. Vikram Singh [SAMPLE]", "Chief Security Officer",
         "Security", "000-101-1003"},
        {104, "Ms. Kavita Rao [SAMPLE]", "Senior Electrical Engineer",
         "Electrical", "000-101-1004"},
        {105, "Mr. Suresh Iyer [SAMPLE]", "Student Helpdesk Coordinator",
         "General Assistance", "000-101-1005"}
    };
    int i;

    for (i = 0; i < 5; i++) {
        if (!appendContactRecord(contacts, count, capacity, &samples[i])) {
            return 0;
        }
    }

    if (!saveContactsToFile(*contacts, *count)) {
        printf("Warning: Could not save initial sample contacts to disk.\n");
    }
    return 1;
}

/*
 * Static helper: seeds clearly labeled SAMPLE campus assistance locations
 * when data/locations.dat does not exist yet.
 */
static int seedSampleLocations(struct Location **locations, int *count, int *capacity)
{
    struct Location samples[5] = {
        {201, "Medical Room [SAMPLE]", "Block A - Student Welfare Wing",
         "Ground Floor", "Medical",
         "Enter Main Gate, walk 50m straight past Main Lawn, first door on left.",
         "000-101-1001"},
        {202, "Security Office [SAMPLE]", "Main Gate Guard House",
         "Ground Floor", "Security",
         "Located immediately to the right of the Main Campus Entrance Gate.",
         "000-101-1003"},
        {203, "Administrative Office [SAMPLE]", "Central Academic Block",
         "First Floor", "General Assistance",
         "From Main Reception, take the central staircase to Floor 1, Room 104.",
         "000-101-1006"},
        {204, "Main Reception [SAMPLE]", "Central Academic Block",
         "Ground Floor", "General Assistance",
         "Walk straight from the Main Gate for 80m into the Central Glass Lobby.",
         "000-101-1005"},
        {205, "Electrical Maintenance Office [SAMPLE]", "Utility & Workshop Annex",
         "Ground Floor", "Electrical",
         "Behind Block C, adjacent to the campus generator room. Also handles fire alarms.",
         "000-101-1004"}
    };
    int i;

    for (i = 0; i < 5; i++) {
        if (!appendLocationRecord(locations, count, capacity, &samples[i])) {
            return 0;
        }
    }

    if (!saveLocationsToFile(*locations, *count)) {
        printf("Warning: Could not save initial sample locations to disk.\n");
    }
    return 1;
}

/*
 * Static helper: seeds 2 clearly labeled SAMPLE emergency reports
 * when data/reports.dat does not exist yet, so first-time testers can
 * immediately explore searching and filtering.
 */
static int seedSampleReports(struct Report **reports, int *count, int *capacity)
{
    struct Report r1;
    struct Report r2;

    memset(&r1, 0, sizeof(struct Report));
    strcpy(r1.reportID, "SR1001");
    strcpy(r1.reporter.name, "Aarav Sharma [SAMPLE]");
    strcpy(r1.reporter.rollNumber, "AI26001");
    strcpy(r1.reporter.department, "B.Tech AI & DS");
    strcpy(r1.emergencyCategory, "Medical");
    strcpy(r1.incidentLocation, "Sample Basketball Court");
    strcpy(r1.incidentDescription, "Minor ankle sprain during practice (Sample record).");
    strcpy(r1.reportStatus, "Pending");
    strcpy(r1.registrationDate, "2026-12-01 10:15");
    r1.detail.medical.injuredCount = 1;
    r1.detail.medical.ambulanceNeeded = 0;

    memset(&r2, 0, sizeof(struct Report));
    strcpy(r2.reportID, "SR1002");
    strcpy(r2.reporter.name, "Meera Krishnan [SAMPLE]");
    strcpy(r2.reporter.rollNumber, "AI26014");
    strcpy(r2.reporter.department, "B.Tech AI & DS");
    strcpy(r2.emergencyCategory, "Electrical");
    strcpy(r2.incidentLocation, "Sample Lab Corridor 2");
    strcpy(r2.incidentDescription, "Flickering corridor switchboard noticed (Sample record).");
    strcpy(r2.reportStatus, "Resolved");
    strcpy(r2.registrationDate, "2026-12-02 14:30");
    r2.detail.electrical.voltageHazard = 0;
    r2.detail.electrical.powerCutNeeded = 0;

    if (!appendReportRecord(reports, count, capacity, &r1)) {
        return 0;
    }
    if (!appendReportRecord(reports, count, capacity, &r2)) {
        return 0;
    }

    if (!saveReportsToFile(*reports, *count)) {
        printf("Warning: Could not save initial sample reports to disk.\n");
    }
    return 1;
}

/*
 * Ensures the "data" directory exists before creating files inside it.
 * Uses standard C system() with a Windows-safe command.
 */
void ensureDataDirectoryExists(void)
{
    system("if not exist data mkdir data");
}

/*
 * Initializes all dynamic arrays and loads persisted records from disk.
 * Creates sample data files safely if any file is missing.
 */
int initializeSystemData(struct SafeRouteSystem *sys)
{
    if (sys == NULL) {
        return 0;
    }

    ensureDataDirectoryExists();

    /* Initialize pointers and counters to safe defaults */
    sys->contacts = NULL;
    sys->contactCount = 0;
    sys->contactCapacity = 0;

    sys->locations = NULL;
    sys->locationCount = 0;
    sys->locationCapacity = 0;

    sys->reports = NULL;
    sys->reportCount = 0;
    sys->reportCapacity = 0;

    /* Ensure sample admin credential file exists */
    if (!ensureAdminFileExists()) {
        printf("Warning: Could not initialize admin credential file.\n");
    }

    /* Load contacts or seed sample contacts if file is missing */
    if (!loadContactsFromFile(&sys->contacts, &sys->contactCount, &sys->contactCapacity)) {
        printf("[Info] '%s' not found. Creating sample contacts file...\n", CONTACTS_FILE);
        if (!seedSampleContacts(&sys->contacts, &sys->contactCount, &sys->contactCapacity)) {
            printf("Error: Unable to allocate memory for contacts.\n");
            return 0;
        }
    }

    /* Load locations or seed sample locations if file is missing */
    if (!loadLocationsFromFile(&sys->locations, &sys->locationCount, &sys->locationCapacity)) {
        printf("[Info] '%s' not found. Creating sample locations file...\n", LOCATIONS_FILE);
        if (!seedSampleLocations(&sys->locations, &sys->locationCount, &sys->locationCapacity)) {
            printf("Error: Unable to allocate memory for locations.\n");
            return 0;
        }
    }

    /* Load reports or seed sample reports if file is missing */
    if (!loadReportsFromFile(&sys->reports, &sys->reportCount, &sys->reportCapacity)) {
        printf("[Info] '%s' not found. Creating sample reports file...\n", REPORTS_FILE);
        if (!seedSampleReports(&sys->reports, &sys->reportCount, &sys->reportCapacity)) {
            printf("Error: Unable to allocate memory for reports.\n");
            return 0;
        }
    }

    logSystemActivity("SafeRoute system initialized.");
    return 1;
}

/*
 * Releases all dynamically allocated memory before program termination.
 * UNIT IV: free()
 */
void freeSystemMemory(struct SafeRouteSystem *sys)
{
    if (sys == NULL) {
        return;
    }

    if (sys->contacts != NULL) {
        free(sys->contacts);
        sys->contacts = NULL;
    }
    if (sys->locations != NULL) {
        free(sys->locations);
        sys->locations = NULL;
    }
    if (sys->reports != NULL) {
        free(sys->reports);
        sys->reports = NULL;
    }

    sys->contactCount = 0;
    sys->contactCapacity = 0;
    sys->locationCount = 0;
    sys->locationCapacity = 0;
    sys->reportCount = 0;
    sys->reportCapacity = 0;
}

/*
 * Loads Contact records from binary file (mode: "rb").
 * Demonstrates fseek(), ftell(), rewind(), malloc(), and fread().
 */
int loadContactsFromFile(struct Contact **contacts, int *count, int *capacity)
{
    FILE *fp;
    long fileSize;
    int recordCount;
    int allocCapacity;
    size_t readItems;

    fp = fopen(CONTACTS_FILE, "rb");
    if (fp == NULL) {
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    fileSize = ftell(fp);
    rewind(fp);

    if (fileSize < 0) {
        printf("Error: Could not determine size of %s.\n", CONTACTS_FILE);
        fclose(fp);
        return 0;
    }

    if (fileSize % (long)sizeof(struct Contact) != 0) {
        printf("Warning: '%s' may contain corrupted trailing bytes. Loading valid records only.\n",
               CONTACTS_FILE);
    }

    recordCount = (int)(fileSize / (long)sizeof(struct Contact));
    allocCapacity = (recordCount > INITIAL_CAPACITY) ? recordCount : INITIAL_CAPACITY;

    /* UNIT IV: Dynamic allocation with malloc() */
    *contacts = (struct Contact *)malloc((size_t)allocCapacity * sizeof(struct Contact));
    if (*contacts == NULL) {
        printf("Memory allocation failed while loading contacts.\n");
        fclose(fp);
        return 0;
    }

    if (recordCount > 0) {
        readItems = fread(*contacts, sizeof(struct Contact), (size_t)recordCount, fp);
        *count = (int)readItems;
    } else {
        *count = 0;
    }

    *capacity = allocCapacity;
    fclose(fp);
    return 1;
}

/*
 * Saves all Contact records to binary file (mode: "wb").
 */
int saveContactsToFile(const struct Contact *contacts, int count)
{
    FILE *fp;
    size_t written;

    ensureDataDirectoryExists();
    fp = fopen(CONTACTS_FILE, "wb");
    if (fp == NULL) {
        printf("Error: Unable to open '%s' for writing.\n", CONTACTS_FILE);
        return 0;
    }

    if (count > 0 && contacts != NULL) {
        written = fwrite(contacts, sizeof(struct Contact), (size_t)count, fp);
        if ((int)written != count) {
            printf("Error: Failed to write all contact records.\n");
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

/*
 * Loads Location records from binary file (mode: "rb").
 * Demonstrates calloc() for zero-initialized allocation.
 */
int loadLocationsFromFile(struct Location **locations, int *count, int *capacity)
{
    FILE *fp;
    long fileSize;
    int recordCount;
    int allocCapacity;
    size_t readItems;

    fp = fopen(LOCATIONS_FILE, "rb");
    if (fp == NULL) {
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    fileSize = ftell(fp);
    rewind(fp);

    if (fileSize < 0) {
        printf("Error: Could not determine size of %s.\n", LOCATIONS_FILE);
        fclose(fp);
        return 0;
    }

    if (fileSize % (long)sizeof(struct Location) != 0) {
        printf("Warning: '%s' may contain corrupted trailing bytes. Loading valid records only.\n",
               LOCATIONS_FILE);
    }

    recordCount = (int)(fileSize / (long)sizeof(struct Location));
    allocCapacity = (recordCount > INITIAL_CAPACITY) ? recordCount : INITIAL_CAPACITY;

    /* UNIT IV: Dynamic allocation with calloc() */
    *locations = (struct Location *)calloc((size_t)allocCapacity, sizeof(struct Location));
    if (*locations == NULL) {
        printf("Memory allocation failed while loading locations.\n");
        fclose(fp);
        return 0;
    }

    if (recordCount > 0) {
        readItems = fread(*locations, sizeof(struct Location), (size_t)recordCount, fp);
        *count = (int)readItems;
    } else {
        *count = 0;
    }

    *capacity = allocCapacity;
    fclose(fp);
    return 1;
}

/*
 * Saves all Location records to binary file (mode: "wb").
 */
int saveLocationsToFile(const struct Location *locations, int count)
{
    FILE *fp;
    size_t written;

    ensureDataDirectoryExists();
    fp = fopen(LOCATIONS_FILE, "wb");
    if (fp == NULL) {
        printf("Error: Unable to open '%s' for writing.\n", LOCATIONS_FILE);
        return 0;
    }

    if (count > 0 && locations != NULL) {
        written = fwrite(locations, sizeof(struct Location), (size_t)count, fp);
        if ((int)written != count) {
            printf("Error: Failed to write all location records.\n");
            fclose(fp);
            return 0;
        }
    }

    fclose(fp);
    return 1;
}

/*
 * Loads Report records from binary file (mode: "rb").
 */
int loadReportsFromFile(struct Report **reports, int *count, int *capacity)
{
    FILE *fp;
    long fileSize;
    int recordCount;
    int allocCapacity;
    size_t readItems;

    fp = fopen(REPORTS_FILE, "rb");
    if (fp == NULL) {
        return 0;
    }

    fseek(fp, 0, SEEK_END);
    fileSize = ftell(fp);
    rewind(fp);

    if (fileSize < 0) {
        printf("Error: Could not determine size of %s.\n", REPORTS_FILE);
        fclose(fp);
        return 0;
    }

    if (fileSize % (long)sizeof(struct Report) != 0) {
        printf("Warning: '%s' may contain corrupted trailing bytes. Loading valid records only.\n",
               REPORTS_FILE);
    }

    recordCount = (int)(fileSize / (long)sizeof(struct Report));
    allocCapacity = (recordCount > INITIAL_CAPACITY) ? recordCount : INITIAL_CAPACITY;

    *reports = (struct Report *)calloc((size_t)allocCapacity, sizeof(struct Report));
    if (*reports == NULL) {
        printf("Memory allocation failed while loading reports.\n");
        fclose(fp);
        return 0;
    }

    if (recordCount > 0) {
        readItems = fread(*reports, sizeof(struct Report), (size_t)recordCount, fp);
        *count = (int)readItems;
    } else {
        *count = 0;
    }

    *capacity = allocCapacity;
    fclose(fp);
    return 1;
}

/*
 * Saves all Report records safely using a temporary file, remove(), and rename().
 * UNIT V: Demonstrates wb mode, remove(), and rename().
 */
int saveReportsToFile(const struct Report *reports, int count)
{
    FILE *fp;
    size_t written;

    ensureDataDirectoryExists();
    fp = fopen(REPORTS_TEMP_FILE, "wb");
    if (fp == NULL) {
        printf("Error: Unable to create temporary report file '%s'.\n", REPORTS_TEMP_FILE);
        return 0;
    }

    if (count > 0 && reports != NULL) {
        written = fwrite(reports, sizeof(struct Report), (size_t)count, fp);
        if ((int)written != count) {
            printf("Error: Failed to write report records safely.\n");
            fclose(fp);
            remove(REPORTS_TEMP_FILE);
            return 0;
        }
    }

    fclose(fp);

    /* Replace old reports.dat with the newly verified temporary file */
    remove(REPORTS_FILE);
    if (rename(REPORTS_TEMP_FILE, REPORTS_FILE) != 0) {
        printf("Error: Failed to finalize '%s'.\n", REPORTS_FILE);
        return 0;
    }

    return 1;
}

/*
 * Appends a single new Report record to data/reports.dat using "ab" mode.
 * Ensures newly registered reports are persisted immediately without overwriting.
 */
int appendSingleReportToFile(const struct Report *report)
{
    FILE *fp;
    size_t written;

    if (report == NULL) {
        return 0;
    }

    ensureDataDirectoryExists();
    fp = fopen(REPORTS_FILE, "ab");
    if (fp == NULL) {
        printf("Error: Unable to open '%s' in append mode.\n", REPORTS_FILE);
        return 0;
    }

    written = fwrite(report, sizeof(struct Report), 1, fp);
    fclose(fp);

    return (written == 1) ? 1 : 0;
}

/*
 * Updates an existing Report record directly inside data/reports.dat.
 * UNIT V: Demonstrates "r+b" mode and fseek() for random-access binary update.
 */
int updateReportRecordInFile(int recordIndex, const struct Report *updatedReport)
{
    FILE *fp;
    long byteOffset;
    size_t written;

    if (recordIndex < 0 || updatedReport == NULL) {
        return 0;
    }

    fp = fopen(REPORTS_FILE, "r+b");
    if (fp == NULL) {
        printf("Error: Unable to open '%s' for random-access update.\n", REPORTS_FILE);
        return 0;
    }

    byteOffset = (long)recordIndex * (long)sizeof(struct Report);
    if (fseek(fp, byteOffset, SEEK_SET) != 0) {
        printf("Error: Seek failed while updating report record.\n");
        fclose(fp);
        return 0;
    }

    written = fwrite(updatedReport, sizeof(struct Report), 1, fp);
    fclose(fp);

    return (written == 1) ? 1 : 0;
}

/*
 * Creates data/admin.dat with a sample academic demonstration account if missing.
 * DISCLAIMER: Plain-text credential storage is for offline academic demo ONLY.
 */
int ensureAdminFileExists(void)
{
    FILE *fp;
    struct AdminAccount defaultAdmin;

    fp = fopen(ADMIN_FILE, "rb");
    if (fp != NULL) {
        fclose(fp);
        return 1;
    }

    ensureDataDirectoryExists();
    fp = fopen(ADMIN_FILE, "wb");
    if (fp == NULL) {
        return 0;
    }

    memset(&defaultAdmin, 0, sizeof(struct AdminAccount));
    /* Fictional academic demo credentials (do NOT use in production) */
    strcpy(defaultAdmin.username, "admin");
    strcpy(defaultAdmin.password, "safe2026");

    fwrite(&defaultAdmin, sizeof(struct AdminAccount), 1, fp);
    fclose(fp);
    return 1;
}

/*
 * Verifies administrator login against data/admin.dat.
 */
int verifyAdminCredentials(const char *username, const char *password)
{
    FILE *fp;
    struct AdminAccount stored;

    if (username == NULL || password == NULL) {
        return 0;
    }

    if (!ensureAdminFileExists()) {
        return 0;
    }

    fp = fopen(ADMIN_FILE, "rb");
    if (fp == NULL) {
        printf("Error: Could not open '%s'.\n", ADMIN_FILE);
        return 0;
    }

    while (fread(&stored, sizeof(struct AdminAccount), 1, fp) == 1) {
        if (strcmp(stored.username, username) == 0 &&
            strcmp(stored.password, password) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/*
 * Exports all reports to a human-readable text file (data/report_summary.txt).
 * UNIT V: Demonstrates text file writing with "w", fprintf(), and fputs().
 * UNIT I & III: Demonstrates typecasting and math.h (ceil).
 */
int exportReportSummaryText(const struct Report *reports, int count)
{
    FILE *fp;
    char timestamp[MAX_DATE_LEN];
    int i;
    int pendingCount = 0;
    int resolvedOrClosed = 0;
    double resolutionPercent = 0.0;

    ensureDataDirectoryExists();
    fp = fopen(SUMMARY_TEXT_FILE, "w");
    if (fp == NULL) {
        printf("Error: Could not open '%s' for writing.\n", SUMMARY_TEXT_FILE);
        return 0;
    }

    getCurrentDateTimeString(timestamp, MAX_DATE_LEN);

    for (i = 0; i < count; i++) {
        if (strcmp(reports[i].reportStatus, "Pending") == 0) {
            pendingCount++;
        } else if (strcmp(reports[i].reportStatus, "Resolved") == 0 ||
                   strcmp(reports[i].reportStatus, "Closed") == 0) {
            resolvedOrClosed++;
        }
    }

    if (count > 0) {
        /* Explicit typecasting from int to double (UNIT I) */
        resolutionPercent = ((double)resolvedOrClosed / (double)count) * 100.0;
    }

    fputs("=================================================================\n", fp);
    fputs("         SAFEROUTE - CAMPUS EMERGENCY REPORT SUMMARY             \n", fp);
    fputs("   (Offline Academic Simulation - Do Not Use for Real Dispatch)  \n", fp);
    fputs("=================================================================\n", fp);
    fprintf(fp, "Generated On       : %s\n", timestamp);
    fprintf(fp, "Total Reports      : %d\n", count);
    fprintf(fp, "Pending Reports    : %d\n", pendingCount);
    fprintf(fp, "Resolved/Closed    : %d\n", resolvedOrClosed);
    fprintf(fp, "Resolution Rate    : %.2f%% (Rounded Ceiling: %.0f%%)\n",
            resolutionPercent, ceil(resolutionPercent));
    fputs("-----------------------------------------------------------------\n", fp);

    if (count == 0) {
        fputs("No emergency reports registered.\n", fp);
    } else {
        for (i = 0; i < count; i++) {
            fprintf(fp,
                    "[%d] ID: %s | Category: %s | Status: %s\n"
                    "    Reporter   : %s (Roll: %s, Dept: %s)\n"
                    "    Location   : %s\n"
                    "    Date/Time  : %s\n"
                    "    Description: %s\n"
                    "-----------------------------------------------------------------\n",
                    i + 1,
                    reports[i].reportID,
                    reports[i].emergencyCategory,
                    reports[i].reportStatus,
                    reports[i].reporter.name,
                    reports[i].reporter.rollNumber,
                    reports[i].reporter.department,
                    reports[i].incidentLocation,
                    reports[i].registrationDate,
                    reports[i].incidentDescription);
        }
    }

    fclose(fp);
    logSystemActivity("Exported report summary to data/report_summary.txt.");
    return 1;
}

/*
 * Reads and displays data/report_summary.txt using "r" mode, fscanf(), and fgets().
 */
void viewExportedReportSummary(void)
{
    FILE *fp;
    char line[256];
    char marker[32];
    int parsedCount = -1;

    fp = fopen(SUMMARY_TEXT_FILE, "r");
    if (fp == NULL) {
        printf("\nNo exported summary file found at '%s'.\n", SUMMARY_TEXT_FILE);
        printf("Export a summary first from the Administrator Panel.\n");
        return;
    }

    printf("\n--- Contents of %s ---\n\n", SUMMARY_TEXT_FILE);

    /*
     * UNIT V: Demonstrate fscanf() by scanning header lines until
     * "Total Reports : <N>" is found, then rewind() to print full text.
     */
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (sscanf(line, "Total %31s : %d", marker, &parsedCount) == 2) {
            break;
        }
    }
    rewind(fp);

    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }

    if (parsedCount >= 0) {
        printf("\n[Verified via file scan: %d report(s) listed in summary]\n", parsedCount);
    }

    /* Also demonstrate direct fscanf() on a minimal helper check if needed:
       read first token from file after rewind */
    rewind(fp);
    if (fscanf(fp, "%31s", marker) == 1) {
        printf("[Summary header verified: %s]\n", marker);
    }

    fclose(fp);
}

/*
 * Appends a timestamped activity message to data/activity_log.txt.
 * UNIT V: Demonstrates "a" (append text) file mode.
 */
void logSystemActivity(const char *actionMessage)
{
    FILE *fp;
    char timestamp[MAX_DATE_LEN];

    if (actionMessage == NULL) {
        return;
    }

    fp = fopen(ACTIVITY_LOG_FILE, "a");
    if (fp == NULL) {
        return;
    }

    getCurrentDateTimeString(timestamp, MAX_DATE_LEN);
    fprintf(fp, "[%s] %s\n", timestamp, actionMessage);
    fclose(fp);
}

/*
 * Displays the recorded session activity log from data/activity_log.txt.
 */
void viewActivityLog(void)
{
    FILE *fp;
    char line[256];
    int lineCount = 0;

    fp = fopen(ACTIVITY_LOG_FILE, "r");
    if (fp == NULL) {
        printf("\nActivity log is currently empty.\n");
        return;
    }

    printf("\n=============================================\n");
    printf("          SYSTEM ACTIVITY LOG\n");
    printf("=============================================\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
        lineCount++;
    }

    if (lineCount == 0) {
        printf("No entries found in activity log.\n");
    }

    fclose(fp);
}
