/*
 * ============================================================================
 * File        : saferoute.h
 * Project     : SafeRoute - Campus Emergency Assistance and Reporting System
 * Description : Shared header file containing constants, data structures,
 *               union definitions, external variables, and function prototypes
 *               for all modules of the SafeRoute application.
 *
 * Team        : 4 First-Year B.Tech (AI & DS) Students
 * Standard    : ANSI C (C89/C90 compatible for GCC / Dev-C++ / VS Code)
 *
 * DISCLAIMER  : This is an offline academic software simulation.
 *               All sample contacts, locations, and credentials are fictional
 *               and for demonstration purposes only.
 * ============================================================================
 */

#ifndef SAFEROUTE_H
#define SAFEROUTE_H

/* Allowed Standard C Libraries Only */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>

/* ============================================================================
 * PREPROCESSOR CONSTANTS & LIMITS (UNIT I: Preprocessor Directives)
 * ============================================================================ */

#define APP_NAME               "SAFEROUTE"
#define APP_SUBTITLE           "CAMPUS EMERGENCY ASSISTANCE SYSTEM"
#define INITIAL_CAPACITY       8
#define REPORT_ID_START        1001

/* Fixed string buffer sizes to prevent buffer overflows */
#define MAX_ID_LEN             16
#define MAX_NAME_LEN           64
#define MAX_DESIGNATION_LEN    64
#define MAX_CATEGORY_LEN       32
#define MAX_PHONE_LEN          20
#define MAX_ROLL_LEN           24
#define MAX_DEPT_LEN           48
#define MAX_LOC_NAME_LEN       64
#define MAX_BUILDING_LEN       64
#define MAX_FLOOR_LEN          24
#define MAX_DIRECTIONS_LEN     160
#define MAX_DESC_LEN           240
#define MAX_STATUS_LEN         20
#define MAX_DATE_LEN           24
#define MAX_USERNAME_LEN       32
#define MAX_PASSWORD_LEN       32
#define MAX_NOTE_LEN           40

/* Category and status counts for 2D arrays (UNIT III) */
#define NUM_CATEGORIES         5
#define NUM_STATUSES           4

/* Data file paths (UNIT V: File Management) */
#define DATA_DIR               "data"
#define CONTACTS_FILE          "data/contacts.dat"
#define LOCATIONS_FILE         "data/locations.dat"
#define REPORTS_FILE           "data/reports.dat"
#define REPORTS_TEMP_FILE      "data/reports.tmp"
#define ADMIN_FILE             "data/admin.dat"
#define SUMMARY_TEXT_FILE      "data/report_summary.txt"
#define ACTIVITY_LOG_FILE      "data/activity_log.txt"

/* ============================================================================
 * USER-DEFINED DATA TYPES (UNIT V: Structures, Nested Structs, Unions)
 * ============================================================================ */

/*
 * Structure: Contact
 * Represents an emergency contact person or desk on campus.
 */
struct Contact {
    int contactID;
    char name[MAX_NAME_LEN];
    char designation[MAX_DESIGNATION_LEN];
    char category[MAX_CATEGORY_LEN];
    char phoneNumber[MAX_PHONE_LEN];
};

/*
 * Structure: Reporter
 * Represents the student registering an emergency incident.
 * Used as a nested structure inside struct Report.
 */
struct Reporter {
    char name[MAX_NAME_LEN];
    char rollNumber[MAX_ROLL_LEN];
    char department[MAX_DEPT_LEN];
};

/*
 * Union: EmergencyDetail
 * Demonstrates a C union where all members share the same memory location.
 * Only one category-specific block is active depending on emergencyCategory.
 */
union EmergencyDetail {
    struct {
        int injuredCount;
        int ambulanceNeeded; /* 1 = Yes, 0 = No */
    } medical;
    struct {
        int floorLevel;
        int smokeVisible;    /* 1 = Yes, 0 = No */
    } fire;
    struct {
        int personsInvolved;
        int threatActive;    /* 1 = Yes, 0 = No */
    } security;
    struct {
        int voltageHazard;   /* 1 = High/Exposed Wire, 0 = Minor Fault */
        int powerCutNeeded;  /* 1 = Yes, 0 = No */
    } electrical;
    struct {
        int urgencyLevel;    /* 1 = Low, 2 = Medium, 3 = High */
        char quickNote[MAX_NOTE_LEN];
    } general;
};

