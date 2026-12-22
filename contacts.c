/*
 * ============================================================================
 * File        : contacts.c
 * Project     : SafeRoute - Campus Emergency Assistance and Reporting System
 * Module      : Module 1 - Emergency Contact Directory
 * Owner       : Team Member 2 - Contact and Location Management
 *
 * Description : Implements displaying, searching (by name and category),
 *               adding, and updating emergency contacts with duplicate ID
 *               prevention and phone number validation.
 *
 * C Concepts  : Pointer arithmetic, pointer-to-pointer (realloc), goto
 *               input-validation demo, strcmp/strlen/strcpy, loops & switch.
 * ============================================================================
 */

#include "saferoute.h"

/*
 * Appends a Contact record to a dynamically allocated array, resizing with
 * realloc() when capacity is reached.
 * UNIT IV: Pointer-to-pointer (**list) and realloc().
 */
int appendContactRecord(struct Contact **list, int *count, int *capacity,
                        const struct Contact *newContact)
{
    struct Contact *resized;
    int newCapacity;

    if (list == NULL || count == NULL || capacity == NULL || newContact == NULL) {
        return 0;
    }

    if (*list == NULL || *capacity == 0) {
        newCapacity = INITIAL_CAPACITY;
        *list = (struct Contact *)malloc((size_t)newCapacity * sizeof(struct Contact));
        if (*list == NULL) {
            printf("Memory allocation failed for contacts list.\n");
            return 0;
        }
        *capacity = newCapacity;
    } else if (*count >= *capacity) {
        newCapacity = (*capacity) * 2;
        resized = (struct Contact *)realloc(*list, (size_t)newCapacity * sizeof(struct Contact));
        if (resized == NULL) {
            printf("Memory reallocation failed while growing contacts list.\n");
            return 0;
        }
        *list = resized;
        *capacity = newCapacity;
    }

    (*list)[*count] = *newContact;
    (*count)++;
    return 1;
}

/*
 * Displays a single Contact record clearly.
 */
void displaySingleContact(const struct Contact *c)
{
    if (c == NULL) {
        return;
    }
    printf("  ID          : %d\n", c->contactID);
    printf("  Name        : %s\n", c->name);
    printf("  Designation : %s\n", c->designation);
    printf("  Category    : %s\n", c->category);
    printf("  Phone       : %s\n", c->phoneNumber);
    printf("---------------------------------------------\n");
}

/*
 * Displays all contacts using pointer arithmetic.
 * UNIT IV: Pointer initialization & pointer arithmetic (ptr++).
 */
void displayAllContacts(const struct Contact *contacts, int count)
{
    const struct Contact *ptr;
    const struct Contact *end;

    printf("\n=============================================\n");
    printf("       EMERGENCY CONTACT DIRECTORY\n");
    printf("  (Sample/Fictional Data - Verify Locally)\n");
    printf("=============================================\n");

    if (contacts == NULL || count <= 0) {
        printf("No emergency contacts available.\n");
        return;
    }

    ptr = contacts;
    end = contacts + count;

    while (ptr < end) {
        displaySingleContact(ptr);
        ptr++;
    }
    printf("Total Contacts: %d\n", count);
}

/*
 * Searches contacts by partial or full name (case-insensitive).
 * UNIT III: String searching.
 */
