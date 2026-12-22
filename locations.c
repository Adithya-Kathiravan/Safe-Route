/*
 * ============================================================================
 * File        : locations.c
 * Project     : SafeRoute - Campus Emergency Assistance and Reporting System
 * Module      : Module 3 - Campus Assistance Directory
 * Owner       : Team Member 2 - Contact and Location Management
 *
 * Description : Implements viewing, searching (by name and category), adding,
 *               and updating configurable campus assistance locations along
 *               with building, floor, contact number, and text directions.
 * ============================================================================
 */

#include "saferoute.h"

/*
 * Appends a Location record to a dynamically allocated array using realloc().
 */
int appendLocationRecord(struct Location **list, int *count, int *capacity,
                         const struct Location *newLocation)
{
    struct Location *resized;
    int newCapacity;

    if (list == NULL || count == NULL || capacity == NULL || newLocation == NULL) {
        return 0;
    }

    if (*list == NULL || *capacity == 0) {
        newCapacity = INITIAL_CAPACITY;
        *list = (struct Location *)calloc((size_t)newCapacity, sizeof(struct Location));
        if (*list == NULL) {
            printf("Memory allocation failed for locations list.\n");
            return 0;
        }
        *capacity = newCapacity;
    } else if (*count >= *capacity) {
        newCapacity = (*capacity) * 2;
        resized = (struct Location *)realloc(*list, (size_t)newCapacity * sizeof(struct Location));
        if (resized == NULL) {
            printf("Memory reallocation failed while growing locations list.\n");
            return 0;
        }
        *list = resized;
        *capacity = newCapacity;
    }

    (*list)[*count] = *newLocation;
    (*count)++;
    return 1;
}

/*
 * Displays details for a single Campus Assistance Location.
 */
void displaySingleLocation(const struct Location *loc)
{
    if (loc == NULL) {
        return;
    }
    printf("  Location ID : %d\n", loc->locationID);
    printf("  Name        : %s\n", loc->locationName);
    printf("  Building    : %s\n", loc->buildingName);
    printf("  Floor       : %s\n", loc->floor);
    printf("  Category    : %s\n", loc->category);
    printf("  Contact No. : %s\n", loc->contactNumber);
    printf("  Directions  : %s\n", loc->directions);
    printf("---------------------------------------------\n");
}

/*
 * Displays all registered campus assistance locations.
 */
