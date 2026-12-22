# SafeRoute – Flowcharts

This document contains Mermaid flowcharts for all ten core workflows of SafeRoute, matching the implemented C functions.

---

## 1. Main Application Workflow (`main.c`)
```mermaid
flowchart TD
    A(["Start main(argc, argv)"]) --> B{"CLI flag provided?"}
    B -- "--help / -h" --> C["Print Usage Help"] --> Z(["Exit 0"])
    B -- "Unknown Flag" --> D["Print Error & Usage"] --> Z1(["Exit 1"])
    B -- "None / --admin / --summary" --> E["initializeSystemData(&sys)"]
    E --> F{"Init Success?"}
    F -- "No" --> G["freeSystemMemory(&sys)"] --> Z1
    F -- "Yes" --> H{"--summary mode?"}
    H -- "Yes" --> I["displayReportStatistics & exportReportSummaryText"] --> J["freeSystemMemory(&sys)"] --> Z
    H -- "No" --> K["displayWelcomeBanner()"]
    K --> L{"--admin mode?"}
    L -- "Yes" --> M["adminLoginAndPanel(&sys)"] --> N["Display Main Menu (1-7)"]
    L -- "No" --> N
    N --> O["readIntInRange(1, 7)"]
    O --> P{"Choice == 7?"}
    P -- "No" --> Q["Execute Selected Module"] --> N
    P -- "Yes" --> R["Log Closure & freeSystemMemory(&sys)"] --> Z
```

## 2. Main Menu Navigation (`readIntInRange`)
```mermaid
flowchart TD
    A(["Start readIntInRange(minVal, maxVal)"]) --> B["Display Prompt"]
    B --> C["readLineSafe(line, 64)"]
    C --> D{"Empty line?"}
    D -- "Yes" --> E["Print Empty Input Error"] --> B
    D -- "No" --> F["Parse with strtol(line, &endPtr, 10)"]
    F --> G{"Trailing non-digits?"}
    G -- "Yes" --> H["Print Invalid Number Error"] --> B
    G -- "No" --> I{"In [minVal, maxVal]?"}
    I -- "No" --> J["Print Out of Range Error"] --> B
    I -- "Yes" --> K(["Return Valid Integer"])
```

## 3. Emergency Contact Searching (`contacts.c`)
```mermaid
flowchart TD
    A(["Start Contact Search"]) --> B{"Search Type?"}
    B -- "By Name" --> C["Read non-empty query"]
    C --> D["Loop i = 0 to contactCount - 1"]
    D --> E{"containsIgnoreCase(name, query)?"}
    E -- "Yes" --> F["displaySingleContact & found++"] --> G{"More contacts?"}
    E -- "No" --> G
    G -- "Yes" --> D
    G -- "No" --> K{"found == 0?"}
    B -- "By Category" --> H["Select Category (1-5)"]
    H --> I["Loop i = 0 to contactCount - 1"]
    I --> J{"equalsIgnoreCase(category, selected)?"}
    J -- "Yes" --> F2["displaySingleContact & found++"] --> L{"More contacts?"}
    J -- "No" --> L
    L -- "Yes" --> I
    L -- "No" --> K
    K -- "Yes" --> M["Print No Matches Found"] --> N(["Return"])
    K -- "No" --> O["Print Found Count"] --> N
```

## 4. Emergency Category Selection (`main.c`)
```mermaid
flowchart TD
    A(["Start Module 2"]) --> B["Show Emergency Categories (1-6)"]
    B --> C["Read choice (1-6)"]
    C --> D{"choice == 6?"}
    D -- "Yes" --> Z(["Return to Main Menu"])
    D -- "No" --> E["Map choice via else-if ladder to catIndex (0-4)"]
    E --> F["Display CATEGORY_GUIDANCE[catIndex]"]
    F --> G{"Critical Medical/Fire?"}
    G -- "Yes" --> H["Show Life-Safety Emergency Warning"]
    G -- "No" --> I["Show Authority Contact Notice"]
    H --> J["Loop & Display Matching Contacts"]
    I --> J
    J --> K["suggestLocationForCategory()"]
    K --> L["pauseForUser()"] --> Z
```

