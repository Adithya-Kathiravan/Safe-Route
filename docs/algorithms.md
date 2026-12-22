# SafeRoute – Algorithms

This document presents the step-by-step algorithms for all ten core workflows of the SafeRoute system. Each algorithm matches the actual implementation in the C source code.

---

## Algorithm 1: Main Application Workflow
- **Title:** Main Application Initialization and Menu Loop
- **Input:** Optional command-line arguments (`argc`, `argv`), user menu selections (`1–7`).
- **Output:** Console UI execution, updated binary/text files, clean memory release.
- **Steps:**
  1. Start program in `main(argc, argv)`.
  2. Check command-line arguments (`--help`/`-h`, `--admin`, `--summary`). If `--help`, print usage and exit.
  3. Call `initializeSystemData(&sys)` to ensure `data/` exists and load `contacts.dat`, `locations.dat`, `reports.dat`, and `admin.dat` (creating sample files if any are missing).
  4. If `--summary` is active, display 2D report statistics, export `data/report_summary.txt`, free memory, and exit.
  5. Display welcome banner and offline simulation disclaimer.
  6. If `--admin` is active, run `adminLoginAndPanel(&sys)`.
  7. Enter `do-while` loop: display Main Menu (`1–7`) and read validated choice.
  8. Dispatch selected module via `switch(choice)` until `choice == 7`.
  9. Log session closure, call `freeSystemMemory(&sys)`, and terminate with exit code `0`.

---

## Algorithm 2: Main Menu Navigation
- **Title:** Safe Menu Input Validation and Dispatch
- **Input:** User keyboard input string at prompt (`1–7`).
- **Output:** Valid integer choice in `[minVal, maxVal]` and module invocation.
- **Steps:**
  1. Display prompt message.
  2. Read input line safely using `readLineSafe()` (`fgets()` + newline removal + buffer flush).
  3. If input line is empty, print error message and repeat from Step 1.
  4. Convert string using `strtol()` and verify no trailing non-digit characters exist.
  5. If non-numeric or outside `[minVal, maxVal]`, print range error and repeat from Step 1.
  6. Return validated integer to caller's `switch` statement.

---

## Algorithm 3: Emergency Contact Searching
- **Title:** Case-Insensitive Contact Search by Name or Category
- **Input:** Array of `Contact` structs (`contacts`), `count`, search query or category choice.
- **Output:** Matching contact details printed to console, or a "not found" message.
- **Steps:**
  1. Read search mode (`2` = By Name, `3` = By Category).
  2. If searching by name: read non-empty `query` string.
  3. Initialize `found = 0`.
  4. Loop `i` from `0` to `count - 1`:
     - Compare `contacts[i].name` against `query` using `containsIgnoreCase()`.
     - If matched, call `displaySingleContact(&contacts[i])` and increment `found`.
  5. If searching by category: select category `1–5` from `EMERGENCY_CATEGORIES`, loop `i` from `0` to `count - 1`, match `equalsIgnoreCase(contacts[i].category, selectedCategory)`, display and increment `found`.
  6. If `found == 0`, display no-match message; else display total `found` count.

---

## Algorithm 4: Emergency Category Selection
- **Title:** Guided Emergency Category Lookup (Module 2)
- **Input:** Category choice (`1–6`).
- **Output:** Immediate guidance, priority safety warning, matching contacts, and suggested campus location.
- **Steps:**
  1. Display emergency category menu (`1. Medical`, `2. Fire`, `3. Security`, `4. Electrical`, `5. Other`, `6. Back`).
  2. Read validated choice (`1–6`). If `6`, return to Main Menu.
  3. Map choice to canonical category index (`0–4`) using an `else-if` ladder.
  4. Display immediate safety guidance from `CATEGORY_GUIDANCE[catIndex]`.
  5. Use nested `if` statements to display critical life-safety or authority-contact warnings.
  6. Loop through `sys->contacts` and display all contacts matching the selected category.
  7. Call `suggestLocationForCategory()` to display matching campus assistance locations (or fallback General Assistance desk).

---

## Algorithm 5: Campus Location Searching
- **Title:** Campus Assistance Location Search by Name or Category
- **Input:** Array of `Location` structs (`locations`), `count`, search keyword or category choice.
- **Output:** Matching location name, building, floor, contact number, and text directions.
- **Steps:**
  1. Prompt user for search option (`2` = By Name/Building, `3` = By Category).
  2. For name search: read non-empty `query`; traverse `i = 0` to `count - 1` checking `containsIgnoreCase()` on both `locationName` and `buildingName`.
  3. For category search: read category choice (`1–5`); traverse `locations` checking `equalsIgnoreCase(locations[i].category, selectedCategory)`.
  4. Print each matched `Location` record using `displaySingleLocation()`.
  5. If zero matches, display helpful message (suggesting General Assistance for category search).

