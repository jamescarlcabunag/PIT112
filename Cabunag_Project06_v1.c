#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_RECORDS 50
#define NAME_LEN 60
#define WORD_LEN 40
#define INPUT_LEN 128

char contestants[MAX_RECORDS][NAME_LEN];
char wordsGiven[MAX_RECORDS][WORD_LEN];
char wordsSpelled[MAX_RECORDS][WORD_LEN];
int correct[MAX_RECORDS];

int n = 5;

void readText(char prompt[], char text[], int size)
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

int readInteger(char prompt[], int min, int max)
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
        } else if (newWord) {
            text[i] = (char)toupper((unsigned char)text[i]);
            newWord = 0;
        } else {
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

int checkSpelling(char given[], char spelled[])
{
    return strcmp(given, spelled) == 0;
}

void displayRecords(int count)
{
    int i;

    if (count == 0) {
        printf("\nNo records available.\n");
        return;
    }

    printf("\n");
    printf("%-5s %-22s %-18s %-18s %-12s\n",
           "NO.", "CONTESTANT", "WORD GIVEN",
           "WORD SPELLED", "RESULT");

    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-5d %-22.22s %-18.18s %-18.18s %-12s\n",
               i + 1,
               contestants[i],
               wordsGiven[i],
               wordsSpelled[i],
               correct[i] ? "CORRECT" : "INCORRECT");
    }
}

void addRecord(void)
{
    if (n >= MAX_RECORDS) {
        printf("\nRecord list is full!\n");
        return;
    }

    printf("\n========== ADD CONTESTANT ==========\n");

    readText("Enter contestant name: ",
             contestants[n], NAME_LEN);

    properCase(contestants[n]);

    readText("Enter word given: ",
             wordsGiven[n], WORD_LEN);

    makeUppercase(wordsGiven[n]);

    readText("Enter word spelled: ",
             wordsSpelled[n], WORD_LEN);

    makeUppercase(wordsSpelled[n]);

    correct[n] = checkSpelling(wordsGiven[n],
                               wordsSpelled[n]);

    n++;

    printf("\nRecord successfully added!\n");

    if (correct[n - 1]) {
        printf("Result: CORRECT!\n");
    } else {
        printf("Result: INCORRECT!\n");
    }
}

void updateRecord(void)
{
    int position;
    int field;

    if (n == 0) {
        printf("\nNo records to update.\n");
        return;
    }

    displayRecords(n);

    position = readInteger(
        "\nEnter record number to update: ", 1, n) - 1;

    printf("\n1. Update contestant name");
    printf("\n2. Update word given");
    printf("\n3. Update word spelled\n");

    field = readInteger("Choose field: ", 1, 3);

    if (field == 1) {
        readText("Enter new contestant name: ",
                 contestants[position], NAME_LEN);

        properCase(contestants[position]);
    }
    else if (field == 2) {
        readText("Enter new word given: ",
                 wordsGiven[position], WORD_LEN);

        makeUppercase(wordsGiven[position]);
    }
    else {
        readText("Enter new word spelled: ",
                 wordsSpelled[position], WORD_LEN);

        makeUppercase(wordsSpelled[position]);
    }

    correct[position] = checkSpelling(
        wordsGiven[position],
        wordsSpelled[position]);

    printf("\nRecord updated successfully!\n");
    printf("Result: %s\n",
           correct[position] ? "CORRECT" : "INCORRECT");
}

void deleteRecord(void)
{
    int position;
    int i;

    if (n == 0) {
        printf("\nNo records to delete.\n");
        return;
    }

    displayRecords(n);

    position = readInteger(
        "\nEnter record number to delete: ", 1, n) - 1;

    for (i = position; i < n - 1; i++) {
        strcpy(contestants[i], contestants[i + 1]);
        strcpy(wordsGiven[i], wordsGiven[i + 1]);
        strcpy(wordsSpelled[i], wordsSpelled[i + 1]);

        correct[i] = correct[i + 1];
    }

    n--;

    printf("\nRecord deleted successfully!\n");
}