void searchContactsByName(const struct Contact *contacts, int count)
{
    char query[MAX_NAME_LEN];
    int i;
    int found = 0;

    printf("\nEnter name (or part of name) to search: ");
    if (!readLineSafe(query, MAX_NAME_LEN) || strlen(query) == 0) {
        printf("Error: Search query cannot be empty.\n");
        return;
    }

    printf("\n--- Contact Search Results for \"%s\" ---\n", query);
    for (i = 0; i < count; i++) {
        if (containsIgnoreCase(contacts[i].name, query)) {
            displaySingleContact(&contacts[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No contacts matched \"%s\".\n", query);
    } else {
        printf("Found %d matching contact(s).\n", found);
    }
    incrementOperationCounter();
}

/*
 * Searches contacts by emergency category using a menu or category name.
 */
void searchContactsByCategory(const struct Contact *contacts, int count)
{
    int choice;
    int i;
    int found = 0;
    const char *selectedCategory;

    printf("\nSelect Emergency Category:\n");
    for (i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %d. %s\n", i + 1, EMERGENCY_CATEGORIES[i]);
    }
    choice = readIntInRange("Enter category choice (1-5): ", 1, NUM_CATEGORIES);
    selectedCategory = EMERGENCY_CATEGORIES[choice - 1];

    printf("\n--- Contacts in Category: %s ---\n", selectedCategory);
    for (i = 0; i < count; i++) {
        if (equalsIgnoreCase(contacts[i].category, selectedCategory)) {
            displaySingleContact(&contacts[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No contacts found in category '%s'.\n", selectedCategory);
    } else {
        printf("Found %d contact(s) in '%s'.\n", found, selectedCategory);
    }
    incrementOperationCounter();
}

/*
 * Finds a contact index by ID. Returns -1 if not found.
 */
int findContactIndexByID(const struct Contact *contacts, int count, int contactID)
{
    int i;
    for (i = 0; i < count; i++) {
        if (contacts[i].contactID == contactID) {
            return i;
        }
    }
    return -1;
}

/*
 * Validates a phone number string.
 * Allows digits, spaces, '-' and '+'. Must contain 7 to 15 digits.
 */
int isValidPhoneNumber(const char *phone)
{
    int i;
    int len;
    int digitCount = 0;

    if (phone == NULL) {
        return 0;
    }

    len = (int)strlen(phone);
    if (len < 7 || len >= MAX_PHONE_LEN) {
        return 0;
    }

    for (i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)phone[i];
        if (isdigit(ch)) {
            digitCount++;
        } else if (ch != '-' && ch != ' ' && ch != '+') {
            return 0;
        }
    }

    if (digitCount < 7 || digitCount > 15) {
        return 0;
    }
    return 1;
}

/*
 * Prompts the user until a valid phone number is entered.
 * UNIT II: Demonstrates a small, clearly documented 'goto' validation loop.
 *          All other validation loops in SafeRoute use standard while/do-while.
 */
void promptValidatedPhone(char *phoneOut, int maxLength)
{
retry_phone:
    printf("Enter phone number (7-15 digits, '-' or '+' allowed): ");
    if (!readLineSafe(phoneOut, maxLength)) {
        strcpy(phoneOut, "000-000-0000");
        return;
    }
    if (!isValidPhoneNumber(phoneOut)) {
        printf("Invalid phone number. Please enter 7 to 15 digits (e.g., 000-101-1099).\n");
        goto retry_phone;
    }
}

/*
 * Interactive helper for selecting one of the 5 standard categories.
 */
static void selectCategoryString(char *categoryOut)
{
    int i;
    int choice;

    printf("Select Category:\n");
    for (i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %d. %s\n", i + 1, EMERGENCY_CATEGORIES[i]);
    }
    choice = readIntInRange("Enter category (1-5): ", 1, NUM_CATEGORIES);
    strcpy(categoryOut, EMERGENCY_CATEGORIES[choice - 1]);
}

/*
 * Administrator function: adds a new contact and persists to contacts.dat.
 * Prevents duplicate contact IDs and validates all fields.
 */
void addContactInteractive(struct SafeRouteSystem *sys)
{
    struct Contact c;
    int newID;

    if (sys == NULL) {
        return;
    }

    memset(&c, 0, sizeof(struct Contact));
    printf("\n--- Add New Emergency Contact ---\n");

    newID = readIntInRange("Enter Contact ID (100 - 9999): ", 100, 9999);
    if (findContactIndexByID(sys->contacts, sys->contactCount, newID) != -1) {
        printf("Error: Contact ID %d already exists. Duplicate IDs are not allowed.\n", newID);
        return;
    }
    c.contactID = newID;

    do {
        printf("Enter Contact Name: ");
        if (!readLineSafe(c.name, MAX_NAME_LEN)) {
            printf("Input aborted.\n");
            return;
        }
        if (strlen(c.name) == 0) {
            printf("Error: Name cannot be empty.\n");
        }
    } while (strlen(c.name) == 0);

    do {
        printf("Enter Designation: ");
        if (!readLineSafe(c.designation, MAX_DESIGNATION_LEN)) {
            printf("Input aborted.\n");
            return;
        }
        if (strlen(c.designation) == 0) {
            printf("Error: Designation cannot be empty.\n");
        }
    } while (strlen(c.designation) == 0);

    selectCategoryString(c.category);
    promptValidatedPhone(c.phoneNumber, MAX_PHONE_LEN);

    if (!appendContactRecord(&sys->contacts, &sys->contactCount, &sys->contactCapacity, &c)) {
        printf("Error: Failed to add contact to memory.\n");
        return;
    }

    if (saveContactsToFile(sys->contacts, sys->contactCount)) {
        printf("Success: Contact ID %d added and saved.\n", c.contactID);
        logSystemActivity("Added a new emergency contact.");
    } else {
        printf("Warning: Contact added in memory, but file save failed.\n");
    }
    incrementOperationCounter();
}

/*
 * Administrator function: updates an existing contact by ID.
 */
void updateContactInteractive(struct SafeRouteSystem *sys)
{
    int id;
    int idx;
    int choice;
    struct Contact *target;

    if (sys == NULL || sys->contactCount == 0) {
        printf("\nNo contacts available to update.\n");
        return;
    }

    displayAllContacts(sys->contacts, sys->contactCount);
    id = readIntInRange("Enter Contact ID to update: ", 100, 9999);
    idx = findContactIndexByID(sys->contacts, sys->contactCount, id);

    if (idx == -1) {
        printf("Error: Contact ID %d not found.\n", id);
        return;
    }

    target = &sys->contacts[idx];
    printf("\nUpdating Contact:\n");
    displaySingleContact(target);

    printf("What would you like to update?\n");
    printf("  1. Name\n");
    printf("  2. Designation\n");
    printf("  3. Category\n");
    printf("  4. Phone Number\n");
    printf("  5. Update All Fields\n");
    printf("  6. Cancel\n");
    choice = readIntInRange("Enter choice (1-6): ", 1, 6);

    if (choice == 6) {
        printf("Update cancelled.\n");
        return;
    }

    if (choice == 1 || choice == 5) {
        do {
            printf("Enter new Name: ");
            if (!readLineSafe(target->name, MAX_NAME_LEN) || strlen(target->name) == 0) {
                printf("Error: Name cannot be empty.\n");
            }
        } while (strlen(target->name) == 0);
    }

    if (choice == 2 || choice == 5) {
        do {
            printf("Enter new Designation: ");
            if (!readLineSafe(target->designation, MAX_DESIGNATION_LEN) ||
                strlen(target->designation) == 0) {
                printf("Error: Designation cannot be empty.\n");
            }
        } while (strlen(target->designation) == 0);
    }

    if (choice == 3 || choice == 5) {
        selectCategoryString(target->category);
    }

    if (choice == 4 || choice == 5) {
        promptValidatedPhone(target->phoneNumber, MAX_PHONE_LEN);
    }

    if (saveContactsToFile(sys->contacts, sys->contactCount)) {
        printf("Success: Contact ID %d updated and saved.\n", target->contactID);
        logSystemActivity("Updated an emergency contact.");
    } else {
        printf("Warning: Contact updated in memory, but file save failed.\n");
    }
    incrementOperationCounter();
}

/*
 * Sub-menu for Module 1: Emergency Contact Directory (Student/User view).
 */
void contactDirectoryMenu(const struct SafeRouteSystem *sys)
{
    int choice;

    if (sys == NULL) {
        return;
    }

    do {
        printf("\n=============================================\n");
        printf("     MODULE 1: EMERGENCY CONTACT DIRECTORY\n");
        printf("=============================================\n");
        printf("  1. Display All Contacts\n");
        printf("  2. Search Contacts by Name\n");
        printf("  3. Search Contacts by Emergency Category\n");
        printf("  4. Return to Main Menu\n");
        choice = readIntInRange("Enter your choice (1-4): ", 1, 4);

        switch (choice) {
            case 1:
                displayAllContacts(sys->contacts, sys->contactCount);
                incrementOperationCounter();
                pauseForUser();
                break;
            case 2:
                searchContactsByName(sys->contacts, sys->contactCount);
                pauseForUser();
                break;
            case 3:
                searchContactsByCategory(sys->contacts, sys->contactCount);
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
