#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define READ    0
#define WRITE   1
#define EXECUTE 2
#define DELETE  3
#define SHARE   4
#define NUM_PERMISSIONS 5

static const char *PERM_NAMES[NUM_PERMISSIONS] = {
    "Read", "Write", "Execute", "Delete", "Share"
};

static int readIntLine(const char *prompt, int *outValue) {
    char buf[64];
    char *endptr;
    char *start;
    long val;

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return -1; /* EOF */
    }

    if (strchr(buf, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    start = buf;
    while (isspace((unsigned char)*start)) {
        start++;
    }
    if (*start == '\0') {
        return 0; /* Empty input */
    }

    errno = 0;
    val = strtol(start, &endptr, 10);
    while (isspace((unsigned char)*endptr)) {
        endptr++;
    }
    if (errno != 0 || endptr == start || *endptr != '\0') {
        return 0; /* Invalid numeric input */
    }
    if (val < -1000000L || val > 1000000L) {
        return 0;
    }

    *outValue = (int)val;
    return 1;
}

static void printBinary5(unsigned int value) {
    for (int i = NUM_PERMISSIONS - 1; i >= 0; i--) {
        printf("%u", (value >> i) & 1U);
    }
}

static int readPosition(void) {
    int pos;
    int status;

    printf("\nSelect Permission:\n");
    for (int i = 0; i < NUM_PERMISSIONS; i++) {
        printf("%d. %s\n", i, PERM_NAMES[i]);
    }
    status = readIntLine("Enter position (0-4): ", &pos);
    if (status == -1) {
        return -2; /* EOF */
    }
    if (status == 0 || pos < 0 || pos >= NUM_PERMISSIONS) {
        return -1; /* Invalid position */
    }
    return pos;
}

int main(void) {
    unsigned int permissions = 0U;
    unsigned int mask;
    int choice = 0;
    int status;
    int pos;

    printf("====================================\n");
    printf("    SMART ACCESS CONTROL SYSTEM     \n");
    printf("====================================\n");

    do {
        printf("\n1. Grant Permission");
        printf("\n2. Revoke Permission");
        printf("\n3. Toggle Permission");
        printf("\n4. Check Permission");
        printf("\n5. Display All Permissions");
        printf("\n6. Exit\n");

        status = readIntLine("\nEnter your choice: ", &choice);
        if (status == -1) {
            printf("\nInput stream closed. Exiting...\n");
            break;
        }
        if (status == 0) {
            printf("\nInvalid Choice! Please enter a number (1-6).\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                pos = readPosition();
                if (pos == -2) { printf("\nInput stream closed. Exiting...\n"); choice = 6; break; }
                if (pos == -1) { printf("Invalid permission!\n"); break; }
                mask = 1U << pos;
                permissions = permissions | mask;
                printf("Permission Granted Successfully! (%s -> Binary: ", PERM_NAMES[pos]);
                printBinary5(permissions);
                printf(", Decimal: %u)\n", permissions);
                break;

            case 2:
                pos = readPosition();
                if (pos == -2) { printf("\nInput stream closed. Exiting...\n"); choice = 6; break; }
                if (pos == -1) { printf("Invalid permission!\n"); break; }
                mask = 1U << pos;
                permissions = permissions & (~mask);
                printf("Permission Revoked Successfully! (%s -> Binary: ", PERM_NAMES[pos]);
                printBinary5(permissions);
                printf(", Decimal: %u)\n", permissions);
                break;

            case 3:
                pos = readPosition();
                if (pos == -2) { printf("\nInput stream closed. Exiting...\n"); choice = 6; break; }
                if (pos == -1) { printf("Invalid permission!\n"); break; }
                mask = 1U << pos;
                permissions = permissions ^ mask;
                printf("Permission Toggled Successfully! (%s -> Binary: ", PERM_NAMES[pos]);
                printBinary5(permissions);
                printf(", Decimal: %u)\n", permissions);
                break;

            case 4:
                pos = readPosition();
                if (pos == -2) { printf("\nInput stream closed. Exiting...\n"); choice = 6; break; }
                if (pos == -1) { printf("Invalid permission!\n"); break; }
                mask = 1U << pos;
                if (permissions & mask) {
                    printf("Permission '%s' is ACTIVE.\n", PERM_NAMES[pos]);
                } else {
                    printf("Permission '%s' is INACTIVE.\n", PERM_NAMES[pos]);
                }
                break;

            case 5:
                printf("\n------ CURRENT PERMISSIONS ------\n");
                for (int i = 0; i < NUM_PERMISSIONS; i++) {
                    mask = 1U << i;
                    printf("%-8s: %s\n", PERM_NAMES[i],
                           (permissions & mask) ? "Granted" : "Denied");
                }
                printf("Binary  : ");
                printBinary5(permissions);
                printf("  (Decimal: %u)\n", permissions);
                break;

            case 6:
                printf("\nExiting Application...\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}