void displayAllLocations(const struct Location *locations, int count)
{
    int i;

    printf("\n=============================================\n");
    printf("       CAMPUS ASSISTANCE LOCATIONS\n");
    printf("  (Sample Data - Replace with Campus Details)\n");
    printf("=============================================\n");

    if (locations == NULL || count <= 0) {
        printf("No campus assistance locations configured.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        displaySingleLocation(&locations[i]);
    }
    printf("Total Locations: %d\n", count);
}

/*
 * Searches locations by name (case-insensitive substring match).
 */
void searchLocationsByName(const struct Location *locations, int count)
{
    char query[MAX_LOC_NAME_LEN];
    int i;
    int found = 0;

    printf("\nEnter location name (or keyword) to search: ");
    if (!readLineSafe(query, MAX_LOC_NAME_LEN) || strlen(query) == 0) {
        printf("Error: Search query cannot be empty.\n");
        return;
    }

    printf("\n--- Location Search Results for \"%s\" ---\n", query);
    for (i = 0; i < count; i++) {
        if (containsIgnoreCase(locations[i].locationName, query) ||
            containsIgnoreCase(locations[i].buildingName, query)) {
            displaySingleLocation(&locations[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No campus locations matched \"%s\".\n", query);
    } else {
        printf("Found %d matching location(s).\n", found);
    }
    incrementOperationCounter();
}

/*
 * Searches locations by emergency category.
 */
void searchLocationsByCategory(const struct Location *locations, int count)
{
    int i;
    int choice;
    int found = 0;
    const char *selectedCategory;

    printf("\nSelect Category to Search Locations:\n");
    for (i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %d. %s\n", i + 1, EMERGENCY_CATEGORIES[i]);
    }
    choice = readIntInRange("Enter category choice (1-5): ", 1, NUM_CATEGORIES);
    selectedCategory = EMERGENCY_CATEGORIES[choice - 1];

    printf("\n--- Locations for Category: %s ---\n", selectedCategory);
    for (i = 0; i < count; i++) {
        if (equalsIgnoreCase(locations[i].category, selectedCategory)) {
            displaySingleLocation(&locations[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No dedicated location listed for '%s'.\n", selectedCategory);
        printf("Tip: Check 'General Assistance' (Main Reception / Admin Office).\n");
    } else {
        printf("Found %d location(s).\n", found);
    }
    incrementOperationCounter();
}

/*
 * Finds a location index by ID. Returns -1 if not found.
 */
int findLocationIndexByID(const struct Location *locations, int count, int locationID)
{
    int i;
    for (i = 0; i < count; i++) {
        if (locations[i].locationID == locationID) {
            return i;
        }
    }
    return -1;
}

/*
 * Suggests the best matching campus assistance location for a category.
 * Used by Module 2 (Emergency Category Selection).
 */
void suggestLocationForCategory(const struct Location *locations, int count,
                                const char *category)
{
    int i;
    int found = 0;

    if (locations == NULL || count <= 0 || category == NULL) {
        printf("No campus locations available.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        if (equalsIgnoreCase(locations[i].category, category)) {
            displaySingleLocation(&locations[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No exact location mapped for '%s'. Fallback assistance desk:\n", category);
        for (i = 0; i < count; i++) {
            if (equalsIgnoreCase(locations[i].category, "General Assistance")) {
                displaySingleLocation(&locations[i]);
                break;
            }
        }
    }
}

/*
 * Helper: reads a non-empty string for location fields.
 */
static void promptNonEmptyField(const char *label, char *dest, int maxLen)
{
    do {
        printf("%s", label);
        if (!readLineSafe(dest, maxLen)) {
            dest[0] = '\0';
            return;
        }
        if (strlen(dest) == 0) {
            printf("Error: This field cannot be empty.\n");
        }
    } while (strlen(dest) == 0);
}

/*
 * Administrator function: adds a new campus assistance location.
 */
void addLocationInteractive(struct SafeRouteSystem *sys)
{
    struct Location loc;
    int newID;
    int i;
    int catChoice;

    if (sys == NULL) {
        return;
    }

    memset(&loc, 0, sizeof(struct Location));
    printf("\n--- Add New Campus Assistance Location ---\n");

    newID = readIntInRange("Enter Location ID (200 - 9999): ", 200, 9999);
    if (findLocationIndexByID(sys->locations, sys->locationCount, newID) != -1) {
        printf("Error: Location ID %d already exists.\n", newID);
        return;
    }
    loc.locationID = newID;

    promptNonEmptyField("Enter Location Name: ", loc.locationName, MAX_LOC_NAME_LEN);
    promptNonEmptyField("Enter Building Name: ", loc.buildingName, MAX_BUILDING_LEN);
    promptNonEmptyField("Enter Floor (e.g., Ground Floor): ", loc.floor, MAX_FLOOR_LEN);

    printf("Select Category:\n");
    for (i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %d. %s\n", i + 1, EMERGENCY_CATEGORIES[i]);
    }
    catChoice = readIntInRange("Enter category (1-5): ", 1, NUM_CATEGORIES);
    strcpy(loc.category, EMERGENCY_CATEGORIES[catChoice - 1]);

    promptNonEmptyField("Enter Text-Based Directions: ", loc.directions, MAX_DIRECTIONS_LEN);
    promptValidatedPhone(loc.contactNumber, MAX_PHONE_LEN);

    if (!appendLocationRecord(&sys->locations, &sys->locationCount,
                              &sys->locationCapacity, &loc)) {
        printf("Error: Failed to add location in memory.\n");
        return;
    }

    if (saveLocationsToFile(sys->locations, sys->locationCount)) {
        printf("Success: Location ID %d added and saved.\n", loc.locationID);
        logSystemActivity("Added a new campus assistance location.");
    } else {
        printf("Warning: Location added in memory, but file save failed.\n");
    }
    incrementOperationCounter();
}

/*
 * Administrator function: updates an existing campus assistance location.
 */
void updateLocationInteractive(struct SafeRouteSystem *sys)
{
    int id;
    int idx;
    int choice;
    int catChoice;
    int i;
    struct Location *target;

    if (sys == NULL || sys->locationCount == 0) {
        printf("\nNo locations available to update.\n");
        return;
    }

    displayAllLocations(sys->locations, sys->locationCount);
    id = readIntInRange("Enter Location ID to update: ", 200, 9999);
    idx = findLocationIndexByID(sys->locations, sys->locationCount, id);

    if (idx == -1) {
        printf("Error: Location ID %d not found.\n", id);
        return;
    }

    target = &sys->locations[idx];
    printf("\nUpdating Location:\n");
    displaySingleLocation(target);

    printf("Select field to update:\n");
    printf("  1. Location Name\n");
    printf("  2. Building & Floor\n");
    printf("  3. Category\n");
    printf("  4. Directions\n");
    printf("  5. Contact Number\n");
    printf("  6. Update All Fields\n");
    printf("  7. Cancel\n");
    choice = readIntInRange("Enter choice (1-7): ", 1, 7);

    if (choice == 7) {
        printf("Update cancelled.\n");
        return;
    }

    if (choice == 1 || choice == 6) {
        promptNonEmptyField("Enter new Location Name: ", target->locationName, MAX_LOC_NAME_LEN);
    }
    if (choice == 2 || choice == 6) {
        promptNonEmptyField("Enter new Building Name: ", target->buildingName, MAX_BUILDING_LEN);
        promptNonEmptyField("Enter new Floor: ", target->floor, MAX_FLOOR_LEN);
    }
    if (choice == 3 || choice == 6) {
        printf("Select Category:\n");
        for (i = 0; i < NUM_CATEGORIES; i++) {
            printf("  %d. %s\n", i + 1, EMERGENCY_CATEGORIES[i]);
        }
        catChoice = readIntInRange("Enter category (1-5): ", 1, NUM_CATEGORIES);
        strcpy(target->category, EMERGENCY_CATEGORIES[catChoice - 1]);
    }
    if (choice == 4 || choice == 6) {
        promptNonEmptyField("Enter new Directions: ", target->directions, MAX_DIRECTIONS_LEN);
    }
    if (choice == 5 || choice == 6) {
        promptValidatedPhone(target->contactNumber, MAX_PHONE_LEN);
    }

    if (saveLocationsToFile(sys->locations, sys->locationCount)) {
        printf("Success: Location ID %d updated and saved.\n", target->locationID);
        logSystemActivity("Updated a campus assistance location.");
    } else {
        printf("Warning: Location updated in memory, but file save failed.\n");
    }
    incrementOperationCounter();
}

/*
 * Sub-menu for Module 3: Campus Assistance Directory.
 */
void locationDirectoryMenu(const struct SafeRouteSystem *sys)
{
    int choice;

    if (sys == NULL) {
        return;
    }

    do {
        printf("\n=============================================\n");
        printf("    MODULE 3: CAMPUS ASSISTANCE LOCATIONS\n");
        printf("=============================================\n");
        printf("  1. Display All Locations\n");
        printf("  2. Search Locations by Name\n");
        printf("  3. Search Locations by Category\n");
        printf("  4. Return to Main Menu\n");
        choice = readIntInRange("Enter your choice (1-4): ", 1, 4);

        switch (choice) {
            case 1:
                displayAllLocations(sys->locations, sys->locationCount);
                incrementOperationCounter();
                pauseForUser();
                break;
            case 2:
                searchLocationsByName(sys->locations, sys->locationCount);
                pauseForUser();
                break;
            case 3:
                searchLocationsByCategory(sys->locations, sys->locationCount);
                pauseForUser();
                break;
            case 4:
                break;
        }
        if (feof(stdin)) {
            break;
        }
    } while (choice != 4);
}