---

## Algorithm 6: Emergency Report Registration
- **Title:** Register and Persist New Emergency Report (Module 4)
- **Input:** Student name, roll number, department, category (`1–5`), location, description, and category-specific union details.
- **Output:** New `Report` stored in memory and appended to `data/reports.dat` with confirmation message.
- **Steps:**
  1. Display offline disclaimer banner.
  2. Prompt and validate non-empty `reporter.name`, valid `reporter.rollNumber` (`isValidRollNumber()`), and non-empty `reporter.department`.
  3. Prompt emergency category (`1–5`) and copy name from `EMERGENCY_CATEGORIES`.
  4. Prompt and validate non-empty `incidentLocation` and `incidentDescription`.
  5. Collect category-specific fields into `newReport.detail` (`union EmergencyDetail`) based on category choice.
  6. Assign `reportStatus = "Pending"` and current date/time via `getCurrentDateTimeString()`.
  7. Call `generateNextReportID()` to assign a unique `SR10xx` ID.
  8. Append to dynamic array (`realloc()` if needed) via `appendReportRecord()`.
  9. Persist immediately via `appendSingleReportToFile()` using `"ab"` binary append mode and display confirmation.

---

## Algorithm 7: Unique Report ID Generation
- **Title:** Persistent Sequential Report ID Generator
- **Input:** Loaded `reports` array and `count`.
- **Output:** Unique string ID in format `SR1001`, `SR1002`, `SR1003`, ...
- **Steps:**
  1. Initialize `maxNum = REPORT_ID_START - 1` (`1000`).
  2. Loop `i` from `0` to `count - 1`:
     - Check if `reports[i].reportID` starts with `"SR"` using `strncmp()`.
     - Parse numeric suffix with `atoi(&reports[i].reportID[2])`.
     - If `currentNum > maxNum`, update `maxNum = currentNum`.
  3. Compute `nextNum = maxNum + 1`, ensuring it exceeds `static int sessionHighest`.
  4. Update `sessionHighest = nextNum`.
  5. Format `numberPart` string, copy `"SR"` via `strcpy()`, and append `numberPart` via `strcat()`.

---

## Algorithm 8: Report Searching (Recursive)
- **Title:** Recursive Search for Report by ID
- **Input:** `reports` array, `count`, current `index` (starting at `0`), `targetID`.
- **Output:** Integer array index if found, or `-1` if not found.
- **Steps:**
  1. Base case 1: If `reports == NULL` or `targetID == NULL` or `index >= count`, return `-1`.
  2. Base case 2: If `equalsIgnoreCase(reports[index].reportID, targetID)` is true, return `index`.
  3. Recursive step: Return `searchReportRecursive(reports, count, index + 1, targetID)`.

---

## Algorithm 9: Report Status Updating
- **Title:** Pointer-Based and Random-Access File Report Status Update
- **Input:** Target `reportID`, new status choice (`1–4`: Pending, In Progress, Resolved, Closed).
- **Output:** Updated `Report` in memory and in `data/reports.dat`.
- **Steps:**
  1. Display all reports and read non-empty `targetID`.
  2. Locate `idx = searchReportRecursive(reports, count, 0, targetID)`. If `-1`, print error and stop.
  3. Display current report details and prompt new status (`1–4`).
  4. Call `updateReportStatusByPointer(&reports[idx], REPORT_STATUSES[choice - 1])` to update status via structure pointer.
  5. Call `updateReportRecordInFile(idx, &reports[idx])` opening `data/reports.dat` in `"r+b"` mode, seeking to `idx * sizeof(struct Report)`, and overwriting the exact record.
  6. Log the status change to `data/activity_log.txt` and print success confirmation.

---

## Algorithm 10: Administrator Login
- **Title:** Three-Attempt Offline Administrator Authentication
- **Input:** `username` and `password` entered by user.
- **Output:** Access granted to Administrator Panel or return to Main Menu after 3 failed attempts.
- **Steps:**
  1. Initialize `attempts = 0`, `maxAttempts = 3`, `authenticated = 0`.
  2. Ensure `data/admin.dat` exists (seeding sample demo account if missing).
  3. While `attempts < maxAttempts`:
     - Read non-empty `username` and `password`. If empty, increment `attempts` and `continue`.
     - Call `verifyAdminCredentials(username, password)` reading `struct AdminAccount` records from `data/admin.dat` (`"rb"`).
     - If matched, set `authenticated = 1` and `break`.
     - Otherwise print failure message and increment `attempts`.
  4. If `authenticated == 1`, log login and open `adminDashboardMenu(&sys)`.
  5. Otherwise log failed attempts, display lockout notice, and return to Main Menu.