/*
 * Structure: Report
 * Represents a registered campus emergency incident.
 * Demonstrates nested struct (Reporter) and union (EmergencyDetail).
 */
struct Report {
    char reportID[MAX_ID_LEN];
    struct Reporter reporter;
    char emergencyCategory[MAX_CATEGORY_LEN];
    char incidentLocation[MAX_LOC_NAME_LEN];
    char incidentDescription[MAX_DESC_LEN];
    char reportStatus[MAX_STATUS_LEN];
    char registrationDate[MAX_DATE_LEN];
    union EmergencyDetail detail;
};

/*
 * Structure: Location
 * Represents a physical campus assistance location with text directions.
 */
struct Location {
    int locationID;
    char locationName[MAX_LOC_NAME_LEN];
    char buildingName[MAX_BUILDING_LEN];
    char floor[MAX_FLOOR_LEN];
    char category[MAX_CATEGORY_LEN];
    char directions[MAX_DIRECTIONS_LEN];
    char contactNumber[MAX_PHONE_LEN];
};

/*
 * Structure: AdminAccount
 * Stores sample administrator credentials for offline academic simulation.
 * NOTE: Plain-text storage is for offline classroom demonstration ONLY.
 */
struct AdminAccount {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
};

/*
 * Structure: SafeRouteSystem
 * Holds dynamic arrays and counts for all runtime records.
 */
struct SafeRouteSystem {
    struct Contact *contacts;
    int contactCount;
    int contactCapacity;

    struct Location *locations;
    int locationCount;
    int locationCapacity;

    struct Report *reports;
    int reportCount;
    int reportCapacity;
};

/* ============================================================================
 * EXTERNAL GLOBAL DATA (UNIT III & V: 2D Arrays & extern Storage Class)
 * ============================================================================ */

extern const char *APP_VERSION;
extern int totalSessionOperations;

/* Two-dimensional character arrays for categories and report statuses */
extern const char EMERGENCY_CATEGORIES[NUM_CATEGORIES][MAX_CATEGORY_LEN];
extern const char CATEGORY_GUIDANCE[NUM_CATEGORIES][160];
extern const char REPORT_STATUSES[NUM_STATUSES][MAX_STATUS_LEN];

/* ============================================================================
 * FUNCTION PROTOTYPES - MEMBER 1: MAIN SYSTEM, MENU & CATEGORY SELECTION
 * (Implemented in main.c)
 * ============================================================================ */

void displayWelcomeBanner(void);
void displayMainMenu(void);
void displayCommandHelp(const char *programName);
void handleEmergencyCategorySelection(const struct SafeRouteSystem *sys);
void displaySafetyDisclaimer(void);

/* Shared safe input and string utility functions (implemented in main.c) */
void clearInputBuffer(void);
int readLineSafe(char *buffer, int maxLength);
int readIntInRange(const char *prompt, int minVal, int maxVal);
int containsIgnoreCase(const char *haystack, const char *needle);
int equalsIgnoreCase(const char *a, const char *b);
void getCurrentDateTimeString(char *buffer, int maxLength);
void pauseForUser(void);
void incrementOperationCounter(void);

/* ============================================================================
 * FUNCTION PROTOTYPES - MEMBER 2: CONTACT & LOCATION MANAGEMENT
 * (Implemented in contacts.c and locations.c)
 * ============================================================================ */

