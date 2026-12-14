
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_RECORDS 50
#define NAME_LEN 60
#define WORD_LEN 40
#define INPUT_LEN 128


struct SpellingRecord {
    char contestant[NAME_LEN];
    char wordGiven[WORD_LEN];
    char wordSpelled[WORD_LEN];
    int correct;
};


void readText(const char *prompt, char text[], int size)
{
    int ch;
    size_t length;

    while (1) {
        printf("%s", prompt);

        if (fgets(text, size, stdin) == NULL) {
            text[0] = '\0';
            return;
        }

        length = strlen(text);

        if (length > 0 && text[length - 1] == '\n') {
            text[length - 1] = '\0';
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) {
             
            }

            printf("Input is too long. Try again.\n");
            continue;
        }

        if (strlen(text) == 0) {
            printf("Input cannot be empty.\n");
            continue;
        }

        return;
    }
}


int readInteger(const char *prompt, int min, int max)
{
    char input[INPUT_LEN];
    char *end;
    long value;

    while (1) {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return min;
        }

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end == input || *end != '\0' ||
            value < min || value > max) {

            printf("Invalid input! Enter a number from %d to %d.\n",
                   min, max);
        } else {
            return (int)value;
        }
    }
}


void properCase(char text[])
{
    int i;
    int newWord = 1;

    for (i = 0; text[i] != '\0'; i++) {

        if (isspace((unsigned char)text[i])) {
            newWord = 1;
        }
        else if (newWord) {
            text[i] = (char)toupper((unsigned char)text[i]);
            newWord = 0;
        }
        else {
            text[i] = (char)tolower((unsigned char)text[i]);
        }
    }
}