void searchRecords(void)
{
    char keyword[WORD_LEN];
    char searchText[NAME_LEN];

    int field;
    int i;
    int j;
    int found = 0;

    if (n == 0) {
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

    for (i = 0; i < n; i++) {

        if (field == 1) {
            strcpy(searchText, contestants[i]);
        } else {
            strcpy(searchText, wordsGiven[i]);
        }

        for (j = 0; searchText[j] != '\0'; j++) {
            searchText[j] = (char)tolower(
                (unsigned char)searchText[j]);
        }

        if (strstr(searchText, keyword) != NULL) {

            printf("\nContestant: %s", contestants[i]);
            printf("\nWord Given: %s", wordsGiven[i]);
            printf("\nWord Spelled: %s", wordsSpelled[i]);

            printf("\nResult: %s\n",
                   correct[i] ? "CORRECT" : "INCORRECT");

            found = 1;
        }
    }

    if (!found) {
        printf("\nNo matching records found.\n");
    }
}

void sortTextRecords(void)
{
    int field;
    int i;
    int j;
    char temp[NAME_LEN];

    if (n < 2) {
        printf("\nAt least two records are needed to sort.\n");
        return;
    }

    printf("\n1. Sort by contestant name (A-Z)");
    printf("\n2. Sort by word given (A-Z)\n");

    field = readInteger("Choose sorting option: ", 1, 2);

    for (i = 0; i < n - 1; i++) {

        for (j = 0; j < n - 1 - i; j++) {

            char *left;
            char *right;

            if (field == 1) {
                left = contestants[j];
                right = contestants[j + 1];
            } else {
                left = wordsGiven[j];
                right = wordsGiven[j + 1];
            }

            if (strcmp(left, right) > 0) {

                strcpy(temp, contestants[j]);
                strcpy(contestants[j], contestants[j + 1]);
                strcpy(contestants[j + 1], temp);

                strcpy(temp, wordsGiven[j]);
                strcpy(wordsGiven[j], wordsGiven[j + 1]);
                strcpy(wordsGiven[j + 1], temp);

                strcpy(temp, wordsSpelled[j]);
                strcpy(wordsSpelled[j], wordsSpelled[j + 1]);
                strcpy(wordsSpelled[j + 1], temp);

                {
                    int tempCorrect = correct[j];

                    correct[j] = correct[j + 1];
                    correct[j + 1] = tempCorrect;
                }
            }
        }
    }

    printf("\nRecords sorted successfully!\n");
}

void sortByCorrect(void)
{
    int i;
    int j;
    char temp[NAME_LEN];
    int tempCorrect;

    for (i = 0; i < n - 1; i++) {

        for (j = 0; j < n - 1 - i; j++) {

            if (correct[j] > correct[j + 1]) {

                strcpy(temp, contestants[j]);
                strcpy(contestants[j], contestants[j + 1]);
                strcpy(contestants[j + 1], temp);

                strcpy(temp, wordsGiven[j]);
                strcpy(wordsGiven[j], wordsGiven[j + 1]);
                strcpy(wordsGiven[j + 1], temp);

                strcpy(temp, wordsSpelled[j]);
                strcpy(wordsSpelled[j], wordsSpelled[j + 1]);
                strcpy(wordsSpelled[j + 1], temp);

                tempCorrect = correct[j];
                correct[j] = correct[j + 1];
                correct[j + 1] = tempCorrect;
            }
        }
    }

    printf("\nSorted by correctness: INCORRECT to CORRECT.\n");
}

void displayLeaderboard(void)
{
    char names[MAX_RECORDS][NAME_LEN];
    int scores[MAX_RECORDS] = {0};

    int count = 0;
    int i;
    int j;

    for (i = 0; i < n; i++) {

        for (j = 0; j < count; j++) {
            if (strcmp(names[j], contestants[i]) == 0) {
                break;
            }
        }

        if (j == count) {
            strcpy(names[count], contestants[i]);
            scores[count] = 0;
            count++;
        }

        if (correct[i]) {
            scores[j]++;
        }
    }

    for (i = 0; i < count - 1; i++) {

        for (j = 0; j < count - 1 - i; j++) {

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

    for (i = 0; i < count; i++) {
        printf("%-8d %-28s %-15d\n",
               i + 1, names[i], scores[i]);
    }

    if (count == 0) {
        printf("No contestants available.\n");
    }
}

void showMenu(void)
{
    printf("\n");
    printf("============================================\n");
    printf("       SPELLING BEE MANAGEMENT SYSTEM       \n");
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

int main(void)
{
    int choice;

    strcpy(contestants[0], "Ana Santos");
    strcpy(wordsGiven[0], "BEAUTIFUL");
    strcpy(wordsSpelled[0], "BEAUTIFUL");

    strcpy(contestants[1], "Mark Reyes");
    strcpy(wordsGiven[1], "COMPUTER");
    strcpy(wordsSpelled[1], "COMPUTER");

    strcpy(contestants[2], "Lia Cruz");
    strcpy(wordsGiven[2], "KNOWLEDGE");
    strcpy(wordsSpelled[2], "KNOWLEGE");

    strcpy(contestants[3], "John Lim");
    strcpy(wordsGiven[3], "ENVIRONMENT");
    strcpy(wordsSpelled[3], "ENVIROMENT");

    strcpy(contestants[4], "Mia Flores");
    strcpy(wordsGiven[4], "EDUCATION");
    strcpy(wordsSpelled[4], "EDUCATION");

    {
        int i;

        for (i = 0; i < n; i++) {
            correct[i] = checkSpelling(
                wordsGiven[i],
                wordsSpelled[i]);
        }
    }

    do {
        showMenu();

        choice = readInteger("Enter your choice: ", 1, 9);

        switch (choice) {

            case 1:
                addRecord();
                break;

            case 2:
                displayRecords(n);
                break;

            case 3:
                updateRecord();
                break;

            case 4:
                deleteRecord();
                break;

            case 5:
                searchRecords();
                break;

            case 6:
                sortTextRecords();
                break;

            case 7:
                sortByCorrect();
                break;

            case 8:
                displayLeaderboard();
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