## 5. Campus Location Searching (`locations.c`)
```mermaid
flowchart TD
    A(["Start Location Search"]) --> B{"Search Mode?"}
    B -- "Name/Building" --> C["Read non-empty query"]
    C --> D["Loop i = 0 to locationCount - 1"]
    D --> E{"Match locationName or buildingName?"}
    E -- "Yes" --> F["displaySingleLocation & found++"] --> G{"Next record?"}
    E -- "No" --> G
    G -- "Yes" --> D
    G -- "No" --> K{"found == 0?"}
    B -- "Category" --> H["Select Category (1-5)"]
    H --> I["Loop & Match loc.category"]
    I --> K
    K -- "Yes" --> L["Print Not Found / General Assistance Tip"] --> M(["Return"])
    K -- "No" --> N["Print Match Count"] --> M
```

## 6. Emergency Report Registration (`reports.c`)
```mermaid
flowchart TD
    A(["Start Module 4"]) --> B["Display Safety Disclaimer"]
    B --> C["Read & Validate Student Name, Roll No, Dept"]
    C --> D["Select Emergency Category (1-5)"]
    D --> E["Read & Validate Location and Description"]
    E --> F["collectCategoryUnionDetails(&newReport)"]
    F --> G["Set status = Pending & getCurrentDateTimeString()"]
    G --> H["generateNextReportID() -> SR10xx"]
    H --> I["appendReportRecord() with realloc if full"]
    I --> J["appendSingleReportToFile() in ab mode"]
    J --> K["Print Confirmation with Report ID"] --> L(["Return"])
```

## 7. Unique Report ID Generation (`reports.c`)
```mermaid
flowchart TD
    A(["Start generateNextReportID"]) --> B["maxNum = 1000"]
    B --> C["Loop i = 0 to count - 1"]
    C --> D{"Starts with SR?"}
    D -- "Yes" --> E["Parse suffix num = atoi(&reportID[2])"]
    E --> F{"num > maxNum?"}
    F -- "Yes" --> G["maxNum = num"] --> H{"More reports?"}
    F -- "No" --> H
    D -- "No" --> H
    H -- "Yes" --> C
    H -- "No" --> I["nextNum = max(maxNum + 1, sessionHighest + 1)"]
    I --> J["Update static sessionHighest = nextNum"]
    J --> K["strcpy(outID, SR) & strcat(outID, numberPart)"] --> L(["Return"])
```

## 8. Report Searching - Recursive (`reports.c`)
```mermaid
flowchart TD
    A(["searchReportRecursive(reports, count, index, targetID)"]) --> B{"reports == NULL or index >= count?"}
    B -- "Yes" --> C(["Return -1 (Not Found)"])
    B -- "No" --> D{"equalsIgnoreCase(reports[index].reportID, targetID)?"}
    D -- "Yes" --> E(["Return index"])
    D -- "No" --> F["Call searchReportRecursive(reports, count, index + 1, targetID)"] --> G(["Return Result"])
```

## 9. Report Status Updating (`reports.c` & `file_manager.c`)
```mermaid
flowchart TD
    A(["Start updateReportStatusInteractive"]) --> B["Display All Reports & Read targetID"]
    B --> C["idx = searchReportRecursive(reports, count, 0, targetID)"]
    C --> D{"idx == -1?"}
    D -- "Yes" --> E["Print Report Not Found"] --> Z(["Return"])
    D -- "No" --> F["Select New Status (1-4)"]
    F --> G["updateReportStatusByPointer(&reports[idx], status)"]
    G --> H["updateReportRecordInFile(idx, &reports[idx])"]
    H --> I["Open data/reports.dat in r+b mode"]
    I --> J["fseek to idx * sizeof(Report) & fwrite 1 record"]
    J --> K["logSystemActivity & Print Success"] --> Z
```

## 10. Administrator Login (`admin.c`)
```mermaid
flowchart TD
    A(["Start adminLoginAndPanel"]) --> B["attempts = 0, maxAttempts = 3"]
    B --> C{"attempts < 3?"}
    C -- "No" --> D["Log Lockout & Return to Main Menu"] --> Z(["Return"])
    C -- "Yes" --> E["Read Username & Password"]
    E --> F{"Empty field?"}
    F -- "Yes" --> G["Print Empty Error & attempts++"] --> C
    F -- "No" --> H["verifyAdminCredentials(username, password)"]
    H --> I{"Match found in admin.dat?"}
    I -- "Yes" --> J["Log Success & Open adminDashboardMenu(&sys)"] --> Z
    I -- "No" --> K["Print Invalid Credentials & attempts++"] --> C
```