void makeUppercase(char text[])
{
    int i;

    for (i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}


int checkSpelling(const char given[], const char spelled[])
{
    return strcmp(given, spelled) == 0;
}

/* Recalculates the result using a pointer to a structure. */
void refreshResult(struct SpellingRecord *record)
{
    record->correct = checkSpelling(
        record->wordGiven,
        record->wordSpelled);
}

/* Displays all spelling records in aligned columns. */
void displayRecords(const struct SpellingRecord records[], int count)
{
    int i;

    if (count == 0) {
        printf("\nNo records available.\n");
        return;
    }

    printf("\n%-5s %-22s %-18s %-18s %-12s\n",
           "NO.", "CONTESTANT", "WORD GIVEN",
           "WORD SPELLED", "RESULT");

    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {

        printf("%-5d %-22.22s %-18.18s %-18.18s %-12s\n",
               i + 1,
               records[i].contestant,
               records[i].wordGiven,
               records[i].wordSpelled,
               records[i].correct ? "CORRECT" : "INCORRECT");
    }
}

/* Adds a new spelling record and updates n using a pointer. */
void addRecord(struct SpellingRecord records[], int *n)
{
    if (*n >= MAX_RECORDS) {
        printf("\nRecord list is full!\n");
        return;
    }

    printf("\n========== ADD CONTESTANT ==========\n");

    readText("Enter contestant name: ",
             records[*n].contestant, NAME_LEN);

    properCase(records[*n].contestant);

    readText("Enter word given: ",
             records[*n].wordGiven, WORD_LEN);

    makeUppercase(records[*n].wordGiven);

    readText("Enter word spelled: ",
             records[*n].wordSpelled, WORD_LEN);

    makeUppercase(records[*n].wordSpelled);

    refreshResult(&records[*n]);

    (*n)++;

    printf("\nRecord successfully added!\n");

    printf("Result: %s\n",
           records[*n - 1].correct ? "CORRECT" : "INCORRECT");
}

/* Updates one record using a structure pointer and the -> operator. */
void updateRecord(struct SpellingRecord *record)
{
    int field;

    printf("\n1. Update contestant name");
    printf("\n2. Update word given");
    printf("\n3. Update word spelled\n");

    field = readInteger("Choose field: ", 1, 3);

    if (field == 1) {

        readText("Enter new contestant name: ",
                 record->contestant, NAME_LEN);

        properCase(record->contestant);
    }
    else if (field == 2) {

        readText("Enter new word given: ",
                 record->wordGiven, WORD_LEN);

        makeUppercase(record->wordGiven);
    }
    else {

        readText("Enter new word spelled: ",
                 record->wordSpelled, WORD_LEN);

        makeUppercase(record->wordSpelled);
    }

    refreshResult(record);

    printf("\nRecord updated successfully!\n");

    printf("Result: %s\n",
           record->correct ? "CORRECT" : "INCORRECT");
}

/* Selects a record and passes its address to updateRecord. */
void chooseRecordToUpdate(struct SpellingRecord records[], int count)
{
    int position;

    if (count == 0) {
        printf("\nNo records to update.\n");
        return;
    }

    displayRecords(records, count);

    position = readInteger(
        "\nEnter record number to update: ", 1, count) - 1;

    updateRecord(&records[position]);
}

/* Deletes a record and shifts the remaining structures. */
void deleteRecord(struct SpellingRecord records[], int *n)
{
    int position;
    int i;

    if (*n == 0) {
        printf("\nNo records to delete.\n");
        return;
    }

    displayRecords(records, *n);

    position = readInteger(
        "\nEnter record number to delete: ", 1, *n) - 1;

    for (i = position; i < *n - 1; i++) {
        records[i] = records[i + 1];
    }

    (*n)--;

    printf("\nRecord deleted successfully!\n");
}

/* Searches contestant names or given words using partial matching. */
void searchRecords(const struct SpellingRecord records[], int count)
{
    char keyword[WORD_LEN];
    char searchText[NAME_LEN];

    int field;
    int i;
    int j;
    int found = 0;

    if (count == 0) {
        printf("\nNo records to search.\n");
        return;
    }

    printf("\n1. Search contestant name");
    printf("\n2. Search word given\n");

    field = readInteger("Choose search option: ", 1, 2);

    readText("Enter search keyword: ", keyword, WORD_LEN);

    for (j = 0; keyword[j] != '\0'; j++) {
        keyword[j] = (char)tolower((unsigned char)keyword[j]);
    }

    printf("\n========== SEARCH RESULTS ==========\n");

    for (i = 0; i < count; i++) {

        if (field == 1) {
            strcpy(searchText, records[i].contestant);
        }
        else {
            strcpy(searchText, records[i].wordGiven);
        }

        for (j = 0; searchText[j] != '\0'; j++) {
            searchText[j] = (char)tolower(
                (unsigned char)searchText[j]);
        }

        if (strstr(searchText, keyword) != NULL) {

            printf("\nContestant: %s", records[i].contestant);
            printf("\nWord Given: %s", records[i].wordGiven);
            printf("\nWord Spelled: %s", records[i].wordSpelled);

            printf("\nResult: %s\n",
                   records[i].correct ? "CORRECT" : "INCORRECT");

            found = 1;
        }
    }

    if (!found) {
        printf("\nNo matching records found.\n");
    }
}

/* Sorts complete structures alphabetically by contestant or given word. */
void sortTextRecords(struct SpellingRecord records[], int count)
{
    int field;
    int i;
    int j;

    if (count < 2) {
        printf("\nAt least two records are needed to sort.\n");
        return;
    }

    printf("\n1. Sort by contestant name (A-Z)");
    printf("\n2. Sort by word given (A-Z)\n");

    field = readInteger("Choose sorting option: ", 1, 2);

    for (i = 0; i < count - 1; i++) {

        for (j = 0; j < count - 1 - i; j++) {

            const char *left;
            const char *right;

            if (field == 1) {
                left = records[j].contestant;
                right = records[j + 1].contestant;
            }
            else {
                left = records[j].wordGiven;
                right = records[j + 1].wordGiven;
            }

            if (strcmp(left, right) > 0) {

                struct SpellingRecord temp = records[j];

                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }

    printf("\nRecords sorted successfully!\n");
}

/* Sorts structures by numeric correctness: incorrect to correct. */
void sortByCorrect(struct SpellingRecord records[], int count)
{
    int i;
    int j;

    for (i = 0; i < count - 1; i++) {

        for (j = 0; j < count - 1 - i; j++) {

            if (records[j].correct > records[j + 1].correct) {

                struct SpellingRecord temp = records[j];

                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }

    printf("\nSorted by correctness: INCORRECT to CORRECT.\n");
}

/* Counts correct words and displays the contestant leaderboard. */
void displayLeaderboard(const struct SpellingRecord records[], int count)
{
    char names[MAX_RECORDS][NAME_LEN];
    int scores[MAX_RECORDS] = {0};

    int contestantCount = 0;
    int i;
    int j;

    for (i = 0; i < count; i++) {

        for (j = 0; j < contestantCount; j++) {

            if (strcmp(names[j], records[i].contestant) == 0) {
                break;
            }
        }

        if (j == contestantCount) {

            strcpy(names[contestantCount],
                   records[i].contestant);

            scores[contestantCount] = 0;
            contestantCount++;
        }

        if (records[i].correct) {
            scores[j]++;
        }
    }

    /* Sort contestants from highest score to lowest. */
    for (i = 0; i < contestantCount - 1; i++) {

        for (j = 0; j < contestantCount - 1 - i; j++) {

            if (scores[j] < scores[j + 1]) {

                int tempScore = scores[j];
                char tempName[NAME_LEN];

                scores[j] = scores[j + 1];
                scores[j + 1] = tempScore;

                strcpy(tempName, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], tempName);
            }
        }
    }

    printf("\n========== SPELLING BEE LEADERBOARD ==========\n");

    printf("%-8s %-28s %-15s\n",
           "RANK", "CONTESTANT", "CORRECT WORDS");

    printf("--------------------------------------------------\n");

    for (i = 0; i < contestantCount; i++) {

        printf("%-8d %-28s %-15d\n",
               i + 1, names[i], scores[i]);
    }

    if (contestantCount == 0) {
        printf("No contestants available.\n");
    }
}

/* Displays the main menu options. */
void showMenu(void)
{
    printf("\n");
    printf("============================================\n");
    printf("       SPELLING BEE MANAGEMENT SYSTEM       \n");
    printf("              PHASE 2 - STRUCT              \n");
    printf("============================================\n");

    printf("[1] Add Spelling Record\n");
    printf("[2] Display All Records\n");
    printf("[3] Update Record\n");
    printf("[4] Delete Record\n");
    printf("[5] Search Record\n");
    printf("[6] Sort Records A-Z\n");
    printf("[7] Sort by Correctness\n");
    printf("[8] Display Leaderboard\n");
    printf("[9] Exit\n");

    printf("============================================\n");
}

/* Main function: initializes sample records and runs the menu. */
int main(void)
{
    struct SpellingRecord records[MAX_RECORDS] = {

        {"Ana Santos", "BEAUTIFUL", "BEAUTIFUL", 1},

        {"Mark Reyes", "COMPUTER", "COMPUTER", 1},

        {"Lia Cruz", "KNOWLEDGE", "KNOWLEGE", 0},

        {"John Lim", "ENVIRONMENT", "ENVIROMENT", 0},

        {"Mia Flores", "EDUCATION", "EDUCATION", 1}
    };

    int n = 5;
    int choice;

    do {

        showMenu();

        choice = readInteger("Enter your choice: ", 1, 9);

        switch (choice) {

            case 1:
                addRecord(records, &n);
                break;

            case 2:
                displayRecords(records, n);
                break;

            case 3:
                chooseRecordToUpdate(records, n);
                break;

            case 4:
                deleteRecord(records, &n);
                break;

            case 5:
                searchRecords(records, n);
                break;

            case 6:
                sortTextRecords(records, n);
                break;

            case 7:
                sortByCorrect(records, n);
                break;

            case 8:
                displayLeaderboard(records, n);
                break;

            case 9:
                printf("\nThank you for using the system!\n");
                printf("Good luck, Spelling Bee contestants!\n");
                break;

            default:
                printf("\nInvalid menu choice!\n");
                break;
        }

    } while (choice != 9);

    return 0;
}