/* Contact Directory (Module 1 - contacts.c) */
void contactDirectoryMenu(const struct SafeRouteSystem *sys);
void displayAllContacts(const struct Contact *contacts, int count);
void displaySingleContact(const struct Contact *c);
void searchContactsByName(const struct Contact *contacts, int count);
void searchContactsByCategory(const struct Contact *contacts, int count);
int findContactIndexByID(const struct Contact *contacts, int count, int contactID);
int isValidPhoneNumber(const char *phone);
void promptValidatedPhone(char *phoneOut, int maxLength);
void addContactInteractive(struct SafeRouteSystem *sys);
void updateContactInteractive(struct SafeRouteSystem *sys);
int appendContactRecord(struct Contact **list, int *count, int *capacity,
                        const struct Contact *newContact);

/* Campus Assistance Directory (Module 3 - locations.c) */
void locationDirectoryMenu(const struct SafeRouteSystem *sys);
void displayAllLocations(const struct Location *locations, int count);
void displaySingleLocation(const struct Location *loc);
void searchLocationsByName(const struct Location *locations, int count);
void searchLocationsByCategory(const struct Location *locations, int count);
int findLocationIndexByID(const struct Location *locations, int count, int locationID);
void addLocationInteractive(struct SafeRouteSystem *sys);
void updateLocationInteractive(struct SafeRouteSystem *sys);
int appendLocationRecord(struct Location **list, int *count, int *capacity,
                         const struct Location *newLocation);
void suggestLocationForCategory(const struct Location *locations, int count,
                                const char *category);

/* ============================================================================
 * FUNCTION PROTOTYPES - MEMBER 3: EMERGENCY REPORTING & MANAGEMENT
 * (Implemented in reports.c)
 * ============================================================================ */

/* Report Registration & Management (Modules 4 & 5 - reports.c) */
void registerEmergencyReport(struct SafeRouteSystem *sys);
void viewReportsMenu(const struct SafeRouteSystem *sys);
void displayAllReports(const struct Report *reports, int count);
void displaySingleReportDetailed(const struct Report *r);
void generateNextReportID(const struct Report *reports, int count, char *outID);
int isValidRollNumber(const char *rollNumber);
int searchReportRecursive(const struct Report *reports, int count,
                          int index, const char *targetID);
void searchReportByIDInteractive(const struct Report *reports, int count);
void searchReportsByCategoryInteractive(const struct Report *reports, int count);
void displayReportsByStatus(const struct Report *reports, int count,
                            const char *targetStatus);
void displayReportStatistics(const struct Report *reports, int count);
int updateReportStatusByPointer(struct Report *targetReport, const char *newStatus);
void updateReportStatusInteractive(struct SafeRouteSystem *sys);
int appendReportRecord(struct Report **list, int *count, int *capacity,
                       const struct Report *newReport);

/* ============================================================================
 * FUNCTION PROTOTYPES - MEMBER 4: FILE MANAGEMENT & ADMINISTRATOR PANEL
 * (Implemented in file_manager.c and admin.c)
 * ============================================================================ */

/* File Management (file_manager.c) */
void ensureDataDirectoryExists(void);
int initializeSystemData(struct SafeRouteSystem *sys);
void freeSystemMemory(struct SafeRouteSystem *sys);

int loadContactsFromFile(struct Contact **contacts, int *count, int *capacity);
int saveContactsToFile(const struct Contact *contacts, int count);

int loadLocationsFromFile(struct Location **locations, int *count, int *capacity);
int saveLocationsToFile(const struct Location *locations, int count);

int loadReportsFromFile(struct Report **reports, int *count, int *capacity);
int saveReportsToFile(const struct Report *reports, int count);
int appendSingleReportToFile(const struct Report *report);
int updateReportRecordInFile(int recordIndex, const struct Report *updatedReport);

int ensureAdminFileExists(void);
int verifyAdminCredentials(const char *username, const char *password);

int exportReportSummaryText(const struct Report *reports, int count);
void viewExportedReportSummary(void);
void logSystemActivity(const char *actionMessage);
void viewActivityLog(void);

/* Administrator Panel (Module 6 - admin.c) */
void adminLoginAndPanel(struct SafeRouteSystem *sys);
void adminDashboardMenu(struct SafeRouteSystem *sys);

#endif /* SAFEROUTE_H */
