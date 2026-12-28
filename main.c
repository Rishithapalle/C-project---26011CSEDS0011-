
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char attendeeNames[60][40];
char orgs[60][35];
int checkedIn[60];
int maxCapacity;
int regCount = 0;

/* Reads one line safely and discards any extra characters */
void readLine(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL)
        exit(0);
    if (strchr(str, '\n') != NULL) {
        str[strcspn(str, "\n")] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
}

/* Returns the number typed, or -1 if it is not a whole number */
int readInt(void)
{
    char buf[20], extra;
    int x;
    readLine(buf, sizeof buf);
    if (sscanf(buf, "%d %c", &x, &extra) != 1)
        return -1;
    return x;
}

void registerParticipant(void)
{
    if (regCount >= maxCapacity) {
        printf("Event is full. Cannot register.\n");
        return;
    }
    do {
        printf("Name: ");
        readLine(attendeeNames[regCount], 40);
    } while (attendeeNames[regCount][0] == '\0');
    do {
        printf("College/Department: ");
        readLine(orgs[regCount], 35);
    } while (orgs[regCount][0] == '\0');

    checkedIn[regCount] = 0;
    regCount++;
    printf("Registered. Registration number: %d\n", regCount);
}

void markCheckedIn(int i)
{
    if (checkedIn[i]) {
        printf("%s is already checked in.\n", attendeeNames[i]);
    } else {
        checkedIn[i] = 1;
        printf("%s checked in.\n", attendeeNames[i]);
    }
}

void checkInByName(void)
{
    char name[40];
    int i, match = -1;

    printf("Enter name: ");
    readLine(name, sizeof name);

    /* prefer a matching person who has not checked in (handles same names) */
    for (i = 0; i < regCount; i++) {
        if (strcmp(attendeeNames[i], name) == 0) {
            match = i;
            if (!checkedIn[i])
                break;
        }
    }
    if (match == -1)
        printf("Name not found: %s\n", name);
    else
        markCheckedIn(match);
}

void checkInByNumber(void)
{
    int num;
    printf("Enter registration number: ");
    num = readInt();
    if (num < 1 || num > regCount)
        printf("Registration number not found.\n");
    else
        markCheckedIn(num - 1);
}

void showSummary(void)
{
    int i, present = 0;

    for (i = 0; i < regCount; i++)
        present += checkedIn[i];

    printf("\nTotal registered : %d\n", regCount);
    printf("Total checked in : %d\n", present);
    printf("Remaining seats  : %d\n", maxCapacity - regCount);
    printf("Not checked in yet:\n");
    for (i = 0; i < regCount; i++)
        if (!checkedIn[i])
            printf("  %d. %s (%s)\n", i + 1, attendeeNames[i], orgs[i]);
    if (present == regCount)
        printf("  None\n");
}

int main(void)
{
    int choice;

    printf("Enter maximum capacity (1-60): ");
    maxCapacity = readInt();
    while (maxCapacity < 1 || maxCapacity > 60) {
        printf("Enter a value from 1 to 60: ");
        maxCapacity = readInt();
    }

    do {
        printf("\n1. Register\n2. Check in by name\n3. Check in by number\n");
        printf("4. Summary\n5. Exit\nChoice: ");
        choice = readInt();

        switch (choice) {
        case 1: registerParticipant(); break;
        case 2: checkInByName(); break;
        case 3: checkInByNumber(); break;
        case 4: showSummary(); break;
        case 5: printf("Goodbye!\n"); break;
        default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
