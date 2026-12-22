# SafeRoute – Four-Member Team Responsibilities

This mini project is developed by a team of four first-year B.Tech (Artificial Intelligence and Data Science) students. Each member owns a clear set of source files and functions and can independently explain their module's design, data structures, and C concepts. All four members participated in integration and final testing.

---

## Member 1 – Main System and Menu (`main.c`)
- **Primary Responsibility:** Application entry point, command-line argument handling, main menu navigation, Emergency Category Selection (Module 2), and shared safe input/string helper functions.
- **Files Owned:** `main.c`, shared global declarations in `saferoute.h`.
- **Key Functions Implemented:**
  - `main(int argc, char *argv[])` — CLI flags (`--help`, `-h`, `--admin`, `--summary`), initialization, main `do-while` + `switch` loop, cleanup.
  - `displayWelcomeBanner()`, `displayMainMenu()`, `displayCommandHelp()`, `displaySafetyDisclaimer()`.
  - `handleEmergencyCategorySelection()` — Module 2 category lookup using `else-if` ladder, nested `if` priority warnings, matching contacts, and location suggestion.
  - `readLineSafe()`, `readIntInRange()`, `clearInputBuffer()` — Buffer-overflow-safe input handling.
  - `containsIgnoreCase()`, `equalsIgnoreCase()`, `getCurrentDateTimeString()`, `incrementOperationCounter()`.
- **C Concepts to Explain:** Preprocessor directives, `extern` global 2D arrays (`EMERGENCY_CATEGORIES`, `CATEGORY_GUIDANCE`, `REPORT_STATUSES`), `static` counter, `do-while`, `switch`, `else-if`, nested `if`, `argc`/`argv`.

---

## Member 2 – Contact and Location Management (`contacts.c`, `locations.c`)
- **Primary Responsibility:** Emergency Contact Directory (Module 1) and Campus Assistance Directory (Module 3), including searching, duplicate ID prevention, phone validation, and administrator CRUD operations.
- **Files Owned:** `contacts.c`, `locations.c`.
- **Key Functions Implemented (`contacts.c`):**
  - `contactDirectoryMenu()` — Module 1 interactive menu.
  - `displayAllContacts()`, `displaySingleContact()` — Uses pointer arithmetic (`ptr++`).
  - `searchContactsByName()`, `searchContactsByCategory()` — String-based filtering.
  - `findContactIndexByID()`, `isValidPhoneNumber()`, `promptValidatedPhone()` — Duplicate prevention and `goto` phone validation demonstration.
  - `addContactInteractive()`, `updateContactInteractive()`, `appendContactRecord()`.
- **Key Functions Implemented (`locations.c`):**
  - `locationDirectoryMenu()` — Module 3 interactive menu.
  - `displayAllLocations()`, `displaySingleLocation()`.
  - `searchLocationsByName()`, `searchLocationsByCategory()`.
  - `suggestLocationForCategory()` — Integration helper called by Module 2.
  - `addLocationInteractive()`, `updateLocationInteractive()`, `appendLocationRecord()`.
- **C Concepts to Explain:** Pointer arithmetic, `realloc()` via pointer-to-pointer (`**`), `goto` validation loop, `strcmp`/`strcpy`/`strlen`, `ctype.h` (`isdigit`, `tolower`).

---

## Member 3 – Emergency Reporting (`reports.c`)
- **Primary Responsibility:** Emergency Report Registration (Module 4) and Report Management (Module 5), including persistent unique ID generation, recursive ID searching, status filtering, 2D analytics, and pointer-based status updates.
- **Files Owned:** `reports.c`.
- **Key Functions Implemented:**
  - `registerEmergencyReport()` — Collects `Reporter` and `Report` details, validates roll number, fills `union EmergencyDetail`, assigns `Pending`, saves immediately.
  - `generateNextReportID()` — Scans existing records and generates sequential IDs (`SR1001`, `SR1002`, ...) using `strcpy()`, `strcat()`, and `static` session guard.
  - `isValidRollNumber()` — Validates alphanumeric roll numbers.
  - `searchReportRecursive()` — Recursive report lookup by ID.
  - `viewReportsMenu()`, `displayAllReports()`, `displaySingleReportDetailed()`.
  - `searchReportByIDInteractive()`, `searchReportsByCategoryInteractive()`, `displayReportsByStatus()` (uses `continue`).
  - `displayReportStatistics()` — 2D integer array (`matrix[5][4]`), nested loops, `math.h` `floor()`, explicit typecasting.
  - `updateReportStatusByPointer()`, `updateReportStatusInteractive()`, `appendReportRecord()`.
- **C Concepts to Explain:** Nested structures (`Reporter` inside `Report`), tagged `union` (`EmergencyDetail`), recursion, 2D arrays, pointers to structures (`->`), `strcpy`/`strcat`, `continue`.

---

## Member 4 – File Management and Testing (`file_manager.c`, `admin.c`)
- **Primary Responsibility:** Binary and text file persistence, dynamic memory initialization/cleanup, Administrator Panel (Module 6), test execution, and documentation support.
- **Files Owned:** `file_manager.c`, `admin.c`, `docs/test_cases.md`.
- **Key Functions Implemented (`file_manager.c`):**
  - `initializeSystemData()`, `freeSystemMemory()`, `ensureDataDirectoryExists()`.
  - `loadContactsFromFile()`, `saveContactsToFile()`, `loadLocationsFromFile()`, `saveLocationsToFile()`.
  - `loadReportsFromFile()`, `saveReportsToFile()` (safe temp file + `remove()` + `rename()`).
  - `appendSingleReportToFile()` (`"ab"` mode), `updateReportRecordInFile()` (`"r+b"` + `fseek()`).
  - `ensureAdminFileExists()`, `verifyAdminCredentials()`.
  - `exportReportSummaryText()` (`"w"`, `fprintf`, `fputs`, `ceil`), `viewExportedReportSummary()` (`"r"`, `fscanf`, `fgets`, `rewind`).
  - `logSystemActivity()` (`"a"`), `viewActivityLog()`.
- **Key Functions Implemented (`admin.c`):**
  - `adminLoginAndPanel()`, `adminDashboardMenu()`.
- **C Concepts to Explain:** Binary vs. text files, file modes (`r`, `w`, `a`, `rb`, `wb`, `ab`, `r+b`), `fopen`/`fclose`, `fread`/`fwrite`, `fseek`/`ftell`/`rewind`, `remove`/`rename`, `malloc`/`calloc`/`free`.

---

## Integration & Joint Testing
All four members collaborated on:
1. Defining shared structures and prototypes in `saferoute.h`.
2. Resolving compiler warnings under `gcc -Wall -Wextra -ansi -pedantic`.
3. Executing all 24 test cases covering normal flows, error inputs, file persistence, and dynamic memory expansion.
