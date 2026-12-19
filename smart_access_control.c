#include <stdio.h>

#define READ    0
#define WRITE   1
#define EXECUTE 2
#define DELETE  3
#define SHARE   4
#define NUM_PERMISSIONS 5

static const char *PERM_NAMES[NUM_PERMISSIONS] = {
    "Read", "Write", "Execute", "Delete", "Share"
};

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void printBinary5(unsigned int value) {
    for (int i = NUM_PERMISSIONS - 1; i >= 0; i--) {
        printf("%u", (value >> i) & 1U);
    }
}

static int readPosition(void) {
    int pos;
    printf("\nSelect Permission:\n");
    for (int i = 0; i < NUM_PERMISSIONS; i++) {
        printf("%d. %s\n", i, PERM_NAMES[i]);
    }
    printf("Enter position (0-4): ");
    if (scanf("%d", &pos) != 1) {
        clearInputBuffer();
        return -1;
    }
    if (pos < 0 || pos >= NUM_PERMISSIONS) {
        return -1;
    }
    return pos;
}

int main(void) {
    unsigned int permissions = 0U;
    unsigned int mask;
    int choice, pos, i;

    printf("====================================\n");
    printf("    SMART ACCESS CONTROL SYSTEM     \n");
    printf("====================================\n");

    do {
        printf("\n1. Grant Permission");
        printf("\n2. Revoke Permission");
        printf("\n3. Toggle Permission");
        printf("\n4. Check Permission");
        printf("\n5. Display All Permissions");
        printf("\n6. Exit");
        printf("\n\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("\nInvalid Choice! Please enter a number (1-6).\n");
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                pos = readPosition();
                if (pos == -1) {
                    printf("Invalid permission!\n");
                    break;
                }
                mask = 1U << pos;
                permissions = permissions | mask;
                printf("Permission Granted Successfully! (%s -> Binary: ", PERM_NAMES[pos]);
                printBinary5(permissions);
                printf(", Decimal: %u)\n", permissions);
                break;

            case 2:
                pos = readPosition();
                if (pos == -1) {
                    printf("Invalid permission!\n");
                    break;
                }
                mask = 1U << pos;
                permissions = permissions & (~mask);
                printf("Permission Revoked Successfully! (%s -> Binary: ", PERM_NAMES[pos]);
                printBinary5(permissions);
                printf(", Decimal: %u)\n", permissions);
                break;

            case 3:
                pos = readPosition();
                if (pos == -1) {
                    printf("Invalid permission!\n");
                    break;
                }
                mask = 1U << pos;
                permissions = permissions ^ mask;
                printf("Permission Toggled Successfully! (%s -> Binary: ", PERM_NAMES[pos]);
                printBinary5(permissions);
                printf(", Decimal: %u)\n", permissions);
                break;

            case 4:
                pos = readPosition();
                if (pos == -1) {
                    printf("Invalid permission!\n");
                    break;
                }
                mask = 1U << pos;
                if (permissions & mask) {
                    printf("Permission '%s' is ACTIVE.\n", PERM_NAMES[pos]);
                } else {
                    printf("Permission '%s' is INACTIVE.\n", PERM_NAMES[pos]);
                }
                break;

            case 5:
                printf("\n------ CURRENT PERMISSIONS ------\n");
                for (i = 0; i < NUM_PERMISSIONS; i++) {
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
